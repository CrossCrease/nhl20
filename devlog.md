# CrossCrease NHL 20 devlog

## 2027-01-02 - CrossCrease NHL 20 0.2.22 with F3 website codes

Tag v0.2.22 at a4c1aad4 uses shared panel 30c4e98. Cut from v0.2.21 to keep the 1.20, networking, rink and HUT changes on main out of this release.
The first build embedded compiler source paths in the executable. Rebuilt with
the clang-cl flag "/clang:-ffile-prefix-map=<source root>=." in both C and C++
Release flags. Checked the ZIP against 0.2.21 for identical file names,
the public connection settings and absence of local paths and private keys.

Launcher 0.27.0 PackageStore installed 0.2.21, then upgraded it to 0.2.22 with
the previous version retained. The muted Windows x64 package started on 1.00.
With test accounts, a local sign-in component and the local ID service, F3 and
the person icon opened Your CrossCrease ID. Make website code issued a grant
valid for five minutes. Comment sign-in accepted it once and rejected reuse.
Hide website code returned to the button. No live comment or match was tested.

The repeated replay checks reached the local wrong-code limit. After the first
failure aged out, the same packaged client passed the check at 4K. No limits changed.

Runtime ZIP SHA-256 2e97cd929c318ae6c37f4678e95ca10bbd2598d4a7cce1ce0ef59846ce96c1b6.

## 2027-01-02 - Shared F3 website codes

The panel now requests a one-use website code from the ID service, separate
from the ten-minute PC code. Compiled the NHL 20 main host and panel 30c4e98
with the Windows release build settings. No title-specific handler or game
server change. The new button still needs a check in a running NHL 20 client.

## 2027-01-02 - `main` built in full and run in the game

`main` at a0023f4f (0.2.21 plus update 1.20, direct connections, club logos, live rink statistics, the HUT Challenge fix and panel c93180f): complete new build without errors.
One client, muted, Precise readbacks, windowed 1280x720, local sign-in server and ID service, computer-played.

- 1.20: start, sign-in, main menu, CPU vs CPU Play Now for about 13 minutes of the first period with a goal each, pause, quit to the menu, then a second Play Now match up to play.
- Friends panel c93180f in the menu and during play: a friend on NHL 24 (ICEHOUSE) has that name in the list and in the chat; a message was sent; Escape and F3 close it.
- 1.00: start, sign-in, main menu and CPU vs CPU up to play. The panel was not opened there.
- Frame rate 57 to 60 in play. Later 12 to 33 while two NHL 27 clients and a compiler had the PC at 95 %, so that part says nothing about `main`.
- The seven labels at the bottom edge showed on 1.20 and not on 1.00, as noted on 2026-12-27 ("Yellow labels").

Not checked: a match to the end, online matches, direct connections, the HUT Challenge fix, the Join card in the game, a real mouse and keyboard.


## 2027-01-01 - Release 0.2.21: friends panel

Panel 5bbf1c0 (Do not disturb, times in the chats) and invites to everyone online. Cut from 0.2.20 plus the panel, like 0.2.20, and merged back into `main`; the merged `main` builds. Checked from the unpacked package, muted, against a local sign-in server and ID service:
start, window title, ID link, friends list, chat with times, sending, Escape and the Your ID page. The published downloads match their checksums.
Not checked: the main menus and a match (the clean test profile stopped at the licence page), the update through the launcher.

## 2026-12-31 - The end of a Threes Online and a club match with the Pro-Am patch

1.20, runtime 67e0570e, every patch file loaded by a normal start, computer-played, 60 FPS, all games in step.

**Threes Online**, two clients: 5-2 to its end. Result once and right for both, rating changed for both, the end page and the statistics page the same on
both, back in the Threes hub with the right records. A second search found a match at once.

**Club match**, 3-on-3 Online Seasons, three clients (two in one club, one of them the goalie): 7-1 to its end. Result once for each club, season points and
club record right, rating changed for all three, experience for players and clubs. All three had the same pages (season progress, player progression, club
progression, player summary, end of game) and were back in the season hub with the new record. A second one, 3-2 after 15 minutes of overtime, ended
the same way, with one point for the overtime loss.

So the Pro-Am patch does no harm at the end of these matches. The human goalie sat on the bench in that club match: that came from the goalie patch of
PR 11, which is corrected there.

**A fault that has nothing to do with the patches** (the same without the Pro-Am patch): on the line-up page of Threes Online, one player leaves and the other
goes back about 15 seconds later. The window "Failed to retrieve data; please try again later" then opens again and again, and only closing the game
helps. Open.

## 2026-12-29 - The World of CHEL patches in other modes

The Pro-Am patch changes the code at the end of every match, so it needs matches of other modes. Two clients on 1.20, computer-played, runtime
67e0570e (the code of `main` and the invitation window text), every patch file loaded by a normal start: the two here, the human goalie patch
(PR 11) and the end page of the HUT Challenge.

**Checked:** Online Versus, Competitive, St. Louis 3-2 Pittsburgh after overtime. Result once and the same on both, rating changed, all three pages after the match
the same on both, back in the hub with the right record. Then a second search found a match, one player left in the first period: win for the other, both
back in the hub.

**HUT, Online Seasons**, on 2026-12-30: 3-0, played to its end in step. Both had the same five pages (coins, season, objectives, statistics, end of game), the
right coins, one contract game less for the 20 players of each line-up, and the new season record in the menu.

**Offline right after that online match**, in the same session: a solo HUT Challenge on one client (21-0, "Challenge completed", coins once, back on the Challenge
page) and a Play Now game on the other (16-1, back in the main menu). The place where the Pro-Am patch looks for the online match keeps an old value
then; it did no harm.

**HUT Challenge with a friend**, 7-1 to its end: the invited player had just started the game and joined from the main menu, so no Challenge was picked there.
That player got objectives, statistics and the end page, the host those and the Challenge page, and both left the match normally. So the Pro-Am patch and the
end page patch, which act at the same moment, work together. Coins once for each, contracts only from the host's line-up.

**Online Shootout**, 2-1 after five shots each: result once and the same on both, own rating changed, end page, back in the hub with the right record.

**Not part of this test:** the end of an Online Team Play match with the Pro-Am patch (Threes Online and a club match: see 2026-12-31). 1.00 has no
block for these patches.

**For test tools:** the computer also takes the shots of a shootout (`computer plays` patch). The game clock stands there, so a tool has to watch the simulation
tick to see when a shot runs. One HUT match before these had lost its connection at the first faceoff while four games together ran at 11 FPS. It counts as not
tested, and the same match on the free PC was the 3-0 above.

## 2026-12-28 - World of CHEL classes of the update

**Seen** on 1.20: a World of CHEL match between a profile that began on 1.00 and one that began on 1.20 ends in its first second.
Two profiles of the same kind play in step.

**Cause:** each game computes the match itself, and the two games use different player classes. The profile keeps a copy of
the class file (`onlineplayerclass.brk`), and the game reads the file of the installed game only while the profile has no copy. An update
so never reaches an old profile. 1.20, vaddr `0x1893216`: `je` past the check of the copy to the way that reads the installed file.

**Fix:** `patches/nhl20-world-of-chel-classes.xml`, one byte (`je` becomes `jmp`). The game always reads its own installed file, checks it and
stores it in the profile. No game data in the patch or in the runtime.

**Checked** on 1.20 with three clients: profiles begun on 1.00 opened World of CHEL with their loadouts, traits, level and bags unchanged; the
saved profiles differ only in the class file, its number (1991313407 becomes 2201577729) and two play counters. Matches 3v3 and 6v6 with old
and new profiles together ran in step to the end. Then once more with the patch loaded from this file by a normal start.

**Not checked:** what a profile does that goes back to 1.00 afterwards, and starting without the patch later.

## 2026-12-28 - Pro-Am ends

**Seen** on 1.20: with the start fixed, a Pro-Am match alone ends on the ice, then the picture stays black. No result is sent.

**Cause:** at the end of the simulation (vaddr `0x97afc5`) the game asks "is this a network game" and only then calls the end of the online
match (`0x2644ea0`). The answer comes from a list of game types (`0x2724080`) that lacks type 68, Pro-Am alone. The match object
so stays in play and the pages after the game wait for ever. Pro-Am with friends has another type.

**Does not help:** adding type 68 to that list (byte `0x2724213`, `0d` to `0f`). Other code asks the same question, and the match then hangs on
a white picture.

**Fix:** `patches/nhl20-pro-am.xml`. The end of the simulation takes the online match object from its service slot and lets the game's own
function end it. The slot keeps an old pointer after an online match, so the patch also checks the class table (`0x5693e60`) and that
the object has a running part. The check sits in filler bytes between two functions.

**How found:** compared the state flags of the match object with those of a mode that ends normally: it never reached the state after the game.

**Checked** on 1.20 from a normal start with this file: a challenge to its end, the result, the experience points and "Select new challenge".
Quitting works too. **Not checked:** 1.00, and Pro-Am with friends to the end.

## 2026-12-28 - Pro-Am starts

**Seen** on 1.20: Pro-Am (one player against the computer) connects, then "Game configuration failed".

**Cause:** the setup of the match asks for the beginner hints of the game type (`nhl-job:online-user:settings:onboarding:state:get`) with
the name `RESORT_PROAM_SOLO` (vaddr `0x2191b5`; `RESORT_PROAM` at `0x2191ac`). The answering function (`0x170b150`) compares the name with
its list, where both have `ONLINE_` in front, and otherwise accepts only the game types 22 to 26. It answers "Input schema is
invalid." and the setup stops there. 1.00 has the same two names (`0x216325`, `0x21631c`). How the original service got past this is
not known.

**How found:** all functions of the setup (`0x1ff0000` to `0x2027000`) and every service request recorded in the running game, in order. The
last request before the exit was the one above, with the only error.

**Fix:** `patches/nhl20-pro-am.xml`: the two questions use the names of the list. Both names are in the game already.

**Checked** on 1.20: with the change the same start reaches the ice, and the match runs.

## 2026-12-29 - Release 0.2.20: borderless full screen

The version on `main` was not used: work that came after the display change (update 1.20, direct connections, club logos, live rink statistics, HUT Challenge fix) is still unreleased. The release
was cut from the last tag plus the display change, tagged, and merged back into `main`. The emulator source is the same as in 0.2.19.
Checked: update from the public version through launcher 0.23.0, 3840x2160 without a title bar by default, 1280x720 with **Windowed**,
F11 both ways, `config.json` restored, picture in a small window, public downloads equal to the tested files. No match was played, because
no emulator source changed. The game window disappears for about 0.5 s while loading (seen in both games); NHL 17 0.4.25 does it too, not in
every start. Cause not looked at.

## 2026-12-28 - The invited player of a co-op HUT Challenge gets out of the match

**Seen** on 1.20 with two clients (computer-played, "First Win", 16-0): the host got all pages after the game, the invited player only the
background and "Mute". Circle, Options and R1 did nothing, also after the host had left. Only closing the game helped. The result and
the coins were stored for both.

**Cause:** a mistake in the game's own script, `hutendofgamehub.lua`, line 230:
`self.mServices.Challenges.GetCurrentFolder().SelectedChallenge`. The menu for HUT Challenges fills that folder. A player who joined by
invitation was never there, so the folder is nil and the script stops before it builds the page. A server cannot prevent it: the job that
would choose the game's smaller "guest" page does not fail on any answer of the server (1.00, vaddr `0x159b020`).

**Fix:** `patches/nhl20-hut-coop-end.xml`, a `chunkzip_text` patch on the player's own `boot.big`. Without a picked challenge the script leaves out
the HUT Challenges tab and goes on. Applied at every start, no change to the program. Same script in 1.00 and 1.20; the records are at
`0xc93b60` and `0xcb1e30`.

**Checked** outside the game with a Lua 5.1 interpreter and stand-ins for the game's services: the old script stops at line 230 exactly
without a folder; the new one shows three tabs then, all four with a folder, and is unchanged for Squad Battles, Draft and Online Seasons.

**Checked in the game** on 1.20 with two clients ("Shoot the Puck", 4-0, computer-played): the invited player gets Objectives, Game Stats and End of
Game, finishes the game and is back in the HUT hub. The host has all four tabs as before, with the challenge and its reward.

**Not checked:** in the game on 1.00. A player who opened another HUT Challenge earlier in the same session still has that one picked, so the
first tab would show that challenge instead of the host's (read from the script, not seen).



## 2026-12-27 - Player numbers on the live rink, 1.00 and 1.20

Brought the branch of 2026-12-15 (goals, assists and box score per player) up to date. The reader finds everything by name, so it needs no
address of its own; what had to be proven for 1.20 is the layout behind the names.

- All 21 names are in the 1.20 program with the same FNV-1 hash (it is what the game looks them up by). Their numbers moved by up to 3 because 1.20 has a
  few new variables.
- `Player_SkaterIndex` and `Player_GoalieIndex` are filled by the same code in both (1.00 `0x280f88d`, 1.20 `0x283703d`): 40 player slots, 35 skater and 5 goalie
  places a side. Found through the accessor objects: the init function (1.20 around `0x466c757`) stores each variable's accessor at a fixed place, and
  the code that uses the places of both index variables together is the one that hands them out.
- The array sizes are not in the program; the game reads them from its data. 81, 71 and 11 follow from the places above.
- Names of whole teams need the fix of issue 2 (names were looked up too early in a match). A missing name is now also looked up again
  for players with a point.

**Checked in the game on 1.20 and 1.00, 2026-12-27** (Play Now, CPU v CPU), against the player tables of the pause menu. 1.20 after the first period, Pittsburgh 1 at Nashville 2: 24 of
36 skaters are on the tables' first page, 12 a team, and all agree in time played, goals, assists, plus/minus, shots, penalty minutes, hits and faceoffs won and taken. 1.00, one team's 12: the same.
Over all players, shots, hits, blocked shots, faceoffs and passes add up to the team statistics, and each goalie's shots and goals against to the other team's shots and score. Giveaways and
takeaways are in no table of the pause menu, so they are not compared. The longest report was 18,361 bytes; the server takes 32,768.

**Found there and fixed:** while a match loads (clock 0:00), the game holds other teams' players with zeros, first placeholders, then a mix with the real ones. They were sent as a box score
for about 75 s. Now nothing is sent before somebody has played a second. Checked with
two matches in one session: no rows while the second one loaded, then St. Louis and the Islanders with every name from the first seconds of play.

## 2026-12-27 - Game update 1.20 next to 1.00

Goal: everything in the runtime that is tied to a place in the 1.00 program also works on the last update
(CUSA15447 01.20, build 3796729), with 1.00 unchanged.

**How the version is chosen.** `src/core/nhl20_version.h` lists the known versions and compares them with the running game's
APP_VER. Tables in `crosscrease_live.cpp` (live rink, F8 match recording) and `cpu_patches.cpp` (heading trace) have one
column or row per version. An unknown version switches those parts off, with a log line. XML patches carry one `Metadata`
block per version, as the patch loader already picks them by APP_VER.

**How the addresses were found.** For each 1.00 address the instructions that use it were taken from the 1.00
program, with the operands masked, and searched in the 1.20 program. An address counts when the match is unique and all users
agree. The bytes at every code address were then read from both programs and compared with the tables.

**What is not a plain move.**

- The sync sender keeps a copy of the first history record in front of the three in 1.20: history 0x3c40 -> 0x3ee0, next
  index 0x4420 -> 0x46c0.
- One heading trace site has another field offset (0x182c -> 0x184c). Fields of the player object from about 0x2f1 on moved by
  0x1c or 0x20; the ones the runtime reads (0x30, 0x78) did not.
- Numbers inside a patch's value can change too (stack offsets, property numbers), not only its address. `patches/README.md` has the
  check.

**Nothing tied to the version:** the reciprocal replacement (it finds its instructions itself), the friends panel, the microphone key and voice.

### Checked in the game, 2026-12-27

One muted client, Precise readbacks, CPU v CPU in Play Now, build v0.2.19-45-g6103001e (this change together with the branches for issues 1 and 2 and
the player numbers), RTX 5090. 1.20 = build 3796729.

| Version | Setting | Scene size in the log | Counter in play | Game clock |
| --- | --- | --- | --- | --- |
| 1.20 | 720p, 60 | 1280x720 | 60 | 5 s per second |
| 1.20 | 900p, 60 | 1600x900 | 60 | 5 s per second |
| 1.20 | 1080p, 120 | 1920x1080 | 120 | 5 s per second |
| 1.20 | 1440p, 120 | 2560x1440 | 120 | 5 s per second |
| 1.00 | 900p, 120 | 1600x900 | 120 | 5 s per second |

5 s per second is right for 4 minute periods, so 120 fps does not speed the game up; skater speeds are the same too (95 % below 7-8 m/s).
On 1.20 the menus and cutscenes run at 30 with the 60 fps setting. With 120 the menus run at 120 in both versions; the pause menu showed about 60 on 1.00 at 120 and on 1.20 at 60.

- Live rink on 1.20 against the screen: puck, skaters, goalies, clock, score, goals, delayed penalty, pulled goalie, penalty box and power play
  time agree, and all team statistics agree with the pause menu.
- F3 opens and closes the friends panel in both. The test server had no ID service, so friends themselves were not tested.
- NHL 20 has no microphone key (that is an NHL 17 feature).
- Two clients in one match on 1.20: see below. F8 recording: see below.

### Two clients in one match on 1.20, 2026-12-27

Played by the online test session (lab "allmodes"), not by the author of this change. Both clients ran build v0.2.19-45-g6103001e,
which contains this change; every status line of both logs says that build, app 01.20 and readbacks 2. Same PC, the computer played every skater. Local time:

| Time | Match | Result |
| --- | --- | --- |
| 09:17 to 09:23 | Threes Circuit, two friends against the computer, complete | 4-0, in step to the last frame |
| 09:34 to 09:35 | Online Versus, two friends against the computer | in step until the host quit on purpose |
| 09:39 to 09:42 | Unranked Online Shootout, one against one, complete | 1-0, both reports accepted |

- Read afterwards from the logs: build, version, start and end of each match, a report from both clients for the two complete ones. "In step" is what that session saw on the
  two screens and wrote down. The log keeps only checksums of the reports, so they could not be compared again.
- A full-length Competitive match and a Drop-In match were played on 1.20 the same day, but on builds without this change (e76d8d89, decdf0e1). They say nothing about the
  heading trace, which this change puts into the 1.20 program.
- Not seen with this change: a match of three full periods between two clients, and two PCs with different processors on 1.20.

### F8 match recording on 1.20, 2026-12-27

One client, Play Now, CPU v CPU, 900p at 60 fps, readbacks 2, build v0.2.19-50-gf54558a4 (this change with the open branches for the live rink,
player numbers and two small fixes; the recording code is the same as here). F8 pressed at the main menu, before the match.

- The notice appears, the start program's event is set, and the log begins with `CCD1 BEGIN ... CUSA15447 01.20`.
- It records from the opening faceoff and ends by itself at its limits (7,200 frames, 8,192 math lines); the match goes on at 60 fps.
- Every line is readable with the patterns of `FaceoffReport.cs`: clock 507, math 8,192, frames 7,200, puck drop 2,731, projections 770, goal area 306, heading 28,
  destination 28. Its own `Session` code makes the report of this log with nothing left out (`partialLog` not set) and with game version 01.20.
- Reciprocals in the report: 2,522 found, 2,260 table, 262 traps, 0 missed, 0 differences in the native sample.
- Compared with the live rink's own reader over the whole recording (about 1,800 places of the puck): the clock agrees within one step (30), and every
  place has a recorded frame within 60 ms that is at most 7 cm away. The recording writes a frame about 20 to 40 ms after the live rink reads it, so
  comparing at exactly the same time shows a fast puck up to 2 m apart. That is timing, not a wrong value.
- **Not seen on 1.20:** network packets (`CCD2 N`) and the native sync comparison (`CCD3 S`, `CCD3 E`). The game has them only in a match against another console,
  so they were empty here. Their addresses were found and checked in the program only. The report's window with Yes and Save was not clicked through.

**Yellow labels at the bottom edge on 1.20 are the game's own.** "show, warn, h/warn, drop, h/drop, comp, h/comp" stand below the scoreboard, dim in play and bright in
replays, at every resolution. The update's scoreboard movie (`score_clock` in `overlays_20.big`) has seven test buttons on its stage, `mBtn1` to `mBtn7`; the 1.00 movie has none, and
1.00 shows the same black band without labels. No patch of ours touches it. How a console shows it is unknown.

## 2026-12-27 - Live rink: penalty lengths and names (issue 2)

**Lengths: NHL 20 was affected.** The list in `ReadPenalties` came from NHL 17 and had never been checked here. The NHL 20 code that adds
a player's penalty minutes (1.00 `0x118390`, table at `0x4b3b690`; 1.20 `0x118aa0`, table at `0x4b7c8f0`) says: 1 = 2 minutes, 2 = 4, 4 and 8 = 5,
0x10, 0x20 and 0x40 = 10, 0x80 = 0. So 2 is the double minor, not the major, and 4 the major, not a misconduct. Both versions have the same table.

**Names.** The reader looked the names up once, at a moment when the game can still hold the players of the match before, and then waited a
minute. Now it searches again as soon as the list of players changes (at most every 5 s), and when none or a penalized player's name was not found.

**Checked in the game on 1.20, 2026-12-27.** Two matches with different teams in one session. First match: Letang, number 58, tripping, 2 minutes, with his name in the
first report; 119 s in the box at 1:51 and 1:24 on the scoreboard at 1:16; 2:00 in the game's box score. Second match, other teams: the new players' names from the first report
of the match, then Haula, number 56, slashing, 2 minutes, with his name in the first report. On 1.00 one match: Josi, number 59, hooking, 2 minutes. No double minor or
major came up, so those lengths rest on the program's table.

## 2026-12-27 - Club logos the game draws itself (issue 1): NHL 20 is affected, fixed

- **Seen on 1.20** (club match, three clients on one PC, played by another test session): no club logo for two players, white and yellow
  blocks for the third, in the dressing room and in the score bar.
- **Where:** when a match is found the game draws both clubs' logos and writes them to its temporary data,
  `nhl/ui/kettle_assets/teamlogos/{extrasmall,medium,mediumglossy,smallglossy}/t20000.gnf` and `t20001.gnf`, 65,792 bytes each. The headers were
  right, the pictures all zero on two clients and leftover memory on the third.
- **Cause, as in NHL 17:** the graphics card writes the logo into a tiled storage image and the CPU reads it from memory. The runtime read back
  only linear images and tiled ones up to 8 pixels wide.
- **Fix:** tiled storage images in write-back (onion) memory are read back too. Games put textures there that the CPU reads; textures only the
  graphics card uses are in garlic memory. Found with the memory type the game asked for, looked up once per image.
- `sceAppContentTemporaryDataFormat` did nothing; now it empties the temporary data of the game, which NHL 20 asks for at every start. Broken
  logos of an earlier session do not survive.

**Checked in the game on 1.20**, build v0.2.19-50-gf54558a4 (this change with other open branches), Precise readbacks:
- Club playoffs game 3v3, three clients: both logos beside the club names in the dressing room on all three, and in the score bar. All files have
  content, and a club's logo is the same file on every client whose files were still there to compare. "removed 3 entries, 0 failed".
- Only two images are read back per match, 64x64 (the two logos, compressed in blocks of 4x4). In a Play Now match none.
- 60 fps in play on all three clients, 30 in menus and intros as before.
- The pictures were looked at afterwards by the author; the match itself was played by the other session.
- **Not seen:** this on 1.00, and a club with a more detailed logo (both test clubs have the same plain letter in their own colour).

## 2026-12-27 - Direct connection for one-on-one games when it is faster than the relay

`src/core/net/direct_path.*`, hooked into the game's UDP send and receive in `guest_net.cpp`; the requests to the server are
in `crosscrease_friends.cpp`. The game always sends to its relay address and always sees packets from that address. Below it,
the runtime measures the path to the other player from the game's own socket (12 signed probes, 100 ms apart, after the path
answered once), reports to the server, and moves the game's packets to the direct path when the server says it is better.

- Source: runtime network captures of 15 NHL 20 1.00 matches (2026-12-10 to 12-14). One unconnected UDP socket carries the
  match, it is open long before the match, and the longest pause in sending was 0.71 s.
- Signed: HMAC-SHA256 with a one-time secret per match; packets from other addresses or with a wrong secret are dropped.
- Back to the relay for the rest of the game after 2.5 s without a signed packet; the other player is told over the relay.
- Not started without `CROSSCREASE_NHL20_RELAY_ONLY`, for modes on the dedicated game server, or with an older server.
- Receiving skips datagrams that are not for the game (at most 64 in one call) instead of reporting "nothing there" after
  each one.
- Addresses are never logged.
- The route lines ("One-on-one game: ...") are written as warnings: the default filter `*:warning` hid them at info
  level, so a player's report could not show which way a game was connected.

Checks: `shadps4_net_test` did not link on main (`Desync::Datagram` missing since the desync diagnostics); a stub fixes it.
61 older tests and 7 new ones over real UDP pass (direct, relay, no offer, one direction blocked, direct path stops, strangers).

Played on 01.20 (build 3796729) with two local clients, the computer playing both sides, and simulated delays:
- Direct 12 ms against 62 ms over the relay (round trips): direct. A full Online Versus game; the direct path was broken on
  purpose in the 2nd period and the game went on over the relay to the end, 1-3 on both sides. Online Shootout the same way.
- Relay faster (14 against 83 ms), one direction blocked, or the opponent on an older runtime: relay from the start.
- NHL Threes Online: game server, no direct attempt.
- When the path breaks, the picture stands still for about 2.5 s, then the game continues by itself.
- The log has one line per decision and no address of the opponent.
Not seen: a full-length game direct to the final whistle, and two real home networks.

## 2026-12-27 - Borderless full screen by default

The start program had no display option, so every player got the 1280x720 window of the default config. It now takes
`-Display borderless|windowed` (default borderless) and sets `full_screen` / `full_screen_mode` for the session only.
Checked with the released runtime 0.2.17 and the new start program on a hidden desktop: 3840x2160 without a title bar by default,
1280x720 client with `-Display windowed`, F11 switches both ways, config.json restored; also started through the launcher.
Started through the launcher on the visible desktop too: the game took the focus from the launcher and covered the taskbar. F11 does nothing while 0.2.17 prepares its pipelines (window thread busy; 0.2.19 changed that).

## 2026-12-26 - Computer-played test games (`-ComputerPlays`)

Goal: an online test game that plays itself, so two local clients can finish a game with no pad
input during play. Base: main 16e8ca26, NHL 20 1.00 (CUSA15447), two local clients, Threes Online.

**Result.** The function at vaddr `0x756150` gives a controller a skater (arguments: controller
record, player; returns whether it did). Turned into `xor eax,eax; ret` no controller ever gets a
skater and the computer plays all of them. It is a test patch, `patches\test\nhl20-test-computer-plays.xml`,
added by `-ComputerPlays` on `tools\online_test.ps1`, `run_nhl20_online.ps1` and `run_nhl20_game.ps1`.
Release packages do not take `patches\test`.

**How it was found.**

1. The live rink skater table (vaddr `0x6228730`, 12 x `0x1870`) has a byte at `+0x12` that is 1
   for exactly the one skater each player controls. Writing it does nothing: it is rebuilt every frame.
2. Its writer (`0xaf2bd6`) copies bit 3 of a flags word in the game's published per-player state:
   state object = `[[[0x61bbfe8]+0x3d0]+0x48]`, flags at `+0x1a8b8 + team*0x11100 + player*0x26f0`
   (second copy `+0x22200`).
3. A hardware write watchpoint on that word (small debugger attached to the running client) showed
   the writer at `0xb05694`: bit 3 = not bit 4 of the byte at player object `+0x284`.
4. That byte is the number of the controller that holds the player, `0xff` for none. Its setter
   `0x554870` has one caller, inside `0x756150`; `0x7552b0` releases a player (also clears the
   controller record's player index).
5. Controller records: `0x6182b50 + 0x560 + n*0xd0` (`+4` controller number, `+5` index of the held
   player or `0xff`); number = team * 6 + n, the two players of a Threes Online game are 0 and 6.
   Player objects by index: table at `0x61c4248`.

**Evidence.**

- Changed in a running game on both clients (code bytes plus releasing the two held players by
  writing `0xff` to player `+0x284` and controller `+5`): the control markers went away, the
  computer played all six skaters and scored, and both clients stayed identical for the rest of the
  period (same tick and puck position read from both every few seconds).
- With the patch file from the start of both clients (`.run.json` shows `ComputerPlays: true`, the
  bytes at `0x756150` read `31 c0 c3` after load): the game started with no control markers and
  the first goal came within a minute. Pairing, Select Players and Select Arena took the pad as usual.
- That game ran to its end with no pad input after the arena choice: three periods, the screens
  between periods went on by themselves after their 30 s timer, both clients read the same tick and
  puck position at every check (every 45 s), and the test server stored the result (Threes Online,
  Timed Periods, 360 s played, final score 9-2) with one score line per player.

**Tried before and without effect** (all on the running game): skipping the online loop of the
side-list builder `0x25cb10` and clearing `IsAssigned` in its helper (`0x25e2ab`);
`gEnableAttractModeGameplay` (value byte `0x643f650`) during a game;
`gFEGameModesLoad_EnableControllerSetup` (value byte `0x5fe5dd8`) before a game.

**Reading the running game.** The Windows runtime maps the game image twice. The view at
`0x101f0000000` has the same code but its data is not the live data; the live image is a low
mapping that differs per start (`0x57b0000` to `0x5a60000` seen). Find it per process by known code
bytes and check a live value (rink half width at `0x6184450`: 12.954, in Threes 9.715). Code
written through either view shows in both.

**Limits and open points.**

- 1.00 only; both players of an online game must use it, or the two games compute different matches.
- Switching during a game from outside is possible (as in the first evidence point) but the two
  clients are changed a few frames apart. It held in the one try; a clean switch would have to
  happen inside the runtime at the same game tick on both. Not built.
- A full game was run only in Threes Online. Online Versus Competitive was checked later the same day
  for the first two minutes of several games (no controlled skater on either client, both clients in
  step, goals scored). Shootouts (the shooter is a controlled player) and goalie-controlled modes are
  unchecked.
- Detaching the debugger while a watchpoint was armed closed one client once (a pending
  single-step exception reached the runtime's handler). Suspend the threads before clearing the
  debug registers.
- Seen twice more, with and without changes: after "Lost connection" in Threes Online, OK leaves
  the client on the empty blue background (also when the other client closed). Not looked into.

## 2026-12-26 - CrossCrease NHL 20 0.2.18

Release from 546085e9 with startup recovery, menu texture tracking and the verified
presentation and controller changes. The runtime title uses git describe. Configure
the final Windows Release build at the annotated tag and check the title on launch.

## 2026-12-26 - Recover damaged settings before Play

At 0eb895b3 two startup traces showed the same JSON parser failure, only the second
after session cleanup. PlaySession reads users before the try block and config inside it.
The traces do not identify the files directly. Validate both before session backups so
cleanup restores repaired files. Stage and check defaults before replacing each original.

Windows build_start_program.ps1 and seven isolated starts with a stub executable passed,
including missing, individual and simultaneous malformed files, empty profiles and valid
custom settings. Checked backup bytes and post-exit contents. Separate locked-file and
invalid-default checks preserved the original. No game or Wine run.

## 2026-12-23 - Menu letters: the fix of 2026-12-10 missed writes before the upload

NHL 17 still showed garbled letters with its port of 8ece6e33 and got a complete fix (nhl17 61382485).
Checked against this repository's own texture cache: same gap here.

- 8ece6e33 compared the protected range before and after the upload. A write between `TrackImage` and that
  first look had already removed the protection, so both looked the same and the write was lost.
- Now: after every upload a registered image must still be protected over its full range
  (`MarkDirtyIfUnprotected`). If not, it is uploaded again on its next use. `ExpandImage` and the merged-mip
  path protect before they upload, as `UpdateImage` already did.
- Different from NHL 17: `CopyMip` clears the dirty mark of its destination, so in the merged-mip path a
  caught write would be forgotten again. The check also runs after `CopyMip`, unless the merged image holds
  GPU-drawn data, which an upload would overwrite. `CopyImage` in `ExpandImage` clears the mark too. Left
  alone, because that path always carries GPU-drawn data: a guest write there can still be missed. Not seen.
- Test: CUSA15447 01.00, RTX 5090, muted, 1280x720, Precise, pad pipe, local server, old and new code side by
  side. Diagnostics builds (not committed) hashed the bytes really uploaded for each 256x256 texture and
  compared guest memory with them on every later use while marked clean. About 400,000 checks per build over
  home, Versus hub, Leaderboards, team select and a hub visit after a server restart. New code: 4 late writes
  to 256x256 textures caught, 0 lost, all text complete.
- The old code lost none in that run either, so garbled letters were not reproduced here. The evidence for
  the gap in NHL 20 is the code and the NHL 17 result.
- Clean builds, one CPU vs CPU Play Now game each (PIT at NSH, part of the first period, pause menu): text and
  picture right. Play ran at 59.8 fps on average with both, 6 late frames each in about two minutes; cutscenes
  30 fps with both. No extra uploads during play.
- Debug log (`Render.Vulkan:debug`, "was written around its upload"): the five 2048x2048 lines per cutscene
  frame are shadow maps from `ResolveDepthOverlap`, which refreshes without protection and clears the mark
  itself, so no extra upload follows. 960x540 lines in menus do mean an extra upload, a few per second.
- Not tested: a full match, an online match, AMD, Proton.

## 2026-12-22 - Clean release-build checks

Rebuilt c1225be9 against version 0.2.17. Two muted CUSA15447 01.00
clients on one Windows machine reached Online Versus, passed puck drop
and remained in first-period gameplay under repeated 250 Hz SDL stick
bursts, button and trigger input. Five-second windows during bursts
showed 0 states left and mean newest-sample ages of 1.8 and 1.5 ms.
A separate Play Now launch used default paced timing with no latency
probe and reached gameplay with the same input paths. No full match,
internet, physical pad, 60 Hz monitor, AMD or Proton test in this pass.

## 2026-12-22 - Controller queue and frame presentation

Combined f2fce580 (local controller work) with 162742b7, including the
0.2.17 sources. Release build, Windows RTX 5090, muted isolated CUSA15447
01.00 Play Now, PIT vs NSH. The precommit executable identified itself
by the older local HEAD. The tests used the merged source tree.

Changed timing through the pad pipe in one match. Each block had 18 R2
axis pulses and ran near 60 fps. Median pad-to-screen in ms from the
runtime probe, in order: vblank 41.1, paced 37.1, ready 36.35, paced
33.45, vblank 47.0, paced 37.3. This tracks the next displayed frame,
not visible player response or physical input delay.

Repeated 900 ms SDL left-stick arcs at 250 Hz with paced timing. In a
full five-second flood sample, up to 21 reports remained queued and the
newest returned state averaged 19.7 ms old. After switching to coalesce,
two full windows had zero left and ages of 1.6 and 1.7 ms. Exclude the
mixed window. This uses synthetic events and the game reads up to 16
states about 30 times per second. Recheck hardware, online sync and
different displays before generalizing. Preserve button and touch edges.

## 2026-12-21 - Crash reports #105, #106, #108 (runtime 0.2.17)

- **No logs in any launcher 0.20.2 report:** the released launcher profile looks for
  `user\log\shad_log.txt`, while the runtime writes `nhl20_log.txt`. Fixed on launcher main
  4baeaf4 (both names, newest wins), not released. Until then crash reports carry only crash.txt.
- **#105, #106 (same PC, GTX 1650, Windows 10):** `kind=exit code=0xc000001d` (illegal
  instruction). The runtime is built with `-march=x86-64-v3` (CMakeLists.txt), so a CPU without
  AVX2/FMA/BMI stops like this. Not confirmed: the report has no CPU model. Nothing checks the
  CPU before start; a clear message at start (runtime or launcher) would turn this into an
  understandable setup error.
- **#108 (RTX 3080, 652 s uptime):** assert `regs_shader.h:247` "Shader binary info not found":
  `SearchBinaryInfo` found no shader header within 0x4000 words of the shader address the game
  set. The release exe has no PDB, so the `runtime_rvas` cannot be symbolized (llvm-symbolizer
  only gives nearest exports). Keeping symbols for each release would make such reports readable.

## 2026-12-20 - Runtime 0.2.17

Release from 0aaec649. See the Be A Pro pressure retest and runtime diagnostics checks below.
The texture race is fixed. The original crash had no attached log to confirm its exact cause.

## 2026-12-20 - Runtime 0.2.16

Coordinated relay release for both players. See the two-client checks below.

## 2026-12-20 - Relay-only Online Versus

Based on 98441e4c. The Windows online start program and development script
enable a guest UDP allowlist for the advertised relay sites. This blocks
local discovery and direct game datagrams. The signed-in client polls both
sites independently of native QoS and submits five measurements per site.
Requires coordinated server and runtime rollout.

Built the runtime and start program on Windows. Two isolated PS4 CUSA15447
01.00 launches through the online script signed in, measured both local
sites, joined Competitive and reached the opening faceoff. Both directions
showed increasing relay packet counts. This check covers local match setup
and early play. Internet latency and a full game remain unverified.

## 2026-12-19 — Live rink positions on PS4 1.00

An offline report showed a stationary puck followed by a 17 m jump while the
clock ran. Reproduced on Pittsburgh at Edmonton in Play Now. Compared two
sets of simultaneous position reads with the separate game position table
(see documents/live-rink.md). Switched the reader from a stale puck and a
skater trajectory point to the current puck and skater body positions.
The feed format and the shared website renderer are unchanged.

Windows Release build and a second offline match passed. In 400 paired
reads the old puck jumped 14.26 m, the new one at most 1.62 m. The local
server parser, store and snapshot plus website live cleaner preserved all
509 reported frames with their coordinates and timestamps. Online Versus
and production broadcast playback were not tested.

2026-12-17 — 0.2.4 release from v0.2.3. Compared the previous package default (discord_rpc_enabled false) with its Windows build (RPC compiled out). The launcher seeds missing files only. General.crosscrease_discord_presence defaults to true independently of that unused flag. Set it to false to opt out. Includes the log fixes. Excludes unrelated pending gameplay work.

2026-12-17 — Discord logo badge. Verified the public square CC icon matches the website source by SHA-256. Checked the NHL 20 serialized activity includes the icon URL as small_image, CrossCrease as small_text and the original cover, details and timer. Built and checked the extracted Windows package. Badge rendering depends on Discord fetching the external image. The owner visually confirmed the badge in Discord Desktop during the isolated Windows test of CUSA15447 01.00 on 2026-12-17.

2026-12-17 — Discord controls the platform heading. Used the details field for 'Plays on CrossCrease' per Discord's Setting Rich Presence guide. Verified the serialized SET_ACTIVITY payload retained the NHL 20 app ID, cover and start time. Rebuilt and checked the extracted Windows package.

## 2026-12-17 — Discord Rich Presence for NHL 20

Verified the NHL 20 application and its cover asset in the Discord Developer Portal. The Windows build disabled RPC and the packaged General settings defaulted to false. Enabled both defaults, kept existing settings and replaced the inherited app ID and artwork URL. The emulator starts presence after module load and shuts it down from the quick-exit handler. A local handler test with the bundled Discord serializer verified the app ID, cover key, start timestamp and cleanup calls. Built the Windows Release target without LTO. Verified clean shutdown with Discord absent, the packaged app ID, default setting, licenses and extracted executable startup with --help. Live Discord display still needs verification.

## 2026-12-15 — Document measured 120 Hz gameplay and remaining scene limits.

Final 1.00 900p Pittsburgh at Calgary, CPU Play Now, -FrameStats without -ProfileScopes. Grouped frame stats by sceVideoOutSetFlipRate. First rate 0 stretch through the whistle: 48 samples, mean 119.98 fps, minimum 118.98. Scoreboard 19:40 to 18:50 over 10.16 seconds. First five arena samples averaged 43.28 (34.1–48). First post-whistle rate 1 stretch: 9 samples, 93.08 average, low 45.04. Next rate 0 sample 62.66 then 119+. Variations in camera and system load limit comparisons. This was not a full game benchmark.

## 2026-12-15 — Keep the GPU command thread running during single-page CPU reads.

Compared two profiled 1.00 CPU Play Now runs, Pittsburgh at Calgary 900p. After changing single-page reads to use the synchronized snapshot path, first 25 one-second samples starting at the first gameplay interval over 1.05M recorded commands averaged 119.84 vs 108.10 fps. Clock 19:52 to 19:27 in 5.09 s. First five entrance samples over and following 950k commands averaged 33.86 vs 30.72. This is a shared machine and the game varies between runs. Read faults no longer mark pages CPU dirty. Exact fallback and validation of GPU ownership at commit remain.

## 2026-12-15 — Reduce repeated texture searches and layout calculations during rendering.

NHL 20 1.00 Pittsburgh at Calgary 900p, -ProfileScopes with another session active. Tested the first-page exact lookup and per-binding layout reuse through intros, faceoff and play. The arena shot still took 28–36 fps for roughly 4800 draws per frame. In one 1003 ms interval 30 buffer downloads blocked the GPU thread for 281 ms, with 36 guest reads across job threads. No isolated speedup established.

## 2026-12-15 — Experimental 120 Hz pacing

CUSA15447 01.00, offline CPU Play Now, Pittsburgh at Calgary, 900p, Ryzen 9800X3D and RTX 5090.
Used run_nhl20_game.ps1 -BaseOnly -FrameRate 120 -FrameStats and timed control_nhl20.ps1 screenshots.
The packaged start program fixed the frequency at 60. It now accepts 60 (default) or 120.
The baseline logged rate 1 at 60 fps in menus and rate 0 in play. A rate 0 request alone
does not guarantee 120 frames. The first uncapped build showed both goalie introductions near
120 and 19:32 to 18:43 in 10.16 real seconds during play. This did not reproduce the earlier
half-speed observation. The opening rush still missed refreshes.
The driver now handles rate 1 like rate 0 only at 120 Hz. After an empty slot it sends the
vblank event and waits for one late frame until the next deadline. No duplicate frames are generated.
The first recovery test hit a Vulkan device loss in the intro while a full build was running.
On the repeat without concurrent compilation the same build passed that scene. Cause unknown.
The entrance was still expensive (roughly 30–52 fps), goalie introductions reached 120,
and play after the initial rush sampled 116.84, 118.46 and 117.84 fps with 19:20, 18:55,
18:30 on the clock at 5.09 second intervals. This is a target, not a sustained minimum.
Online and updates untested. Windows cross-drive worktrees need the local CMake cache option
ALSOFT_UPDATE_BUILD_VERSION=OFF because OpenAL prepends its source tree to an absolute gitdir.

## 2026-12-14 — live rink: all stats, delayed penalties, stray dots

Owner asked for the missing stats rows on the website's live rink, a delayed-penalty sign, and why dots
sometimes stand where no player is. Details and evidence: `documents/live-rink.md`.

- Every team stat is a named game variable (vtable 0x56ae3a8: name pointer at word 1, FNV-1 hash in
  the low 32 bits of word 2, value record at word 12 + 0x20). Two sets exist; the live one is the set
  nearest to the Team_Score object the scoreboard binds. Found by searching the heap for the names in
  the eboot's string table, then watching values change against the pause screen.
- `Team_DelayedPenaltiesWaiting` is the delayed-penalty signal ([0, 1] while the arm is up on away);
  `Game_DelayedPenaltyCount` only counts after the whistle.
- **Correction:** slot team 0 is the home team, not 1; +0x28 is the goal line the team attacks. The
  two old mistakes cancelled out for `homeDefends`, but the home goalie was drawn with the away team.
- Stray dots: penalty-box players (slot byte +0x10 is 0 in the box), players frozen between periods
  (`Game_IsPeriodOver` / `Game_IsIntermission`), and a pulled goalie (`Team_GoaliePulled`) are now
  left out. Replays and pauses still freeze the dots where play stopped.
- Tested offline with the new `CROSSCREASE_LIVE_DUMP` switch through a full period and into the next:
  stats equal to the intermission screen, delayed flag, box player hidden, empty rink at period end.
- Test clients in `data/user` had readbacks Relaxed (1), which brings the hair defects back; set to
  Precise (2) like the release defaults.

## 2026-12-13 — live rink

Found NHL 20 1.00's rink state in memory on a Play Now CPU match (Kings at Penguins) and taught the
live reader (`src/core/crosscrease_live.cpp`) NHL 20's own layout. Addresses, method and evidence:
`documents/live-rink.md`.

- Clock ticks, period, puck, 12 skater slots (0x1870 apart, position at +0xf80, team at +0x1c) and
  the two goalies, all checked against screenshots across three periods (ends swap each period).
- Team 1 in the skater slots is the home team: every home shot followed a team-1 skater carrying
  the puck (160 s watch of the shot counter).
- Scoreboard bindings: vtable 0x56ae620, value record vtable 0x5795530. Score, shots, hits, blocked
  shots and faceoffs matched the pause screen; time on attack, passing, penalty minutes and power
  plays are not bound by name in NHL 20 (time on attack has an unnamed value record).
- Offline check with the new build: "started (NHL 20 1.00)", "match found", "team stats found",
  60 FPS in play, no match reported in the menus.
- Reports use the signed-in shadNet connection (command 51); no new connection is opened, and the
  pace slows to every 5 s when the server says the match is not online.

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

## 2026-12-10 — second EA sign-in hung on "CONNECTING" (fixed in the runtime)

Repro: sign in to Online Versus, restart the local server (`nhl20-server restart`) or
kick the player (`nhl20-server kick NHL20P1`), press OK on LOST CONNECTION, enter
Online Versus again: the game stayed on CONNECTING forever. Kicking only the Blaze
connection hangs the same way, so PSN was not the cause.

Server side, the second attempt stopped after the Nucleus `/connect/auth` 302 for
client `nhl-2020-ps4`: `POST /nv2/auth` and Blaze `Authentication.Login` (1/10)
never came. Client side (log filter `Lib.Http:Debug`) the 302 arrived and was
queued, but the game never read it; stack samples showed the SimThread running
its normal frame loop. With `Lib.Kernel:Info Core.Linker:Info` the log shows why:
NHL 20 calls `sceKernelLoadStartModule("/app0/nhl/data/kettle//EAWebKit.prx")`
for every EA sign-in and `sceKernelStopUnloadModule` afterwards. The runtime's
unload was a stub and the reload returned the old handle without running the
module's start again, so the second sign-in ran against a used, never re-started
EAWebKit.

Fix (runtime, branch `nhl20-online`): `sceKernelStopUnloadModule` runs the module's
stop entry (DT_FINI) and marks it stopped; loading it again restores its writable
segment from the file, re-applies the relocations inside it and runs the start
entry. Log: `Module reset for reload : EAWebKit.prx (1 writable segments, 2826
relocations)`. Verified on 1.00: two server restarts in a row, the client signed
in again each time and reached the Versus hub (record, rank, rating shown).
Also seen: right after a Blaze-only drop the game first tries to resume its old
Blaze session with a bare Ping; the server refuses it ("session resume refused")
and the game shows the lost-connection message, as intended.

## 2026-12-10 — missing letters in menus: cause found and fixed (runtime)

Reliable repro: enter the Versus hub after one or two server restarts in the
same session (see the entry above). On the old runtime the small hub text lost
most letters ("PLAYE  L E", "RECENT GAT£ES", "1" of "1000" missing) and some
slots showed wrong glyph shapes. It never recovered by waiting, so the text
texture kept old bytes.

Not the cause: the missing dumped system fonts warning (NHL 20 draws its text
with Scaleform and its own fonts and does not import libSceFont), and the
runtime's "hot page" buffer shortcut. A test build that forced hot pages to be
re-read still lost letters, because image uploads read guest memory directly
(`ObtainBufferForImage` copies from guest memory unless the GPU wrote it).

Cause: a race in the texture cache. `UpdateImage` write-protects the texture,
then `RefreshImage` copies guest memory and `UploadImage` clears the Dirty flag
at the end. The game thread writes new glyphs into the text texture at the same
time; a write after the copy faults, marks the image CpuDirty and unprotects
it, and the flag clear right after wipes that. The texture then stays stale
and unprotected, so no later write is noticed either.

Fix (runtime `nhl20-online`, 8ece6e33): `RefreshImage` remembers the protected
range before the copy; if it changed during the upload, the image is marked
CpuDirty again and re-uploaded on its next use. Verified on 1.00: four hub
visits around three server restarts, main menu and the Leaderboard Options
dialog all showed complete text (old runtime: letters lost in 2 of 2 and
2 of 3 visits). The change is in shared texture-cache code: at worst it costs
one extra upload. NHL 17 not re-tested with it yet.

## 2026-12-10 — the runtime moves into this repository

Owner decision: the NHL 20 runtime is NHL 20's own, in this repository (`CrossCrease/nhl20`), and
NHL 20 fixes go only here, never into the NHL 17 runtime. Merged with full history: NHL 17 runtime
release 0.4.16 plus the three NHL 20 commits from the NHL 17 repository's `nhl20-online` branch
(dec9b976 system HTTP, 697a6d5a module reload, 8ece6e33 texture upload race). Those commits never
reached NHL 17's `main`, so no NHL 17 release carries them. The runtime's `.gitignore` ignored
`/devlog.md` (NHL 17 keeps it private); that line is removed here so this log stays tracked. The
copy still holds NHL 17 scripts, patches and packaging; the README lists them as inherited and
unchecked for NHL 20.

## 2026-12-11 — CrossCrease friends panel in NHL 20

Owner decisions (workspace AGENTS.md, "Friends, CrossCrease ID and the friends panel"): one
CrossCrease ID per player, one friends panel for every game (the NHL 27 Faceoff panel, now the
public repository CrossCrease/friends-panel, submodule `externals/friends-panel`), F3 everywhere.

- NHL 20's part (`src/core/crosscrease_friends.cpp`): requests go as shadNet command 52
  (CrossCreaseFriends) to the NHL 20 server, which passes them to the ID service (`act`). The
  shadNet client already strips the reply's error byte; the body is `{"status","value"}` JSON
  (first version expected the byte and showed "cannot be reached").
- LoginRequest field 7 carries the launcher's ID ticket (`CROSSCREASE_ID_TICKET`), field 8 the
  game version (`01.00`); the server links the account on sign-in.
- Hooks: `sdl_window.cpp` gives events to the panel before the game's keyboard/mouse libraries;
  `imgui_core.cpp` adds its font, feeds input before `ImGui::NewFrame`, draws it after the layers
  with `io.FontGlobalScale` at 1 (the runtime's overlays use 0.5), and keeps drawing while it is
  visible. Opening it releases held keyboard/mouse keys (`Input::ReleaseKeyboardAndMouse`) and
  pauses mouse-to-joystick/gyro/touchpad.
- Tested locally (two players, server20 branch `friends`, local ID service, TestAnn/TestBob):
  F3 opens the panel; TestBob shows "NHL 20 as NHL20P2 · Online"; chat both ways with the notice
  on the other client; VS → Casual → notice with Accept on player 2 → both show "You vs ...".
  Tested with the pad pipe's new `key`/`mouse`/`text` commands (window in the background).
- Open: server20 matchmaking does not yet keep accepted challenge pairs together (the panel says
  "You will only meet ..."); the server reports every player as "online" (no searching/match
  status from Blaze yet); where-in-game (`Host::where`) not researched for NHL 20 yet.

## 2026-12-11 (later) — sharp panel text, challenge pairing test

- Owner: "always make sure the ui is rendered in high resolution so the text is sharp" (now in
  workspace AGENTS.md). Zoomed screenshots (4x nearest neighbour, System.Drawing) showed the
  panel's 11-14 px text soft: stb_truetype has no hinting, and the panel scaled to 0.95 at 720p.
  Tried: PixelSnapH + no oversampling (crisper but uneven letter spacing, "NHL20P 2"); a per-font
  FreeType loader (ImFontConfig::FontLoader) asserts in ImGui 1.93 WIP (`imgui_draw.cpp:3133`,
  loaders with LoaderInit "Unsupported yet") and the runtime exits right after Vulkan start.
  Fix: whole atlas on FreeType with light hinting (`imgui_core.cpp`, `imgui_freetype.cpp` added to
  Dear_ImGui, its include dir made PUBLIC), panel scale minimum 1.0, whole-pixel sizes. Result:
  clean hinted text with even spacing at 1280x720.
- Challenge pairing (server20 `friends`): accepted challenge → both searched Competitive → the
  server paired exactly the two friends, challenge `matched`, both reported `match` to friends.
  Then both clients stayed on FINDING OPPONENT with 4/67 mesh-disconnect reports; a control run
  without any challenge stalled the same way, so this is the existing peer connection flow, not
  the friends code. In an earlier run both clients went further (4/3, 9/28) and then both
  processes ended at the same second with no crash record (cause unknown, not reproduced).
- Seen once on the home page: "ACCESSIBILITY" tile text partly garbled (missing-letters bug family).

## 2026-12-11 (afternoon): friends panel responsiveness check

- Owner asked for a highly responsive panel. Measured with NHL 17 (1.00) and NHL 20 clients side by
  side, pad pipe commands with reply timing and logging (since removed) in the window loop, the
  pad pipe and the panel's FeedInput: every command is pushed and taken by the main loop within
  0-3 ms; a click registers on the next frames even when press and release land in the same frame
  (ImGui input trickling splits them); a chat message reaches the other game within about 1 s
  while the panel is open (1 s poll plus an immediate refresh after sending).
- Trap found on the way: a test script called with `powershell -File script.ps1 -Lines "a","b"`
  gets only the first string, so only the first pad pipe command was ever sent. That looked like
  16-60 s input stalls after F3 and lost button releases. Pass one string with a separator instead
  (the scratch `pipe.ps1` now splits on `|` and prints how many lines it sent). Two fixes made for
  the imagined stall (SDL_WaitEventTimeout instead of SDL_WaitEvent; panel as the only mouse source)
  were reverted: not needed.
- Main thread sampled with a small ctypes stack sampler (SuspendThread + GetThreadContext, exports
  of win32u): idle in NtUserMsgWaitForMultipleObjectsEx (SDL's WIN_WaitEventTimeout), as expected.
- Panel repository renamed by the owner to CrossCrease/CrossCreaseNet; `.gitmodules` updated.

## 2026-12-12 — first runtime release (0.1.0), packaging

- Until now the launcher's NHL 20 profile installed the **NHL 17** runtime (NHL 17's feed): NHL 20
  players had none of the NHL 20 runtime fixes, no online files and no friends panel. Release 0.1.0
  gives NHL 20 its own package and feed (`crosscrease-nhl20-feed.json` from this repository).
- **Found: NHL 17 code patches were applied to NHL 20.** `tools/run_nhl20_game.ps1` (inherited from
  NHL 17) combined `patches/nhl17-compat.xml` into every launch. The runtime matches patch entries
  only by `AppVer` and `AppElf` (`src/common/memory_patcher.cpp`, `ApplyPatchesFromXML`; the
  `Title` attribute and `<TitleID>` are ignored), and addresses are eboot-relative, so NHL 17's
  "shot crash guard (1.00)" wrote 20 bytes at eboot+0x11bb2e0 and 6 bytes at eboot+0x2763682 into
  NHL 20 1.00's code in every scripted test since 2026-12-09 (all online tests included). Players
  were not affected: the launcher's Play ran shadPS4 directly without `-p`. Removed the NHL 17
  patches from this repository; the scripts and the start program only take `patches/nhl20-*.xml`.
  Earlier test results that might have been touched by those bytes (random crashes or wrong
  behaviour in scripted runs) should be re-checked against this.
- New `tools/start/CrossCreaseNhl20.cs` (`tools/crosscrease-nhl20.exe`), ported from NHL 17's
  start program: NHL 20's system-HTTP host overrides (redirector, `rl.data.ea.com`,
  `pin-river.data.ea.com`, `demangler.ea.com`), no resolution/frame-rate options, no NHL 17 patches.
- `online/` (tracked): NHL 20's public connection files, default server `nhl20.crosscrease.com`
  (DNS A record already points at the rented server, 94.23.23.196; no wildcard). Same CrossCrease
  CA as NHL 17 (cert sha256 E84CAE6F…, identical files), so the live server's existing CA key
  signs NHL 20's redirector/Blaze/sign-in certificates too.
- Friends panel bumped to CrossCreaseNet ef75b29 (player list), the same as NHL 17 0.4.17.
- **Package test (1.00, base game):** unzipped the 0.1.0 zip into a scratch folder, started
  `tools\crosscrease-nhl20.exe play -Game … -DataDirectory <fresh folder with P1's saves>
  -ServerAddress <server> -OnlineId NHL20P1 -BaseOnly` like the launcher does. Signed in to the
  local server20 (`friends` branch) and reached the main menu with the Online Versus hub tile;
  F3 opens the panel and its requests (shadNet command 52) reach the server. The panel showed
  "Friends are not available right now" because the local server's `config/crosscrease-id.json`
  points at a local ID service (127.0.0.1:8718) that was not running. Config and users.json were
  restored after close, no password written.
- Test trap (same as NHL 17): the runtime binds game sockets to the PC's LAN address, so a local
  server on 127.0.0.1 gets the redirector call (system HTTP) but the Blaze TLS connection never
  completes and the game shows NETWORK CONNECTION ISSUE. Run the test server on the LAN address
  (`public_address`/`bind_address` in `config/server.json`), or set `SHADPS4_LOCAL_IP` as
  `tools/online_test.ps1` does.
- Noticed: the window title still reads "shadPS4 CrossCrease/v0.21.0"; the `window-title` work
  (CrossCrease20 | NHL 20 …) was never merged. Menus run at 30 FPS in the overlay counter.

## 2026-12-12 — own server ports, release 0.1.0 published

- **Port clash found:** `nhl20.crosscrease.com` and `nhl17.crosscrease.com` are the same server with
  one IPv4 address, and NHL 17's live server already holds 3131x, 42230 and 1004x. Found by listing
  the server's listeners (`ss -ltnu`). NHL 20 now has its own block: sign-in TLS 32318, PSN WebAPI TLS
  32319, CTS 32314, QoS 32316, redirector 42231, Blaze 10141/10142, admin 10150 (plain 32313/32315
  off). The demangler stays on 3658 (free on the server).
- **Redirector port:** the game's redirector URL has 42230 built in. The runtime's HTTP host override
  (`SHADPS4_HTTP_HOST_OVERRIDES_JSON`, `http.cpp` `ParseHostOverrideTarget`) accepts `host:port`, so
  the start program and `run_nhl20_online.ps1` map `spring18.gosredirector.ea.com` to
  `<server>:<redirector_tcp_port>` from `online/server_connection.json`. No runtime change needed.
- **Checked on 1.00:** two local players (`online_test.ps1`, live-branch server on 127.0.0.1 with the
  new ports) signed in, entered the Versus hub (record, rating 1000, "Players online: 2"), were
  matched and played at 60 FPS (menus 30). The packaged start program signed in to a LAN server and
  then to the live server from the Internet; F3 showed the CrossCreaseNet panel.
- **Pitfall, fixed:** the friends panel reads the shared ID file `%APPDATA%\CrossCrease\crosscrease-id.json`
  (`externals/friends-panel/src/id_account.cpp` `FilePath`). On a developer PC that is the developer's
  real CrossCrease ID, so the live test linked test account NHL20P1 to it (link removed on the ID
  service afterwards). `online_test.ps1` now sets `CROSSCREASE_ID_FILE` to `data-p<N>\crosscrease-id.json`.
  For tests with the packaged start program, set `CROSSCREASE_ID_FILE` yourself.
- Published: tag `v0.1.0` (main a8fbeb0c), GitHub release with the ZIP (sha256 1b123784…), feed and
  SHA256SUMS; launcher 0.18.1 attached. Checked the exe holds the bumped panel (strings new in ef75b29).

## 2026-12-12 — Resolution options, frame rate 120

### Resolution options

- **Where the size comes from:** NHL 20 1.00 `eboot.elf` (segment 0 maps vaddr 0 at file offset
  0x4000). The renderer setup at vaddr ~`0x2a26f13` picks a size table with `vblendvps`: `0x4b23180`
  `{1600,900,1600,900}` (base PS4, `r14d == 0`) or `0x4b23190` `{1920,1080,1920,1080}` (Pro), stores the
  scene width/height to `[r12+0x5c]`/`[r12+0x60]` and the four lanes to `[r13+0x38]`. The picture size is
  set by immediates (`mov esi,0x780` at `0x2a26f20`, `mov edx,0x438` at `0x2a26f25`,
  `mov dword [r13+0x58],0x780` at `0x2a26f63`). A second scene target uses `vmovups xmm0,[0x4b23230]`
  `{1600,900,…}` and `movabs rax,0x38400000640` at `0x2a2aae9`. Found by searching the ELF for the
  1600/900 and 1920/1080 pairs and reading the code around them. The struct default (`0x4b368a0`, next to
  a 1280x720 `movabs` at `0x2a26c4c`) is overwritten later and does not need a patch.
- **How it was checked:** new opt-in runtime log `SHADPS4_LOG_RENDER_TARGETS=1`
  (`texture_cache.cpp` `RegisterImage`, one line per new size/format, width ≥ 512). Unpatched gameplay:
  1600x900 scene targets (B10G11R11, D32, D32S8, R32, R8G8B8A8, R8G8, R8Uint, R8Unorm) plus 1920x1080
  picture targets. With the patches every scene target is 1280x720, 1920x1080 or 2560x1440; the 1440p
  patch also makes the picture targets 2560x1440 (and adds 1280x720 half-size effect targets). Without
  the picture lines a 1440p scene would be drawn into a 1080p picture.
- **Measured** (1.00, data-p1, CPU-vs-CPU Play Now, 90 s of gameplay each, RTX 5090, 60 FPS cap):
  720p 59.8 FPS, GPU 20 %, 95 W; 900p 59.3 FPS, 20 %, 98 W; 1080p 60.0 FPS, 19 %, 99 W; 1440p 59.5 FPS,
  25 %, 118 W. Pictures and HUD correct in every size (screenshots during play). On this card the game
  is not limited by drawing pixels, so 720p shows no gain here; it draws 36 % fewer scene pixels than
  900p, which is what helps a weak graphics card. Not yet measured on a weak card.
- `SHADPS4_DEBUG_GPU_LOAD_MB=1024` is not a way to compare resolutions: its cost is per frame, not per
  pixel (900p and 720p both averaged 23.9 FPS under it).
- Test pitfall: on team select the game ignores the first presses for a varying time, and Triangle on the
  main menu unpins tiles. Drive each step and check a screenshot before the next press.

### Frame rate 120

- With `vblank_frequency = 120` the menus run at 60 (flip rate 1) and gameplay asks for every vblank
  (flip rate 0, up to 120 FPS in the log), but the **game clock ran at about half speed**: at 60 it
  ran 25 game seconds per 5 real seconds (steady, six intervals); at 120 it never passed 12 per 5 s.
  Read from scoreboard screenshots 5 s apart in a Play Now match. So NHL 20, unlike NHL 17, ties its
  game speed to the display rate; there is no 120 choice. The start program stays at 60;
  `run_nhl20_game.ps1 -FrameRate 120` remains for research only.
- Released 2026-12-12 ~23:00 UTC: tag `v0.1.1` (main b6330ab0, runtime rebuilt from it), zip sha256
  a557ea38…; launcher 0.18.2 (profile choice, minimum nhl20-runtime 0.1.1) attached; website 0.20.1
  with the changelog entries live.

## 2026-12-13 — Online Versus two-client stall: runtime side

- Investigation of two local clients stuck on FINDING OPPONENT (server20 devlog, same day). Not
  reproduced in 9 of 10 runs with main 0.1.1, 3ce70056 and `build/shadps4.exe` (main + panel 783ddf5).
- Tool that settled where the delay sits: `NHL20_NET_CAPTURE=1` with `tools/online_test.ps1`
  writes `data-p<N>/logs/online-*/net/events.tsv` (every bind/send/recv with UTC µs). Only
  successful receives are logged. In a 7.4 s slow run both clients' Blaze receives stopped and
  resumed in the same millisecond, so the hold-up was outside the game.
- NHL 20 peer traffic is plain UDP on game port 3659 (socket bound to `SHADPS4_LOCAL_IP`), not the
  runtime's NP P2P layer; telemetry POSTs to https://<server>:443 fail at once when nothing listens.
## 2026-12-13 — crash report #42: game memory overwritten by a readback snapshot

- **Report:** first NHL 20 crash from the launcher (runtime 0.1.1, offline Play Now, RTX 3060 Ti):
  the game closed when resuming from the pause menu after the 1st period. `kind=exception
  code=0xc0000005 address=0x80c4002`. No NHL 20 online game existed on the server, so offline.
- **Where:** eboot base 0x5800000 (stack-return matching as in server20
  `Research/NHL20-CRASHES.md`), fault **vaddr 0x28c4002**, `mov (%rdi),%rcx` with rdi = -1. The function
  at 0x28c3fd0 is a wrapper allocator's free: it reads an 8-byte tag stored right after the block
  (`ptr + size`, aligned to 8) that names the inner allocator, then calls its vtable +0x20. Caller
  0x488c650 (from 0x488b800) walks a list of per-frame GPU resources (0x58-byte entries, fence check
  through vtable +0x38) and frees up to four buffers each; here a 1 MiB block whose tag read
  0xffffffffffffffff. So something wrote over the tag after the block.
- **Not reproduced on this PC directly:** released 0.1.1 with the launcher's settings (readbacks
  Relaxed, linear image readback on, `SHADPS4_BUFFER_READBACK_KIB=128`), CPU-vs-CPU Play Now,
  1st intermission pause menu → Resume, and about 50 more pause/resume cycles: no crash (RTX 5090).
- **Found with a detector** (diagnostic build, local branch `crash42-diagnostic`, not pushed):
  `SHADPS4_DEBUG_WRITEBACK_RACE=1` copied the guest bytes when a readback was scheduled and compared
  them before the GPU data was written. Only the readback-snapshot path fired, hundreds of times in
  the menus alone: the CPU had changed a value after the snapshot was picked (for example
  0x4501 → 0), and the snapshot then wrote the old GPU value back. Cause: `PrepareSnapshotRead` picks
  the pages on the GPU thread, but `WriteSnapshotRead` wrote them on the faulting guest thread outside
  any lock. Meanwhile another fault on the same page (or another page of the 128 KiB window) was
  served and committed, the page became writable, the guest wrote it, and then the late write put old
  GPU bytes over it. A per-frame allocator tag is exactly such a write; all ones is typical old GPU data.
- **Also ruled out:** texture-cache GC writebacks (`SHADPS4_DEBUG_VRAM_BUDGET_MB=8192` to act like an
  8 GB card: no GC download at all in a match); the exact (non-snapshot) readback path and image
  downloads never fired the detector.
- **Fix (main):** `WriteSnapshotRead` became `WaitSnapshotRead` (wait only); `CommitSnapshotRead` on the
  GPU thread, where faults are served one at a time, writes each page's snapshot only if the page is
  still GPU modified with the same snapshot tick, taking the current GPU-modified ranges. A page
  another fault already served is skipped.
- **Verified on 1.00:** with the fix and the detector, 0 hits through the menus, a Play Now 1st period,
  the intermission and into the 2nd with pause/resume every 30 s (unfixed: hundreds before the match).
  The clean fix build played a match with pause/resume. The crash itself was never seen here, so the
  link to report #42 rests on the fault (a tag overwritten after its block) matching the race the
  detector shows. NHL 17 has the same snapshot code (inherited); not changed here.

## 2026-12-13 — hair and beard wedges in replays and cutscenes

- **Seen:** the owner showed long dark brown/black wedges and fans of strands coming out of players'
  heads in replays, goal celebrations and bench cutscenes (easy with Pittsburgh: dark hair, close
  cameras). Not seen in normal gameplay cameras. (The large black triangles on the boards in the same
  shots are the adidas logo, not a fault.)
- **Captured:** game started with the RenderDoc layer (`VK_LAYER_PATH` to a layer JSON,
  `VK_INSTANCE_LAYERS`), a bench close-up captured in an Instant Replay. The wedge is already in the main
  1600x900 colour target, so it is scene geometry, not post-processing. Pixel history on wedge pixels:
  one indexed draw (11664 indices, 3382 vertices, position R32G32B32_FLOAT, stride 36) writes them.
- **Cause:** 264 of that draw's vertices come out of the vertex shader as NaN, and each of them is NaN in
  the vertex buffer itself (all three floats 0xFFFFFFFF): the game hides single hair strands that way.
  GCN drops every primitive that has a NaN vertex position; NVIDIA rasterizes it, so the strand's other
  vertices span a triangle towards an undefined point across the screen.
- **Fix, three tries:**
  1. Position (0, 0, 0, 0): black polygons everywhere, also in gameplay. That point is inside every clip
     plane, so the GPU divided 0/0.
  2. Position (0, 0, -1, 0), then (0, 0, -1, 1e-6), meant to sit in front of the near plane so the
     clipper cuts it off: hair was clean, but black blocks in the stands and large black wedges stayed
     in free-roam replays, and black columns rose from the players' heads at team select. The wedges
     pointed exactly at the screen centre: those draws turn depth clipping off (`ZclipEnable` 0 →
     `depthClipEnable` false), so there is no near plane and the point projects to the centre. No
     single finite point can empty a triangle when only the screen sides clip.
  3. Final: a clip distance. The vertex shader epilogue (`CullNanPosition` in
     `emit_spirv_special.cpp`) sets a NaN position to (0, 0, 0, 1) and writes clip distance -1e20 for
     it, +1 for every other vertex. Clip distances apply whatever the depth-clip state, so the clipper
     keeps only a sliver within 1e-20 of the good edge (no pixels) and drops all-NaN primitives.
     Shaders without guest clip distances get a one-element `gl_ClipDistance`
     (`spirv_emit_context.cpp`, left out next to guest cull distances); shaders with guest clip
     distances get all of them set to -1e20, also the varyings that emulate them on NVIDIA. Shader
     binary cache version 11 -> 14 (12 and 13 were test builds only).
- **Verified (1.00, LA at Pittsburgh, RTX 5090):** team select without the black columns, a period
  of gameplay, three Instant Replay play/rewind cycles in free-roam: no black blocks, wedges or hair
  fans. Still seen: faint grey translucent wedges on the ice from the boards in one replay frame. A
  capture earlier today showed the ice draw itself writing such a wedge (its half-resolution shadow
  mask had none); not explained yet, probably not a NaN vertex.
- NHL 17's open head-streak bug (2026-11-20) also had NaN vertices; there whole draws were skipped as a
  test, which is not the same as dropping only the affected triangles. Worth retesting with this fix.

## 2026-12-13 — NHL 17 reference files moved apart

- The owner kept the NHL 17 notes and scripts that came with the runtime copy as reference, but they
  sat next to NHL 20's own files and were read as NHL 20 facts. Moved, unchanged, to
  `reference/nhl17/` with a README that says what each one is: `ONLINE-MODES.md`,
  `ONLINE-RESEARCH.md`, `SERVER-CONNECTION.md` + `.example.json`, `documents/live-rink.md`, the twelve
  `tools/*nhl17*` scripts, the two-player launchers (`player-launchers/`, `build_player_launchers.ps1`,
  `launch_multiplayer_player.ps1`, `MultiplayerLauncher.cs`) and `nvidia_power_profile.py`.
- Checked first that no NHL 20 script, packaging step or build file uses them (only NHL 17 scripts
  called each other; `run_nhl20_online.ps1` only named one in a comment). `tools/start/`,
  `package_release.ps1`, `tools/release/` and `RELEASING.md` stay: they were rewritten for NHL 20 and
  built its releases. README section "NHL 17 reference files" replaces the old "Inherited" list.

## 2026-12-13 (evening) — grey ice wedges and long black hair strands: two more causes

Found with the owner's RenderDoc captures of free-roam replays (team Pittsburgh, 1.00), replayed and
inspected with qrenderdoc Python scripts (pixel history, post-VS data, vertex-shader stepping).

- **Grey wedges on the ice are hair too.** Pixel history on a grey wedge led to a player-mesh draw
  (skinned in the shader: 16-byte skin records, 3x4 bone matrices). Its position stream, copied from
  guest memory at draw time, held 246 hidden vertices out of 525. Most were NaN, but a few were huge
  finite numbers instead (for example `0xfd102601 0xfd175201 0xfd102d2d`, -1.2e37, and
  `0x6ab56ad7`, 1.1e26). Those passed the NaN cull and stretched over the ice. Skin records and
  bone matrices were valid. Fix: the epilogue cull (`CullJunkPosition`, was `CullNanPosition`)
  now also drops a vertex whose clip-space position has a component above 1e18 in magnitude
  (infinity included). Shader binary cache version 14 -> 15.
- **Long black strands in replay close-ups: the hot-page check.** With the cull above, a close-up of
  a Pittsburgh player still showed long black hair strands to the screen edge. In that hair draw
  (2809 vertices) 2141 were NaN (culled) and 668 finite, but 319 of the finite ones were at skate
  height or about 1 m above the head, mixed vertex by vertex with correct ones; all bones agreed
  on one head position. No copy wrote that data during the captured frame, so the GPU copy was
  older than the frame. Turning hot pages off (temporary test switch) removed the strands.
  Cause: `cff54c7d` (NHL 17 performance, 2026-11-21) checks a hot page (rewritten every frame,
  left unprotected) only once per guest submission. Nothing tracks writes to an unprotected page,
  so when the game rewrites one between two draws of the same submission, the later draws read
  the stale copy. NHL 20 refills hair vertex data per player, so the next player drew with the
  previous player's hair positions. Fix: every upload checks the hot pages again (in place
  compare, copy only when changed); the per-submission skip (`hot_checked`, `last_check_frame`)
  is removed. The same skip is in NHL 17's runtime and may be behind its open head streaks.

## 2026-12-13 (night) — the real cause of the hair defects: Relaxed readbacks

Correction to the evening section: the hot-page change is not proven. Bench strands still showed
in gameplay captures taken with it in place, and the clean results with hot pages off were single
runs of a defect that changes on every model load.

How it was found (team select, LA vs Pittsburgh, 1.00, candidate build with the cull and hot-page
change, game memory read with ReadProcessMemory, jerseys switched through the pad pipe):

- **Hair positions are written once per model load, by the game's CPU code.** The drawn hair copies
  (Pittsburgh #87: 526 points, stride 16, read from guest memory at draw time; LA: 525 points and
  7017 points, stride 36) do not change between frames. A runtime log of every GPU buffer write and
  readback (`SHADPS4_DEBUG_LOG_GPU_WRITES`, temporary) showed no GPU write on the bad copies.
- **The bad copies are the right hair with the wrong head offset.** Shown points were at skate
  height (head height subtracted), at twice the head height (added twice) or junk (about 1e38),
  mixed point by point; points hidden as NaN varied from load to load (LA 7017 mesh: 7017, 6943,
  5559, 5608 or 2 NaN). Defects appeared mostly on the first load of a player model after boot;
  switching jerseys on the same player reused the result.
- **Readback mode decides it.** NHL 20's config uses `readbacks_mode: 1` (Relaxed). In Relaxed,
  pages the GPU wrote are not read-protected (`RegionManager::GetPageOp` tracks GPU pages only in
  Precise), so the game's CPU reads stale memory when it reads GPU results; only a CPU write to such
  a page brings the GPU data back. The hair setup evidently reads GPU results (likely the posed head
  or helmet).
  - Relaxed, fresh boot: 37 Pittsburgh hair copies in memory, many broken (y up to 3.7, down to
    -1.8, junk 1.8e38); the owner saw strands, face streaks and a hair blob under a skate.
  - Precise (`readbacks_mode: 2`), two fresh boots: every hair copy correct at head height
    (1.67-1.85), no NaN points at all, also after six jersey changes; the owner checked a replay
    and saw no defect.
  So the NaN "hidden points" were never the game hiding hair: they were stale data too.
- **Frame rate (RTX 5090, nothing else running, CPU vs CPU match, `SHADPS4_LOG_FRAME_STATS`):**
  Relaxed 59.8 fps average over 85 gameplay seconds, Precise 58.7; the difference is in the
  30 fps cutscene seconds (whistles, faceoffs), which land differently per match. One hitch at the
  same point early in the match: 483 ms in Precise, 134 ms in Relaxed. Slower machines not measured.
- **Fix:** NHL 20 runs with Precise readbacks. The start program sets `readbacks_mode` 2 on every
  launch (existing players switch too), as do `tools/run_nhl20_game.ps1` and the release default
  config. The 1e18 cull and the hot-page change from the evening are dropped: both treated
  symptoms of these stale reads (patch kept outside the repository); the NaN cull from `a48fdcda`
  stays, because GCN culls NaN positions.
- NHL 17 also runs Relaxed (nhl17 `tools/release/defaults/user/config.json`); its open head streaks
  may have the same cause. Not checked on NHL 17 yet (cross-project rule).

## 2026-12-14 — Online Versus stuck before matchmaking: the microphone read held the voice lock

**Symptom.** Two local clients (and sometimes one alone) stuck after "Play Online Versus": 45–70 s
on a dark screen before Game Setup, then FINDING OPPONENT forever. It worked earlier the same
evening and in 9 of 10 runs on 2026-12-13, then failed every time for hours. The same happened
with the runtime that passed on 2026-12-13 and with older and newer server builds, so neither the
server nor the live-rink code was the cause.

**How it was found.**
- Server Blaze captures (`components/Blaze/.runtime/captures`): good run = 4/45 reply + 4/20, then
  4/65, 4/15, 4/177 … within 5 s. Stuck run: the same 4/20 (byte-identical apart from ids), then the
  client sends nothing. The runtime's net capture (`NHL20_NET_CAPTURE=1`, events.tsv) confirmed the
  client really sent nothing (not a relay delay).
- `online.stdout.log`: SimThread's last line is `sceNpPollAsync req 0x20000001`; in good runs the
  next lines are the `DS socket` creation and bind on 3659. So SimThread blocked in between.
- Thread stacks without a debugger (lldb attach killed the client): a PowerShell helper suspends one
  thread for a moment, reads RIP/RSP and the stack, and marks values inside shadPS4.exe and the
  eboot (eboot base = the address where `Game_Clock` sits minus 0x4e23e26; this ELF's vaddr starts
  at 0, `artifacts/eboot.elf`). Return addresses checked against the call before them (capstone).
- SimThread: 0x34d1600 area (`"voipgroup manager crit"`) → 0xda5a0 → lock wrapper 0x29285b0 →
  import → host wait. It waits for the VoIP critical section at `[0x63a40f8]+0x180`.
- VoIP thread: holds that section and calls an AudioIn import (0x38accae, `sceAudioInGetSilentState`)
  → host waits on a mutex.
- VoIPAudioIn thread: in `sceAudioInInput` → `SDLInPortBackend::Read`, which waited up to 1000 ×
  `SDL_Delay(1)` (about 1–15 s) for microphone data **while holding `port->mutex`**, returned 0, and
  was called again at once. `sceAudioInGetSilentState` takes the same mutex, so it practically never
  got it while the microphone delivered nothing.
- The owner's default microphone is a wireless headset (Astro A50); asleep or off it delivers no
  data. That explains "works sometimes": the stall depended on the headset, not on the code.

**Fix (`src/core/libraries/audio/`).**
- `sceAudioInGetSilentState` no longer locks the port: `IsAvailable()` only reads what was fixed
  when the port opened.
- `Read` waits at most about one grain (samples/freq, +50 %), then returns a full grain with silence
  for whatever the device has not delivered, like a PS4 input port.

**Checked (two NHL 20 1.00 clients on one PC, headset still silent, runtime live-rink 5fd3537d):**
both reached Game Setup about 10 s after Play Online Versus; paired; puck drop 45 s after Start
Game; full match at 60 FPS in play (34–42 FPS in close-up cutscenes, two clients on one GPU),
intermissions resumed by themselves, the same 0–1 end screen on both, no lost connection; the
server stored the result (match 2, type 22) and ratings 1000→1016 / 984; both hubs showed the new
record. A second match on the next build started the same way.

**Live rink goals.** In that match the game's score went 0–0 → 1–0, but the puck-inside-the-net
check never fired, so the live file had no goals. Goals now come from the score the runtime already
reads (`Team_Score` [home, away]): when a side's score rises, the goal is in the net the other team
defends (`homeDefends`).


## 2026-12-14: Online Versus "faceoff loop" between different CPUs: approximate reciprocals

Report: two players, Online Versus reaches the faceoff, the puck drops, and the match goes back to the faceoff again and again until it ends. Watched live on nhl20.crosscrease.com (server20 devlog has the server side): link fine (LATC 9-50 ms, no loss), then a leave with REAS 8 a few seconds to minutes after GSTA 4, no game report.

Cause: NHL 20 Online Versus is peer-to-peer lockstep. eboot.bin has 2528 RCPPS/RSQRTPS/VRCPPS/VRSQRTPS (capstone over the code segment, file 0x4000 size 0x5572dd0). These approximate instructions differ between CPU designs; on PS4 every console has the same CPU. Local matches on one PC never show it.
- CPUs in the failing matches: Zen 3 (Ryzen 5 5600X) against Zen 5 (Ryzen 7 9800X3D, and Ryzen 7 9700X). Every failing pair was mixed.
- Proof (local, two clients on one PC): player 2 with CROSSCREASE_RCP_PERTURB=1 (lowest result bit flipped) -> "Lost Connection" at the first faceoff; both normal -> the match plays.
- The upstream Intel-only correction never ran on Windows: CPU patches there are applied on a fault or in the static pass, and the static pass only runs with red-zone protection on (off for players). Reciprocals never fault.

Fix (branch deterministic-rcp, 630b5c77 + c4036c59):
- tools/rcp_tables records the 9800X3D results (rcp 4096, rsqrt 2x4096 mantissa entries); src/core/rcp_model.h rebuilds every result from them, checked bit-exact for all 2^32 inputs. The runtime looks results up in a 2^21 table (results depend only on the top 21 bits).
- Windows: a reciprocal-only static pass. 2423 sites in listed functions: 2257 relocated to the table, 166 (short, in functions with jump tables) through UD2 + illegal-instruction handler. Gaps: a linear sweep found 105 more but they are data (writing UD2 there crashed the game: wild jump through a broken jump table); recursive descent from branch targets finds none.
- Cost: about 30k fallbacks per second during play, almost all four vrsqrtps sites in one vector-length routine (eboot offsets af80a9, af2710, af56a1, af2f5f in the code segment). 60 fps on the 9800X3D. Faster handling of those four is open.
- tools/cpu_fingerprint prints a CPU's fingerprint of all four instructions (9800X3D: rcp e22a327615ad6a25, rsqrt b2e30c2f802e0218).

Open: two-PC test with the test build (Zen 3 + Zen 5 players); fingerprint from a Zen 3; NHL 17 P2P modes may have the same problem.

### 2026-12-14 evening: Zen 5 vs Zen 5 on the released 0.2.0 plays through

Owner (Ryzen 7 9800X3D) against the 9700X player, both on runtime 0.2.0 without the fix, Online Versus on nhl20.crosscrease.com, 18:01:41-18:35:45 UTC: full match, three periods, final 8:5, result report (28/1) from both PCs, normal leave afterwards. Same pair of players who looped with the Zen 3 player before. Matches the reciprocal cause: same CPU generation, same results. The players thought the 2nd period might have started twice; the server has no clock history from before 18:19, so this is not confirmed (goal times: 1st-period goal 18:03:36, next goal 18:16:37 at 4:29 of the 2nd).

Side finding: the live rink put the names on the wrong teams. server20 public_stats orders sides host first and treats the host as home; here the host played away. Fix idea: the runtime sends which team the local player controls.

### 2026-12-14 evening: deterministic reciprocals released as 0.2.1

- Pre-release `v0.2.1-rc.1` (lightweight tag on `deterministic-rcp`, not "latest") first, for testers through
  `%LOCALAPPDATA%\CrossCrease\feeds.json` (`{"nhl20": "<rc feed url>"}`); the owner then chose a normal release.
- `deterministic-rcp` merged into `main` (`--no-ff`), `Release 0.2.1`, annotated tag `v0.2.1`, published as latest
  with launcher 0.18.3 attached. Boot check of the release exe: window title `v.0.2.1`, reciprocals in eboot.bin
  2423 found, 2257 table, 166 fault fallback, 0 not replaced.
- Lesson: the window title comes from `git describe` at CMake configure time, and `git describe` ignores
  lightweight tags. Tag releases with `git tag -a`, then touch `CMakeLists.txt` (or reconfigure) before building,
  and check `build/src/common/scm_rev.cpp` says `v<version>-0-g…`.
- Not yet seen: a full Online Versus match between two different CPU generations on 0.2.1, and the cost of the
  166 fallback sites on a Zen 3.

## 2026-12-14: CrossCreaseNet panel 0.2.0 in NHL 20

- Submodule `externals/friends-panel` moved from `ef75b29` to `f758d34` (0.2.0: looking for a match, chat with
  players who are not friends, plus the fix below). Tested on 1.00 with two local clients (`tools/online_test.ps1`),
  the running local server20 and a local test ID service on 127.0.0.1:8718 holding that server's key
  (`CROSSCREASE_ID_URL` for the clients), so nothing reached the live ID service.
- Works: a chat opened from "NHL 20 players" with a non-friend, the message under Messages with an unread badge on
  the other side, the reply; "Players who are not my friends can message me" on by default; unticked, the other
  player's chat shows "only takes messages from friends" and no message box; Look for a match (Competitive only)
  shows as the own post, appears in the public list and on the other client with Play; Play arrives as
  "wants to play · Answered your post" with Accept/Decline.
- Found and fixed (panel `f758d34`): ticking that box closed the game (assert, `crash.txt` kind=assert). The click
  set `chat_setting_busy` between `BeginDisabled` (skipped, not busy) and `EndDisabled` (called, busy), an ImGui
  begin/end mismatch. "Make a sign-in code" and "Disconnect Discord" had the same pattern since earlier panel
  versions, so released games with the panel can close when those are pressed.
- Small: a chat opened with a non-friend shows "Offline" under the name until the first refresh (about 2 s).
- Second client once failed at start with the `address_space.cpp:225` assert while the first was loading; it
  started on the second try.

## 2026-12-14 night: 0.2.2 prepared

- `Release 0.2.2` on `main`, annotated tag `v0.2.2` (local, not pushed yet), built after touching `CMakeLists.txt`:
  `scm_rev.cpp` says `v0.2.2-0-g49e71abc`. Package `artifacts\release\0.2.2` (zip 32142131 bytes, feed, sums); the
  zip's `shadPS4.exe` equals the build. Boot check offline (`tools\run_nhl20.ps1 -Runtime <exe>`; `-Runtime` takes
  the exe, not the folder): title `CrossCrease/nhl20 v.0.2.2 | CUSA15447 - NHL™ 20 <01.00>`, language screen.
- server20 `live` 081af5c (accepts `shGoals` and `delayed`) deployed 2026-12-14 22:24 UTC with nobody online:
  `components/Identity/live_rink.py` + test + CHANGELOG copied, unit test OK on the server, both services active.
  Backup `/opt/crosscrease/backups/nhl20-before-live-rink-stats-20261214-222441`.
- Not published yet: GitHub release, launcher attach, website changelog entry (built locally).
- Published 2026-12-14 ~22:35 UTC (owner: "Yes, publish"): tag `v0.2.2` pushed, GitHub release `v0.2.2` (latest,
  not prerelease) with the three files, launcher 0.19.0 attached. `releases/latest` feed says 0.2.2 with the
  package's SHA-256. Website changelog entry `2026-12-14-nhl20-runtime-look-chat-rink-stats` live.

## 2026-12-15: live rink standard (penalties, penalty box, offside)

- The live rink now follows the shared CrossCrease standard version 2. The reader sends `goalieFirst`, `penalties`
  and `box`, and the stats `offside`, `offsides`, `icings`, `powerPlay`, `ppMin` and `goaliePulled`. Addresses,
  event layout and how they were found: `documents/live-rink.md`, "Penalties, the penalty box, offside".
- Seen on 1.00 in CPU vs CPU games (penalty sliders at 100): first-intermission screen equal in every stats row;
  Dumoulin #8 and Galchenyuk #18 "Hooking (Minor)" 13:30 equal to the game's own event list; delayed penalty with
  the goalie pulled, then the power play and the box timer 119 s down to 0; the penalised player has no dot until
  he is back.
- Mistakes on the way: the infraction was first read from the whistle event (next byte is another field, so
  "Tripping" was unknown); log entries move in memory, so a penalty is recognised by period, clock, player and
  reason, not by its address; the upper half of a name-table hash word is not always 0, so only 32 bits compare.
- A second match starts with an empty penalty list. `offsides` went up at an offside whistle. One player can get two
  penalties at once ("Obstruction - Tripping" and "Tripping", seen in NHL 17), so the obstruction kinds keep their own name.
- A power-play goal lets the player out, but `Player_PenaltySecondsRemaining` keeps running (seen in NHL 17). The
  reader (`Freed`) drops the other team's minor with the least time left when `Team_PPGoals` goes up. Tested with
  made-up values; in a running game so far only in NHL 17.
- Not seen yet: `icings` going up, a major or misconduct, an online match with the new reader.

## 2026-12-15 - Online Versus, reciprocal instructions behind switch jumps

The owner reports that Zen 3 versus Zen 5 still loops after the 0.2.1 change. The earlier conclusion that
all 105 extra matches were data was wrong. Overwriting *all* gaps was unsafe and proved nothing about
each individual site. AMD's [architecture manual, volume 1](https://docs.amd.com/api/khub/documents/sfvvekC9mDflu6vd3R0NXA/content)
bounds the approximation error. It does not guarantee identical bits across CPUs.

- Re-unpacked the local CUSA15447 01.00 eboot with tools/self2elf.py and compared its SHA-256 with the
  research ELF. Used iced-x86 to count VRCPPS (753) and VRSQRTPS (1,769) before the constants, then
  followed branches from the unwind header (0x54c4544) and independently decoded the signed relative
  switch tables. The seven functions with missing paths have dispatch offsets 0x296c7a6 (5 sites),
  0x32b81b3 (1), 0x331655f (30), 0x3322a8f (22 through three nested switches), 0x33241f2 (38),
  0x33588e0 (1) and 0x3d7c169 (2). The offsets are evidence for this build only.
- The old resolver required adjacent CMP and branch, an unchanged index and adjacent load/add.
  The Windows reciprocal pass now also traces scheduled instructions, copies and a guarded frame
  reload. It checks the guard flags and targets and keeps indirect branches conservative for relocation.
  No raw gap writes. Both clients on Windows x64, Ryzen 7 9800X3D, logged 2,522 sites vs 2,423 before,
  2,260 table rewrites and 262 traps, zero unsupported. The gain matches 96 four-byte and three
  five-byte instructions. Build via tools/build_windows.ps1 -NoLto, with ALSOFT_UPDATE_BUILD_VERSION
  off in the local CMake cache because OpenAL combined two drive letters in a Git dependency.
- Two isolated test clients against the local development server reached Online Versus gameplay,
  16:53 of the first period at 60 FPS and a goal celebration at 12:08 before closing the test.
- Negative control on the same machine and local server, same matchup. A separate disposable build
  XORed the low bit of each result lane only on the newly identified fallback paths on player 2.
  Twelve distinct sites ran (including 0x3323b17, 0x3323b40, 0x3326914 and 0x332693c). The clients
  returned to the opening faceoff at 19:58 and showed Lost Connection. The diagnostic change is
  absent from source and the tester executable. This shows that these paths can split the match.
  A Zen 3 fingerprint, real Zen 3 versus Zen 5 full match, and CUSA15439 coverage remain unverified.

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

## 2026-12-14 — Input lag: measured and reduced (branch `input-latency`)

Ported from NHL 17 (CrossCrease/nhl17 branch `input-latency`): input latency probe
(`SHADPS4_LOG_INPUT_LATENCY=1`) and present timings (`SHADPS4_PRESENT_TIMING=vblank|ready|paced`, pad pipe
`present <mode>`). Measured on 1.00, RTX 5090, 240 Hz, windowed 1280x720, pad pipe presses, one boot per test
with live switching (24 presses per timing).

- **How NHL 20 reads the pad:** like NHL 17, `scePadRead(num=16)` at 30 Hz from its input thread; that part
  of the lag is the game's own.
- **Old timing (vblank):** a finished frame waited for the next emulated vblank: ~33 ms on the 30 fps language
  screen (pad->screen 73 ms), ~10–14 ms in a match.
- **Language screen (30 fps):** pad->screen vblank 73.2 ms, ready 38.5, paced 41.9.
- **First `paced` (EOP-based) in a Play Now match:** presents were even (stddev 0.6 ms) but frames reached the
  screen unevenly (on-screen stddev 7.4 ms, min 6.6 / max 27 ms) with shown->screen 5 ms: the EOP arrives when
  the frame is recorded, and NHL 20's GPU often finished drawing it later, alternating frame to frame.
- **Fix:** `paced` waits for the frame's ready timeline semaphore and paces on p95 of GPU-done offsets (7c89c47d).
  Same match setup, new boot: on-screen stddev 2.5–3.6 ms (vblank 0.8–2.7 in the same boot), shown->screen
  0.8 ms; pad->screen vblank 62/67 ms, ready 40/41, paced 43/47 (two rounds).
- **Not covered:** real controllers, 60 Hz monitors, AMD/Proton, online matches. Branch pushed, not merged.

### 2026-12-16 — nhl20 runtime logging

Traced main.cpp startup and Emulator::Run through Common::Log::Switch. The old title override could bypass the crash report filename, and info filters could hide hardware. Use nhl20_log.txt in both paths and flush the hwinfo inventory directly when the sink opens or truncates. The GPU list describes installed adapters, not Vulkan device selection.
Windows Release build and isolated --add-game-folder startup passed with default users. Verified the expected filename, Ryzen 7 9800X3D, Radeon Graphics and RTX 5090. Checked immediate header flush on append and truncate with the native sink. No gameplay test.

### 2026-12-16 - Personal paths in diagnostics

Traced the raw command in main.cpp, VLog in common/logging/log.cpp, and launch messages, console copies and run JSON in tools/start. Removed path-bearing arguments and run metadata. Redact host paths before console/file dispatch and filter each captured line, including third-party errors. Verified the native helper and start program with synthetic Windows, escaped, UNC, Wine and Unix paths. Checked an input split across 16 KiB and preserved hardware, guest paths and FPS. PowerShell run summaries now omit paths too.
Windows builds passed. With isolated default users, verified normal utility startup and missing Windows and Linux paths in both file and console output. Hardware remained visible. No gameplay run.

## 2026-12-17 — Local Discord activity experiment for NHL 20

Built the Windows runtime and started the base game 01.00 in a fresh profile. CurrentScore reads the existing live rink under its mutex. A local harness fed this title's simulated server output into the Discord worker and RPC serializer. It emitted the home score first, 4–3 in period index 2 (3rd), then cleared the state without changing the timestamp or images. Checked overtime, opt-out and unknown screen fallback separately. The platform Web API gameStatus observer accepts only exact known labels. Imports and strings alone do not prove that the game sends those labels. Live menu transitions, score updates and online matches still need visual confirmation.

## 2026-12-17 — Discord team codes, NHL 20 01.00

Read the named Team_AbbrName value alongside Team_Score in the isolated Windows test. Its two FNV-1 values decode to STL and EDM (0x4520f39c and 0x49438c13). The tester confirmed STL at home and EDM away. Team_Score was 0-1. The formatter test used the captured hashes and checked the two-label fallback for missing data. All 18,252 uppercase two- and three-letter codes are distinct. No change to the live rink wire format.

## 2026-12-17 - Two-line Discord match display

The NHL 17 compact Discord view cut off the period in a single long status. NHL 20 now uses details for the mode and optional rival and state for the score and period. Both fields participate in change detection. No build or test requested for this revision.

## 2026-12-18 - Online Versus opening faceoff on mixed CPUs

- Compared the v0.2.4 tag to main. The scheduled switch resolver (a5c7347e) is on main
  but absent from v0.2.4. The archived Windows package boot log records 2,423 sites,
  2,257 rewrites and 166 traps. Zero unsupported only describes sites that were found.
- Rechecked the local CUSA15447 01.00 ELF with iced-x86 1.22, scanning the executable
  segment at file offset 0x4000. Counted 753 VRCPPS and 1,769 VRSQRTPS. The apparent
  VRSQRTSS at 0x4e5249a is surrounded by descending byte values in data. No blind patch.
  See the December 15 negative control for the effect of changing one bit on the new paths.
- Removed the development environment override. Compare native packed operations with
  the actual reference tables once at startup, at both ends of all 8,192 bins in [1,4).
  A nonzero difference identifies native variation, not a patch failure. A zero sample
  does not prove equivalence for all inputs. Neither count changes guest execution.
  Collect both native counts and the eboot replacement line from each nhl20_log.txt.
  A failure before puck drop needs separate connection evidence. No attribution of the
  earlier failed pairing report to a CPU, build or network type.
- Verification on Windows x64, Ryzen 7 9800X3D, CUSA15447 01.00, a81dfd97.
  Built with tools/build_windows.ps1 -NoLto. Two isolated local clients signed in,
  paired and finished period one at 0-0 without a reset. Player two inherited the
  retired perturbation flag. Both logged 2,522 sites (2,260 table, 262 traps, zero
  unsupported), and 0/16,384 native differences for each operation. In a separate
  scratch check, changing one RCP bin and two RSQRT bins yielded 2 and 4 differences.
- The first build embedded compiler source paths. Rebuilt with clang-cl
  /clang:-ffile-prefix-map=<source-root>=. in both Release C and C++ flags.
  Checked the private test ZIP contents, CRC, path markers and executable hash.
  The extracted pair signed in, matched and reached 19:47 in the first at 60 fps.
  No public release. A three-period match on real Zen 3 and Zen 5 hosts, Internet
  connectivity, CUSA15439 and Intel remain unverified.

## 2026-12-18 - CrossCrease NHL 20 0.2.5 released

- Tagged 2b093fa5 as v0.2.5. Windows x64, tools/build_windows.ps1 -NoLto with the
  source prefix map above, then tools/package_release.ps1. The feed reads the ASCII
  dash in the release heading. Checked the UTF-8 changelog, version and package hashes.
- Used launcher 0.20.2 PackageStore in isolated folders for a fresh install and an
  upgrade from 0.2.4. The previous version remained available and the configuration
  hash did not change. Both packaged start programs launched CUSA15447 01.00 as
  v.0.2.5 against loopback. Both logged 2,522 covered sites and matched at 60 fps
  through 14:16 of period one on the 9800X3D. No claim about a mixed-CPU game.
- Published as latest with launcher 0.20.2. All five GitHub asset hashes matched.
  A separate install from the public latest feed produced the tested executable.
  Runtime ZIP SHA-256 1b28938fa2cdb34c3a7bcbc86f26aca3af1a685c461ea2eb4e27d73db6e426e2.

## 2026-12-18 - Opt-in NHL 20 reciprocal measurements

- Followed the launcher Play path through tools/start/CrossCreaseNhl20.cs. The
  Windows starter waits for a successful exit and restored settings before checking.
  The old tools/cpu_fingerprint program returns hashes. To let us replay actual
  results, the new helper measures 128-bit AVX instructions, saves the response for
  each of 4,096 RCP and 8,192 RSQRT normalized bins, and checks every 32-bit input
  against rcp_model.h, including quieting NaNs separately. One mismatch makes the
  compact profile incomplete. The probe uses AMD CPUID family 19h model 21h and a
  desktop SKU allowlist. Real 5600X detection still needs a hardware check.
- On the 9800X3D a native sweep took about two seconds with zero mismatches. The
  49,152-byte little-endian table SHA-256 matched the v0.2.5 reference
  (8c2e10204764ffab936af9e00069cde6d864b451435677f9a53491d045280e3c). Offline
  replay matched all 1,769,344 run starts in an independent local AVX capture.
  A one-bit change was located at the first RCP bin. Corrupt and incomplete profiles
  were rejected. These are control measurements on Zen 5 only.
- Installed a local package using the unchanged v0.2.5 emulator with the development
  starter through launcher 0.20.2. CUSA15447 01.00 reached local sign-in and closed
  with code zero, restored configuration and no prompt on the ineligible CPU.
  Checked the native settings screenshot at 2x. In a separate loopback fixture
  substituted a 5600X identity and the local endpoint with real Zen 5 math.
  Declining left no record. Automatic opt-in uploaded once. Verified the owner
  download and comparison. No player capture, production request or deployment.
  An actual mixed match and full in-game replay remain unverified.

## 2026-12-18 - Standing CPU requests

The board now defaults to Until stopped. Verified on loopback that the client
accepts a null expiry, respects declines and skips answered request IDs.
The API test retained the same ID through 31 days of simulated profile cleanup.
No client protocol change or production request was needed.

## 2026-12-18 - Paired Online Versus faceoff captures

Mixed-CPU testers reported the loop again on 0.2.5. That tag had the expanded
reciprocal coverage but no CPU study client. Added an independent, opt-in Windows
F8 trace for launcher sessions. The starter signals capture with a per-session event
and extracts only known numeric records. The CPU test covers seven MXCSR settings,
including 0x9fc0 from the game thread startup code, with 65,536 inputs per operation
and mode (half conversion requires F16C). Replay checks all 32-bit input patterns.

Two isolated launcher package installs played CUSA15447 01.00 on one 9800X3D
through a local server. Pressed F8, closed each game, accepted and saved the two
JSON files through the real dialogs. The initial 32-call shifting hash lost most
bits of the oldest calls and flagged one apparent mismatch among 2,228 shared
windows. Replaced it with a polynomial rolling hash retaining all 32 terms.
A second packaged match yielded 73 clock samples per client, 1,006 common
site/input windows with no differing results, 0x9fc0/0x037f controls, 2,260 inline
and 262 fallback sites with none missed. Both native tables validated. The
comparison uses only fallback calls on SimThread. Rink data depends on a supported
layout. No mixed hardware or second title ID was tested here. A paired failing
capture is still needed. The separate dashboard service requires deployment.

## 2026-12-18 - Mixed frame rate control for the opening faceoff

Compared paired F8 captures with compare_faceoff.py and replay_cpu.py against the
compiled reference. A repeated opening faceoff can occur even when the two native
reciprocal models match the reference and the measured operation hashes agree.
Matching fallback windows do not cover the whole simulation. Clock samples are
asynchronous and cannot locate the first divergent game update.

CrossCreaseNhl20.cs writes the requested frame rate to GPU.vblank_frequency and
exports it as VblankFrequency. VideoOutDriver::PresentThread uses different
pacing at 120 Hz. Tested packaged 0.2.6 on one Ryzen 7 9800X3D, local server,
CUSA15447 01.00, one starter at 60 and one at 120. Confirmed both launch settings,
armed F8, and observed open play. Both local clocks reached 18:21 (33030 ticks)
without increasing in 100 samples each. This did not reproduce the loop. It does
not exclude timing differences across machines. Retest the failing pair at 60/60
before changing the math patches or attributing the issue to a CPU feature.

## 2026-12-18 - Matched frame rate retest

Compared paired 0.2.6 F8 exports from CUSA15439 01.00 using compare_faceoff.py
and replay_cpu.py. Checked the session metadata inside each file, then aligned
clock rows by elapsed time from the first observed game clock. Repeated resets
persisted at 60/60 with matching sampled puck coordinates and matching native
math profiles. A mixed frame rate is not necessary for this failure. The trace
cannot distinguish unobserved simulation divergence from a synchronization
failure. Future instrumentation should align by game update and record when
the peers first disagree or a resynchronization is requested, if observable.

## 2026-12-18 - Display frame and UDP diagnostics

Used the NHL 20 1.00 live rink layout and checked Game_Clock marker in the
runtime. Sampled from VideoOutDriver::Flip during a detected match. Traced
successful guest UDP calls in guest_net.cpp. The paired test used isolated
launcher packages, two local 60 fps clients, CUSA15447 01.00, one 9800X3D.
F8 and the actual post-exit save dialogs produced 3,275 and 3,268 frames with
246 clock samples each. Saw 13 valid positions per frame in open play and
matched 1,769 and 1,813 datagrams by size and checksum across directions.
The random library counter remained zero. It gives no evidence about the
game's own generator. No validated game RNG address, internal sync packet
definition or simulation frame counter was available. No game memory writes.

The original comparison flagged a puck separation at a 133,777 microsecond
display gap in a successful match. Gap-aware bidirectional comparison removed
that false alarm. An in-memory test changing the puck track and resetting the
clock flagged both in either file order. Rechecked reading 0.2.6. No failing
mixed-hardware 0.2.7 capture was available before release.

## 2026-12-18 - Opening clock transition across Zen 3 and Zen 5

Compared paired 0.2.7 F8 reports for 1.00 CUSA15439 at 60/60. Split frames
at the clock increases, then compared the valid masks and all XYZ float32
bits immediately before and at the first countdown in each attempt. In all
three attempts the last 20:00 snapshots matched bit for bit. At 19:59 only
the X coordinate of the home goalie slot (documents/live-rink.md) differed.
The direction was consistent. The difference is far below the analyst
tool's 5 cm movement threshold. The successful same-host CUSA15447 control
matched at both samples, with a different starting formation.

This is the earliest visible rink difference around the transition, not proof
of the first divergent internal update or of the cause of the reset. Trace
the computation feeding the goalie slot at the first clock change and compare
its inputs before changing game math. Keep the two guest builds distinct.

## 2026-12-19 - What trips Online Versus recovery at the opening faceoff

Examined the local NHL 20 1.00 CUSA15447 executable. The selected eboot
SHA-256 matches the CUSA15439 paired reports. Live tests here only ran
CUSA15447. All code locations below are offsets from the loaded eboot base.
For this SELF the executable segment starts at file offset 0x2b490. The
embedded ELF's 0x4000 is not the container offset. Checked against Game_Clock
at RVA 0x4e23e26 and the live data.

### What gets compared

- Followed the game's DesyncHunter and OutOfSyncUser formatting references
  at 0x33c720 to the comparison at 0xcdf306. Each peer contributes a 12-byte
  record. The queue reader at 0x3c1020 handles start markers and skips stale
  timers. Comparison waits for pending records from the active participants.
  It compares packet number (byte 0), checksum (u32 at +4), then animation
  timer (u32 at +8), in that order. The first failed comparison wins.
  The saved reason codes are 2, 3 and 4 respectively. The callback receives
  1, 2 and 3 respectively. Do not mix the two numbering schemes.
- On failure the comparing peer saves both records at receiver offsets
  +0x2d0a0 and +0x2d0ac and the reason at +0x2d0b8. It clears comparison
  readiness and resets queue bookkeeping. The path at 0xcdf611 requests
  event 8, increments the match counter (+0x98) and requests event 16 at
  the configured limit. See gNumDesyncsBeforeDisconnect initialization at
  0x323ccf and the live limit read at 0xcdf647. Only one peer held the
  receiver in the local head-to-head test. A missing receiver on the other
  peer must not be interpreted as a clean comparison.
- In the active path in 0x33cd30 the byte counter is tested modulo 10.
  The sender uses a three-entry history and a 1,280-entry outgoing ring.
  At 0x33cfbb the checksum starts from the float32 sum (X + Y) + Z of
  the first vector (puck), reinterpreted as u32, plus the game countdown
  word at 0x6182040. For each of 40 further vectors, add the raw float32
  bit patterns of X and Z as integers. Addition wraps modulo 2^32.
  This is exact equality, with no spatial tolerance. The game has gated
  paths that skip this calculation, so use the actual queued value.
  The observed opening match used the calculated value.

### Verification with two local clients

Used a temporary build based on ce7596d6. Located the tracking interface
via its vtable (0x56177c8) in the existing game heap reader. Followed +0x18
to the manager, then +0x88 for the sender and +0x90 for the optional receiver.
Compared queued values with the stored inputs (sender +0x3c40, stride 0x2a0,
previous index relative to +0x4420). No change to the comparison, recovery
or packet contents. Isolated local server, 60 fps, one Ryzen 7 9800X3D.

- Control: independently reconstructed 219 of 219 checksums per client.
  All 219 pairs matched on packet, checksum, timer and the captured XYZ inputs.
  No reset. The first vector tracked the puck. The 40 position records are
  a different source from the F8 skater/goalie display slots. In particular
  the two goal-area vectors did not exactly equal the two F8 goalie slots.
- Negative control: on the second client only, inverted the low bit of each
  normal finite reciprocal fallback result while the local capture was in a
  match. That deliberately introduced a numerical difference. Across five
  attempts the first 26 records matched each time, including packet 0 after
  byte wrap. Record 27 (packet 10) differed every time. The first pair had
  timer 8778 on both sides and checksums 79cc1838 and 79cc17f1. Differences
  were in vectors 0, 4 and 24 counting the puck as 0. The comparing client
  stored reason 3 at 19:58, then the queue reset and the clock went back
  to 20:00. Four retries followed the opening attempt. At the fifth reason 3
  the counter reached the live limit of five and both games showed Lost
  Connection. The temporary changes were removed. No release was made.
- This identifies a sufficient trigger in a controlled match. It does not
  identify the exact first failure in the reported Zen 3 / Zen 5 sessions.
  Version 0.2.7 captured display positions and datagram digests, not these
  internal records. For the next paired capture, keep the game's original
  check intact, record the sender inputs and the two compared records,
  and align by attempt, packet and timer. Avoid exporting online IDs or
  unrelated data.

## 2026-12-19 - Native sync capture for F8

Used the 1.00 interface and layout established above. Check sender and comparison
instructions before locating the interface during the existing stats scan. Read
the sender index before and after the snapshot. Only export XYZ history when
the timer and checksum agree with the queued record. Read receiver failures
independently, as only the comparing peer may have them. Keep numeric data local
and separate from the optional CPU study.

Verified candidate packages with the actual starter dialogs on CUSA15447 01.00,
60 fps, two local clients on one 9800X3D. A successful match yielded 65 paired
records with no gaps or differences. A separate disposable control build with
a one-bit reciprocal variation enabled for one test player produced 135 records
per player and five saved reason 3 events on one peer. The analyzer recomputed
all 400 checksums across both runs. Every failed attempt differed at index 27,
packet 10. The five saved pairs agreed with both outgoing queues. It reported
the puck and contributing vector axes. Synthetic packet and timer mismatches,
missing records and unverified inputs were also checked, along with older F8
compatibility. No mixed CPU capture was available before release. The control
is excluded from the tag and release.

## 2026-12-19 - Mixed CPU faceoff retries at packet 210

Paired F8 reports for CUSA15447 01.00 at 60 Hz shared the same game
executable and over 1,100 datagram fingerprints each way. Zen 5 ran
0.2.8 and Zen 3 ran 0.2.9. The source change was confined to live rink
reads, but the builds differ. Repeat on identical runtimes for CPU attribution.

The standard comparison correctly skipped cross-build attribution. For an
exploratory check, used native_sync.read_native separately and aligned by
match, attempt and queue index. All 210 checksums reconstructed. On each
of five attempts the first 20 pairs matched down to all captured coordinates.
Pair 21 matched the receiving game's saved reason 3 pair exactly at packet
210. Packet numbers, animation timers, countdown and puck agreed across
clients. Attempts two through five repeated the same checksum pair.

Summing contributions showed differences in vectors 20, 21, 28, 31, 38
and 39, plus 16 on retries. Goal-area vectors 20 and 39 differed by about
7 to 9 mm in the X/Z plane. Their identities remain unverified. Excluding
both still left nonzero checksum differences on every attempt. Trace the
simulation between queue entries 20 and 21 to find the earliest divergence.

## 2026-12-19 - Same-build confirmation at the opening clock transition

Compared a second Zen 5 and Zen 3 F8 pair with compare_faceoff.py and
native_sync.py. Both ran identical 0.2.9 binaries and CUSA15447 01.00
executables at 60 Hz. Over 1,280 datagram fingerprints matched each way.
All 240 native checksums reconstructed with no gaps. On all five attempts
the first 23 records matched including every position bit. Entry 24 at
packet 240 reproduced each saved reason 3 pair. Puck, countdown, packet and
animation timer matched. Vectors 1, 8, 11, 18, 19, 36 and 40 contributed.
Goal-area vectors 19 and 40 differed by 6.5 to 7.7 mm. The remaining five
still gave a nonzero difference. Attempts 2 through 5 repeated the same
per-axis bit deltas even when the absolute checksums changed.

Across both matches the first mismatch followed the transition from
36000 to 35940 sampled ticks, with the countdown word changing from zero
to four on initial attempts and three on retries. The retry vector sets
map exactly between matches by swapping the two 20-slot halves. Identities
are unconfirmed. Trace simulation steps around clock start irrespective of
packet number. Neither the initiating operation nor CPU causality is known.

## 2026-12-19 - 0.2.10 opening faceoff trace

Added bounded Windows F8 capture at the existing packed reciprocal and
reciprocal square root fallback on SimThread. The first two 20-minute
opening windows retain 32,768 calls each with four numeric input and result
lanes, relative site, operation, FP controls and a game clock read. The
presentation thread drains frozen buffers in small batches. No arithmetic
or game comparison is changed. The read and logging can affect timing.

Local CUSA15447 01.00 control on one 9800X3D, two launcher installs at
60 Hz. The initial candidate ending at 35940 ticks produced 2731 chunks
per side through the packaged report reader. All 68 paired native records
matched, but the peers executed 2147 vs 1267 fallback calls at tick 35970.
Call order alone would give a false lead. At 35940 the first 1952 calls
from four sites agreed. Extended the final window to 35910 or reset.
Compare per tick, stable per-site sequences, unique matching contexts and
identical operands independently. Input differences are leads only. The
trace does not cover inline table calls or other arithmetic. Tested synthetic
input, result and order changes, missing chunks, mixed versions and two
windows. A mixed CPU run remains necessary.

## 2026-12-19 - Paired 0.2.10 opening distance inputs

CUSA15447 01.00 at 60 Hz, identical runtime and game hashes on Zen 5 and
Zen 3. compare_faceoff.py and native_sync.read_native reconstructed 270
records with no gaps. Every attempt matched through entry 26. All five
saved reason 3 pairs matched entry 27, packet 10. Only goal-area vectors
20 and 39 differed on attempt one (about 5.5 and 5.6 mm). Retries also
differed at 13, 28 and 38. Vector identities remain unverified.

Compared drop_calls.windows for the opening two attempts with the tagged
two-client same-host control. All 131072 mixed-host fallback calls yielded
one result per operation, control and scalar input across 19384 distinct
keys. Both attempts had the same 1952-site prefix at tick 35940. Every
client repeated its own prefix bit for bit. Exactly 308 calls differed
between CPUs, always the first of each group of six at +0xacb280 and
the first of each group of five at +0xad0c19 (154 groups each). The
same-host control matched for all 1952 calls. Earlier call sequences
can vary even in sync. The first window did not include tick 35910.

Decoded the matching executable with iced-x86. The first VRSQRTPS
at +0xacb280 already sees different inputs. The preceding instructions
at +0xacb19f through +0xacb1d9 form a projected vector, subtract it from
another vector, square components and horizontally sum after a lane
blend. Compare both source vectors, projection multiplier and velocity
before those operations next. This identifies a repeatable observation
point, not the earliest causal operation or the identity of a player.

## 2026-12-19 - 0.2.11 projection inputs at puck drop

On the same CUSA15447 01.00 binary decoded with iced-x86, both distance
loops zero the fourth square and use two horizontal additions. At +0xacb280
the point is at RDI, the signed scale at RCX+34h and the loop index in RAX.
At +0xad0c19 these are RAX, RDX+34h and RDI. Both use RSI for XYZ and
RSI+70h for the vector multiplied by the scale. Both advance by 10h up to
seven slots. Read only these numbers after checking both instruction
signatures. The local F8 report stores no host addresses. It links up to
8192 observations per attempt by ordinal to the existing two math windows.

Windows launcher candidate, two local clients on a 9800X3D at 60 Hz.
The packaged session reader exported 6734 and 7427 projections. Python
reproduced all 14161 squared distances in four lanes with separate float32
multiplies and adds. Both peers agreed on 1848 and 3080 inputs respectively
at the two sites at tick 35940. The first slot was near a goal in this
sample. Player identity is unconfirmed. Tick 35910 ended at different
points, so the analyzer withheld attribution. All 42 paired native checks
agreed. Checked missing chunks, duplicates, invalid components, slot
changes, multiplier changes, two windows and older reports. F8 can affect
timing. Cross-CPU accuracy and the original source of divergence remain open.

## 2026-12-19 - Paired 0.2.11 projection origins and native checks

Identical release binaries on Zen 5 and Zen 3, CUSA15447 01.00 at 60 Hz.
The paired F8 analyzer reconstructed 270 native records and 21097 distance
observations. Entry 26 matched exactly on all five attempts. Entry 27,
packet 10, reproduced each saved reason 3 pair. Only X and Z of vectors
20 and 39 differed on attempt one (6.05 and 5.59 mm planar separation).
Retries also differed at 13, 21, 28 and 38. Puck, timer and countdown agreed.

At tick 35940 all 4158 pairs per captured attempt shared identical target
bits and multiplier 8. Where inputs differed, both origin and motion
differed. Each peer repeated its own complete tick trace exactly. Compared
the first slot-zero origin at each site directly with native_sync.read_native
XYZ words for the first failure. Both matched exactly on both clients
(+0xacb280 to vector 20 and +0xad0c19 to vector 39). In the initial 154
target groups per site only slot zero differed. Positions are near the
goals, but no exact display goalie match establishes identity. Later tick
35910 coverage was unequal. Trace the updates producing the initial
position and motion between native entries 26 and 27. The initiating
instruction and whether CPU generation causes this remain unresolved.

## 2026-12-19 - 0.2.12 team slot source history

Decoded the matching CUSA15447 01.00 executable with iced-x86. +ac9d46
selects the team pointer array at +61c4388. +ac9ea4 and +ac9f49 walk
team +288h with stride eight. The player's +30h pointer supplies XYZ
position at +30h and motion at +50h. +ac9ed1 and +ac9f6c copy these
into the two projection arrays. +33d020 reads the same position through
the array at +61c43a0. Check three code signatures and verify slot zero
membership in the 40-entry list on every observation. No pointers leave
the reader. Sample the +6181eb4 counter used at +ac9df9, the countdown
and clock. Keep the two surrounding fallback ordinals and relative sites.
These bound each observed change, not the exact writing instruction.

Candidate update paths at +28e4d1 and +3daa44 add +50h motion to +30h
position and clamp negative Y. Exact execution path remains unconfirmed.
Two local launcher clients on a 9800X3D at 60 Hz produced 286 and 283
events with no failed reads. Slot zero matched native vectors 19 and 39
in this match. The indices can change between matches. Both moved one
counter step before 35970 ticks/countdown 5. All 13 successive X/Z
updates per side per client reproduced using float32 addition. A window
can freeze mid-update, so exclude the last unclosed counter. All 277
shared closed steps agreed on both sides and 196 paired native checks
matched. Tested missing and duplicate records, one-bit position and motion
changes, two attempts and older F8 reports. Earlier fallback sampling can
miss writes. Mixed CPU onset and player role remain unverified.

## 2026-12-19 - Paired 0.2.12 first movement directions

Identical release and game hashes on Zen 5 and Zen 3, CUSA15447 01.00,
60 Hz. The paired F8 analyzer reconstructed all 220 native records. In
all five attempts the first 21 checks matched. Entry 22 (packet 220)
reproduced the five saved reason 3 pairs with matching timer and puck.
Eight vectors differed. The monitored slots matched vectors 19 and 40.

Both detailed attempts had zero failed source reads. Using goal_changes
step ends, both slots matched for 210 common counter steps through 211,
with zero motion at 211. At 212 (step -1, still 36000 ticks) the first
movement on each peer repeated bit for bit across both attempts. The
XZ magnitudes round to 12.356 mm. The angles between peers computed
from the normalized dot product were 0.75506 and 0.75509 degrees. The
initial separation of about 0.163 mm reached 6.46 and 7.04 mm by the
first failed check. All 13 consecutive position additions on each side
of both clients in both traces reproduced in float32.

Trace how heading and the first motion are produced before the position
add. The fallback sample intervals do not resolve individual writes.
The pair does not establish a specific instruction, CPU cause or player
role. No gameplay changes.

## 2026-12-19 - NHL 20 0.2.13 opening movement heading

Disassembled CUSA15447 01.00 (82ea5a63af999ed18d9800928f980f88b1aba7007aa0b4af94a292a7c2729adc)
and checked both slot-zero state tables live in local Online Versus.
Player +30 points to state with table at image +5630a58. Table +30
(+7bbb70) can take a movement vector, store it at state +50, derive
an angle with packed atan2-style arithmetic and write the wrapped angle
at +7bc0b7 to state +88 and magnitude to +90. Other writers exist,
including +3dec21. Table +68 (+7bc6a0) converts radians to X and Z
using +4afbbf0 and +4afb000, multiplies by speed, clears components
below 2^-16 in magnitude and writes +50 at +7bc755. Zero speed clears
both. This does not establish which path first supplied the angle.

F8 checks instruction signatures, state table and ranges. Optional CCD6
suffix per side is +80, +84 (angle-like fields with uncertain roles),
+88 and +90 in float bits. Pre-clock stride reduced from 16 to 4.
Use paired closed steps, excluding stationary placement from movement
counts. Reference trig is a consistency check, not a native bit guarantee.

Local upgrade and fresh candidate on one host gave 279 and 274 changes,
zero failed reads and 268 aligned steps per side. First motion at step
-1 matched the reference exactly for both slots on both clients. All
13 moving additions per slot reproduced. 53 paired native checks agreed.
Some projection groups could not be aligned. Tested missing, duplicate,
changed fields and invalid floats, plus both previous mixed CPU attempts
(still diverge at -1). Samples may miss intermediate writes. Need a new
mixed pair to distinguish different inputs from different conversion
or another write. No change to gameplay or checksum decisions.

## 2026-12-19 - Paired 0.2.13 heading and speed at first motion

Compared Windows F8 captures from Zen 5 and Zen 3, identical runtime and
CUSA15447 01.00 hashes, both 60 Hz. Used compare_faceoff.py and checked
goal_changes.steps, motion_error and integrates on both closed histories.
Zero failed reads. All observed fields in both tracked slots agreed
through counter 211 (210 and 211 shared preceding steps respectively).
Counter 212, still at 36000 ticks, was the first observed movement on
both attempts. The same headings repeated on each attempt. In degrees,
side zero was 201.52130 vs 200.76627 and side one 338.48013 vs 339.23528.
The two other angle fields first differed later, at relative step 6 or
later. Speed was equal or one float32 step apart at onset.

The sine/cosine reference reconstructed X/Z exactly for all 104 moving
samples (13 steps x two sides x two attempts x two peers), as did the
position additions. Replaying first motion with the same heading and
the two original speeds reduced the gap from about 0.163 mm to less
than 0.000002 mm in either direction. This isolates the stored heading
as sufficient to explain the observed gap, without identifying its writer.
The last sampled +3326c8e before each first moving observation had
identical inputs and outputs, one to four fallback calls earlier. Neither
the sampling interval nor the two candidate paths prove which store ran.
Trace the first heading write and its source vector and target next.

native_sync.read_native verified all 220 checks. The first 21 records
including raw inputs matched on each of five attempts. All saved reason
3 pairs reproduced at entry 22, packet 220. Puck, countdown and timer
matched. In both detailed attempts the monitored positions matched
vectors 19 and 40 at step +7. In an offline recomputation with
native_sync.contributions, replacing only those two vectors at entry
22 left six differing vectors and a checksum mismatch on every attempt.
That late substitution cannot predict the effect of fixing an earlier
shared cause. No evidence yet identifies the initiating CPU instruction
or independently establishes player roles. No gameplay change.

## 2026-12-19 - 0.2.14 first heading writer

CUSA15447 01.00, same local executable hash as the 0.2.13 analysis.
A lab-only data watchpoint on SimThread saw +7bc0b7 under +3d6930
(return to +3d690e), but first observed nonzero stores two and five
steps late compared with the state histories. Removed the watchpoint.
Disassembled the caller and setter with iced-x86. Captured the actual
path independently of thread assignment, using per-worker ordering,
same frame, state, counter, slot, table and return to +3d768e.

+3d7179 subtracts state position from the vector loaded at +3d7155.
+3d71f0 divides to get a scale. +3d7202 subtracts existing motion from
the scaled difference. +3d720b supplies the correction to the direction
test. +3d7321 holds the applied change before addition. +3d7640 has
the candidate and cap. +3d7684 supplies the vector passed via +3d768b.
+7bbda1 has the absolute division result. +7bc0bf sees the heading just
stored at +7bc0b7 and the effective movement vector. No raw register
dump, stack data or pointers in CCD7. Retain up to 16 complete moving
chains per side per opening window. Zero-vector paths can skip division.

An early read found no installed sites. Switched to explicit
fixed-length jump encoding. Verified all nine bypass targets before F8,
recording targets at opening and bypass again after freezing. The sites
are prepared at load, with an aligned destination switch during F8.
Replay displaced instructions once. Disabled recording still has branch
overhead. Other paths can be missed. Developer tests on one Windows
9800X3D, upgrade and fresh launcher installations, logged 26 and 28
writes. All 54 matched the reference subtraction, scale, scaled vector,
correction and ratio. 13 writes per side per peer linked to closed
steps including first movement at -1. All 38 fields matched at onset.
One extra write per side on one client lay beyond the shared steps.
The first correction normalized to the first limit matched the applied
change, atan2 residual below 0.000024 degrees. All 54 paired native
checks agreed. Tested missing and duplicate records, one-bit changes,
two attempts and older reports. Mixed CPUs and destination selection
upstream still need evidence. No change to movement or sync decisions.

## 2026-12-19 - Packaged 0.2.14 heading check

The module becomes readable before static patching completes. Verify
the sites after loading. A pre-load read alone cannot establish that
the first candidate skipped installation. With release 50a25bd3, both
packaged clients reached the opening faceoff. All 50 paired native
records, 243 shared closed steps per side and the 38 fields per first
heading write agreed. Two later projection groups lacked alignment.
The first target was roughly X -0.32322, absolute Z 26.512522.
The earlier candidate match saw X near -0.01802 with the same absolute
target Z. Match-to-match variation on one host is not a desync.

Conditional prediction for the previous 0.2.13 pair only. If target Z
was the same as in both local matches, initial motion was zero and
the direction followed the target, X = start X + tan(heading) times
(target Z - start Z) implies a lateral target difference of 12.43 mm
on both sides. No target was recorded in 0.2.13. Compare actual paired
destinations and all intervening operands before drawing conclusions.

## 2026-12-19 - Paired 0.2.14 target X confirmed

Windows 60 Hz Zen 5 and Zen 3, matching runtime and CUSA15447 01.00
hashes. Compared F8 exports with compare_faceoff.py, read_writes and
the goal histories. Both traced attempts had matching closed samples
through counter 238. Use counter 239 for onset, still at 36000 ticks.
Here step zero lands at 246 because the earlier countdown 5 is sampled
at 36000. Some windows include a reset counter. Verified onset against
the raw event order and previous motion, independent of the anchor.

Of the inputs to the first recorded calculation only destination X
differed. Slot zero on the two sides differed by 12.42995 and 12.42903
mm, Zen 5 more negative. Both repeated across attempts. Absolute target
Z was 26.512522 m and absolute origin Z was 25.692101 m, with zero X
origin and zero motion. The previous 12.43 mm prediction holds in this
pair. Stored heading gaps were +0.755105 and -0.755091 degrees.

All 64 records passed heading_writes.check_math. Replayed first movement
with float32 rounding after each operation. Subtract origin, scale by
1/5, subtract existing motion, normalize to the first limit, add existing
motion and check the cap. Exchanging only destination X reproduced the
other peer's correction, applied change, setter and effective vectors
and absolute X/Z ratio bit for bit both ways. First positions separated
by 0.163 mm. This isolates an upstream target difference, not its cause.

native_sync reconstructed 240 checks. First 23 entries matched including
raw inputs each attempt. All five saved reason 3 pairs matched entry 24,
packet 240, with identical timer, puck and countdown. Only vectors 19
and 40 differed. Their XYZ matched the observed slots at counters 240
and 241 on attempts one and two respectively. Replacing both in offline
checksum replay restored equality all five times. Neither alone did.
This earlier check differs from the 0.2.13 match with eight differing
vectors. It does not justify forcing positions or skipping sync checks.

Rechecked the matching local executable with iced-x86. +3d6973 loads
player +78h, +3d697c follows +58h, +3d7145 copies that pointer and
+3d7155 reads the destination at offset zero. Trace the writes feeding
that vector before counter 239. The writer, target selection inputs,
player roles and CPU causality are still open. No gameplay change.

## 2026-12-20 - 0.2.15 opening destination writer

CUSA15447 01.00 on Windows. Local eboot SHA-256
82ea5a63af999ed18d9800928f980f88b1aba7007aa0b4af94a292a7c2729adc.
Followed player +78h then +58h. A temporary SimThread data watchpoint
in a local match identified the stationary store +3cfd18. Filtering
for motion found +3d4c6f in +3cf110, called from +446264. Both clients
hit it at counter 256. The X bits matched the heading input. Removed
the watchpoint before packaging.

Checked the same executable with iced-x86. +41fca0 supplies the point
and reference at +425ac0 and +425b0a. The path at +420ab9..+420b7a
builds an optional lateral sample from an amplitude, residue and phase.
+423222 and +423253 bound a lateral input. +4259ee blends two points.
+3d1430 reads +490h and +4b0h, subtracts and normalizes. +3d29fc
through +3d2a30 scales and limits a distance, projects from the reference
and then bounds Z before assembly at +3d32d1. +3d4c6f writes the vector
read at +3d7155. Added 25 instruction signature checks and F8 sampling
sites. CCD8 keeps selected numeric inputs and intermediates with a mask.
Only attach upstream data on an exact point and reference match within
the same side, window and counter. Join CCD7 by exact destination too.

+41ff62 loads a table selector. +420beb selects a value by index and
+420c02 saves it. +4231c7 multiplies by 0.0254. In a same-host local
test the resulting lower limit was -0.3302 m. The unclamped input
was -1.617861 m. Offline replay from the captured point, reference and
distance with 13 inches reproduced both destination X values exactly.
Changing only this bound to 12.5 inches moved X by 12.4342 and 12.4335 mm.
This is close to the 0.2.14 gaps but does not reproduce them exactly.
The earlier reports lack the limit, sample and point. Check all three
before attributing any difference to selection, CPU or game state.

Tested two local clients from the final candidate through the launcher
package store (fresh and upgrade from 0.2.14), F8 at the menu. Both
selected index 1 and 13 inches at onset. All 60 writes passed selected
float32 checks. The two sides matched the first heading inputs, 239
shared step ends agreed per side and all 56 paired native checks agreed.
One unmatched native entry. Tested one-bit changes, missing and duplicate
writes, two synthetic windows and the original 0.2.14 pair. Mixed CPU
testing remains open. No gameplay or sync changes.

## 2026-12-20 - 0.2.15 mixed CPU opening split follows Game Style

Windows CUSA15447 01.00, identical runtime and game hashes. One paired
F8 session at 60 and 120 Hz respectively. Used compare_faceoff.py and
read_targets on the first two opening windows. At counter 229 on both
sides, the sample inputs, scaled sample and raw lateral input matched
exactly. The first observed split on the traced path is the limit index.
All 40 writes on one client used index 1 (13 inches), all 40 on the
other used index 2 (12.5 inches). All 80 passed the selected arithmetic
checks. Both raw inputs were beyond the negative limit. First destination
X differed by 12.4290 to 12.4300 mm and headings by about 0.755 degrees.

Checked the same local game executable with iced-x86. +cce3fd refers
to NHL::GameData::Tweak, +cce413 obtains the typed object and +cce426
stores its pointer at +6257740. +247836e registers the field named
Tweak_GameStyleTweakSetting (ID 8b6h). +24783bb and +468450e use the same
field identifier 1b9230b3h. The latter path initializes the pointer at
+678h, base index at +690h and stride at +698h (+468458a..+46845ad).
+41ff40..+41ff62 reads element zero into R13. +420beb uses that value
to select the limit. This identifies the in-memory Game Style setting.
The menu mapping and the code that chose different values are unverified.

Replayed the projection with float32 rounding both ways on both sides
and both attempts. Substituting only the other limit left 3.73 to 4.86
micrometres of X error. Using the other point as well reproduced the
other destination X bit for bit. Do not patch just the lateral cap.
read_native reproduced 230 records. The first 22 pairs each attempt
agreed including raw inputs. All five saved reason 3 failures matched
entry 23, packet 230. In offline replay matching vectors 19 and 40
restored equality in four attempts. Attempt five also differed at 25.

## 2026-12-20 - Matching Game Style stopped the Online Versus loop

The tester confirmed that the two players changed only Game Style to
match. They kept their respective 60 and 120 fps settings. The opening
faceoff stopped repeating on the same pair of PCs. This isolates Game
Style as the effective workaround in this retest. The evidence for the
successful run is the tester's confirmation. The numeric indices above
come from the failing match. Other CPU pairings remain unverified.

## 2026-12-20 — Windows crash triage on 1fcf2f2f

- Checked v0.2.4 page_manager.cpp:84 for #78. Removing a write watcher at zero aborts. No attached runtime log or stack identifies the caller. In texture_cache.cpp the GC download path could inspect and remove the same tracked range concurrently with InvalidateMemory. Lock the image through the edge check, download decision and untrack, then release before unregister and readback. Also guard TrackImage's range check. Retain the assertion. A one-watcher model interleaving snapshot, decrement and clear for two removers allowed underflow in 18 of 20 schedules before locking and neither serialized order afterwards. This models the race only. Recheck Be A Pro saves under GPU memory pressure on affected hardware.
- #59 matched CreateFileMapping2 failure at v0.2.2 address_space.cpp:225. Windows refused the committed backing store. Correct the inherited title and return the original resource error after the memory dialog. Forced extra_dmem_in_mbytes 1000000 in isolated data showed the NHL 20 dialog, exit 1455, no runtime crash file. The start wrapper can still report a nonzero exit.
- #60 and #61 on v0.2.3 ended with 0xcfffffff without a runtime exception. Startup warnings alone cannot locate a hang. Obtain the last responsive screen and thread stacks during a repeat on current main.
- tools/build_windows.ps1 Release passed. Offline CUSA15447 01.00, 1280x720 pad pipe, RTX 5090, remained responsive at 36 seconds and accepted window close. No full match or save reproduction.

## 2026-12-20 — Be A Pro pressure retest on 412d8ee5

Windows, RTX 5090, CUSA15447 01.00 offline, 1280x720 pad pipe, isolated test profile and fresh Pittsburgh career. Used tools/build_windows.ps1 Release. For the diagnostic executable only, set trigger_gc_memory to 0, pressure_gc_memory to 1 byte and critical_gc_memory to UINT64_MAX in GarbageCollectImages. This forces the normal pressured pass without physical VRAM exhaustion. Counted download candidates with a tracked range before UntrackImage and DownloadImageMemory calls in that pass every 120 ticks. Kept the page assertions enabled. Restored source and rebuilt the standard executable.

My Pro > Edit Player > Details > Preferred Jersey Number, then Continue > Save Changes, followed by Save & Exit. First edit 21 to 23 persisted after Continue from the main menu. Second edit 23 to 26 persisted after closing the process and reopening the career in the standard build. Verified in Details, since the assigned roster number can differ. The career DATA file was rewritten on both exits. Across the two editor saves the sampled tracked counts increased 127 to 129 and 167 to 169, with downloads 127 to 129 and 164 to 166 respectively. Last sample at tick 13080 had 185 tracked candidates and 182 downloads. No assertion or crash. The ordinary build had no diagnostic output.

Pass for these save and reload flows. Counters establish path coverage, not simultaneous access to the same texture. No pre-fix game reproduction or test on the original GPU. The link to the reported assertion remains plausible but unconfirmed.

## 2026-12-20 — NHL 20 runtime diagnostics on ae8fb4fe

Traced main.cpp hardware setup, Emulator::Run, Log::Switch, the file sink, assertion and exception writers, and the launcher report reader. Normal log truncation removed startup lines and the default warning filter hid device and game information. A crash marker can arrive without a log. The launcher can prepend an older hardware header to a trimmed append log.

Write and flush startup and guest summaries directly, repeat current CPU and selected Vulkan information with progress every ten seconds up to the configured cap. Sample the texture collector's current usage, budget, pressure threshold and cumulative work alongside successful SaveData mounts and unmounts. No save names. Removed argument and environment value dumps. Crash markers flush their original fields first, then add a hardware-name-free snapshot, Windows thread ID and assertion offsets inside the runtime. Assertion locations are per thread.

Windows Release build via tools/build_windows.ps1. Isolated offline CUSA15447 01.00 launches on RTX 5090 with separate logs kept nhl20_log.txt. Normal replaced the sentinel, append with *:off kept both headers and the latest sample survived forced termination. A one-byte cap kept startup through guest execution. Invalid synthetic PSF triggered an assertion with five runtime offsets and a 426-byte marker. Checked the launcher origin/main Reports.cs reader and scrubber on an oversized synthetic append log with a stale header and the real latest summary. Current CPU, selected GPU, driver and counters survived. Tested the runtime redactor and launcher scrubber with drive, UNC, Wine, Unix, escaped, spaced and multiline paths.

No live report submission. A killed process cannot write a stack, and a delayed sample, full disk or missing attachment can still limit diagnosis. Use the exact runtime binary for stack offsets. No native Linux or Wine run.
A separate offline startup with a disposable profile recorded two mounts and two unmounts at 30 seconds.

## 2026-12-26 — Start-up freeze, memory and processor (reports #105, #106, #115 to #117, #124)

The saved pipelines were compiled on the thread that owns the window (`PipelineCache::WarmUp` in the constructor), so Windows saw a program that does not respond. Report #124 spent about 20 s there and was closed. A worker thread compiles them now while the main thread takes window events. The effect was measured on the NHL 17 runtime, which has the same code: 18 s "not responding" before, none after.

Guest memory was committed with the size of a PS4 Pro devkit. `InitialTotalMemory()` uses the normal console size unless Pro or devkit mode is on, 2.6 GB less by size. Measured 14 s into the same offline start (CUSA15447 1.00, idle PC): 11.36 GB before, 8.94 GB now. Log header, device-lost and out-of-memory lines show RAM and commit left.

Reports #105, #106 and #115 to #117 are one PC with the illegal-instruction code 0xc000001d and no log. The build needs AVX2. The start program (`tools/start/CrossCreaseNhl20.cs`, what the launcher runs) and `run_nhl20_online.ps1` now ask Windows and show a message. That this PC lacks AVX2 is inferred.
