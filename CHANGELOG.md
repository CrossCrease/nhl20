# Changelog

All notable changes to CrossCrease NHL 20 are documented here. The project uses
[semantic versioning](https://semver.org/); the version source of truth is `tools/release/VERSION`.

The runtime branched from the CrossCrease NHL 17 runtime at its release 0.4.16. Earlier runtime
history is in the [NHL 17 changelog](https://github.com/CrossCrease/nhl17/blob/main/CHANGELOG.md).

## Unreleased

- World of CHEL on update 1.20: players who began on 1.00 and players who began on 1.20 can play together. The game now uses the
  player classes of the installed update for everybody. Loadouts, traits and progress stay.
- **World of CHEL Pro-Am** on update 1.20 starts and ends. It stopped with "Game configuration failed", and after a match the screen
  stayed black.
- **Hockey Ultimate Team:** after a HUT Challenge played online with a friend, the invited player no longer gets stuck on an empty page. Objectives,
  game stats and the way back to the menu show as they do for the host.



- Live rink: goals, assists and the box score of every player (time played, penalty minutes, shots, plus/minus, hits, blocked shots, giveaways,
  takeaways, faceoffs and passes; for goalies shots and goals against), on 1.00 and 1.20. The website shows them once the server supports it.
- **Game update 1.20.** The runtime supports NHL 20 with the last update (1.20) next to 1.00: resolution choices, 120 fps, the online
  connection, the live rink and the F8 match recording. It reads the version from the game and uses the values of that version. With
  a version it does not know, the live rink and the F8 recording stay off and the log says so.
- Developer testing: in `tools\online_test.ps1` the computer now plays every skater by default, on 1.00 and 1.20; `-NoComputerPlays` gives the
  skaters back to the pads. `-BaseOnly` starts 1.00 although the update is installed.


- Live rink: a double minor counts 4 minutes and a major 5, as in the game (a double minor was sent as 5 minutes and a major as 10), and
  the names of penalized players come at once from the second match of a session on.

- **Club logos show again.** In World of CHEL club matches the clubs' logos were missing or broken in the dressing room and the score bar. The game draws
  them itself, and the runtime did not hand the finished pictures back to it. Old broken ones are cleared when the game starts.

- **Direct connection when it is faster.** In a one-on-one online game, both runtimes measure the direct path to each
  other while the game loads. The game uses it when it has lower latency than the relay, and goes back to the relay if it
  stops. Needs this version on both sides and a server that supports it; otherwise the relay is used as before. The
  opponent's program then gets your IP address, which the relay hides (see README, Direct connections).

## 0.2.22 — Website codes in the F3 friends panel

- Press **F3**, select the person icon and choose **Make website code**. Use the code once within five minutes to sign in on crosscrease.com and comment on NHL 27 rosters.
- The friends list and the Join CrossCreaseNet card now show **NHL 24 (ICEHOUSE)**. Both changes use the shared CrossCreaseNet panel at 30c4e98.

## 0.2.21 - Do not disturb, invites to everyone online, and times in the friends chat

- **F3 panel: times in the chats.** Every message shows when it was sent: the time today, "Yesterday" and the time, and the date for older messages.
- **F3 panel: invite settings, Do not disturb and invites to players who are not friends.** The CrossCreaseNet friends
  panel is updated from 0.2.0 to 5bbf1c0. Your ID has two new switches: "Players who are not my friends can invite me"
  (on by default) and "Do not disturb", which stops every invite to play, from friends too. A player in Do not disturb
  has a red status dot and "Do not disturb" in front of their status, and players who try to invite them are told why.
  VS now shows on every online NHL 20 player on the same game version, friend or not, in the player list, the search and
  chats. An invite from a player who is not a friend says so and has Block next to Accept and Decline.

## 0.2.20 - Borderless full screen by default

- The game opens in borderless full screen instead of a small window. Choose **Windowed** under **Display mode** in the launcher (`-Display windowed`) for a 1280x720 window. **F11** still
  switches while you play.

## 0.2.19 - Fix for the game closing at start, Unranked in the friends panel, less memory needed

- The game window no longer freezes at the start while the saved graphics pipelines are prepared. Windows called it "not
  responding" and could close it (report #124: 20 s). The log says how long it takes.
- The game reserves 2.6 GB less memory (RAM plus page file) at the start. When memory runs out, a message says what to do
  and the log shows how much was left.
- A PC whose processor has no AVX2 gets a clear message instead of a game that ends without a word (reports #105, #106,
  #115 to #117).
- Developer testing: the pad pipe accepts stick positions (`lx`, `ly`, `rx`, `ry` with 0-255, 128 is the centre), as `tools/control_nhl20.ps1 -Stick` already sent them. Until now the runtime refused them, so a test client could not skate.
- Developer testing (NHL 20 1.00): `tools\online_test.ps1 -ComputerPlays` (also on `run_nhl20_game.ps1` and `run_nhl20_online.ps1`) starts a game in which the computer plays every skater, so an online test game runs to its end with no pad input. Both players of a game must use it. It is a test patch in `patches\test`, never part of a release package.
- **F3 panel: Unranked.** Challenge a friend to Unranked Online Versus, or look for an Unranked match.

## 0.2.18 - Automatic settings recovery, less input lag and clearer menu text

- Menu letters could still be garbled or missing in rare cases, because the earlier fix only noticed text the game wrote while the runtime was uploading the letters. Text written just before the upload is noticed now too.
- NHL 20 now backs up damaged config.json and users.json files and restores defaults automatically at startup.
- Combine rapid stick updates within one controller report while retaining
  changes to buttons and touches. This reduces the backlog on busy pads.
- **Less input lag.** A finished frame no longer waits for the next emulated vblank before it is shown. By default (`paced`) the runtime presents each frame at a steady point just after the host GPU has finished drawing most frames (the 95th percentile of recent GPU-done times after the vblank), so frames stay evenly spaced; the game still sees the flip at the vblank, so its timing is unchanged. Measured in one NHL 20 1.00 Play Now match, switching timings live (pad pipe, RTX 5090, 240 Hz): pad to screen went from 62–67 ms to 43–47 ms, the runtime's part from about 50 ms to 35–38 ms; in the 30 fps language screen from 73 ms to 42 ms. `SHADPS4_PRESENT_TIMING=ready` presents as soon as a frame is handed over (pad to screen about 40 ms, frames a little less evenly spaced); `vblank` restores the old timing. The pad pipe command `present <vblank|ready|paced>` switches it while the game runs.
- Input latency probe for developers: `SHADPS4_LOG_INPUT_LATENCY=1` logs, for every pad press, how long each stage took (pad to game read, game read to frame, frame to ready, ready to presented, presented to on screen via Vulkan present wait), a median/p90 summary every 16 presses, how the game reads the pad, and frame pacing.

## 0.2.17 - Graphics crash fix, clearer startup errors and better crash reports

- Added NHL 20 runtime and graphics summaries, save activity counters and Windows assertion stack offsets to help diagnose hangs and crashes even with restrictive log filters.
- Fixed a race that could close NHL 20 when the graphics cache freed a texture while the game was writing to it (possible cause of report #78). Verified two Be A Pro jersey preference saves and reloads with forced texture cleanup.
- Low-memory startup failures now identify NHL 20 and return the Windows error after showing recovery steps (report #59).

## 0.2.16 - Online Versus chooses a relay route using both players’ ping

- Measure both relay sites for Online Versus and block direct gameplay UDP on online launches. Requires the matching CrossCrease NHL 20 server.

- Documented how matching Game Style stopped the Online Versus faceoff loop in a 0.2.15 retest with different frame rates.

## 0.2.15 - Trace how movement targets are calculated at puck drop

- F8 captures the source vectors, distance limits and destination used for opening movement near both goals. Paired reports help locate differences before the heading calculation. The faceoff loop can still occur.

- Documented the first target difference and its effect on opening movement in paired 0.2.14 reports.

- Recorded the packaged 0.2.14 heading trace check and a prediction to test with paired reports.

## 0.2.14 - Trace the calculation of the opening movement heading

- F8 now follows the target, movement vector and intermediate calculations through the heading write near both goals. The faceoff loop can still occur.

- Documented where the first goal-area movement differs in paired 0.2.13 reports.

## 0.2.13 - Trace the direction of the first movement with F8

- Record angles and speed near both goals more frequently before the clock starts. Compare the stored heading with the actual movement to investigate faceoff resets. The loop can still occur.

- Documented a difference in the direction of the first goal-area movement before the opening clock starts.

## 0.2.12 - Trace goal-area movement before puck drop resets with F8

- Capture position and motion changes for the two opening goal-area slots and link them to the native sync checks. The faceoff loop can still occur.

- Traced a repeated faceoff reset to position and motion differences already present before distance projection.

## 0.2.11 - Capture position and projection inputs around puck drop with F8

- Extend local Windows reports with the inputs to two distance calculations. The paired analyzer reconstructs each distance before comparing the components. The faceoff loop can still occur.

- Documented a repeatable opening faceoff calculation difference on identical 0.2.10 builds.

## 0.2.10 - Trace individual math calls around the opening faceoff with F8

- Save up to two windows of simulation reciprocal and reciprocal square root fallback calls on Windows. The paired analyzer checks the first observed difference in aligned calls. The faceoff loop can still occur.

- Confirmed the faceoff checksum mismatch on identical 0.2.9 builds as the game clock starts.

- Documented the first paired Zen 5 and Zen 3 native checksum failures during Online Versus faceoff retries.

## 0.2.9 - Fix skater and puck movement in live rink broadcasts

- Fix live rink broadcasts showing skaters ahead of the play and the puck freezing or jumping during passes and clears.

## 0.2.8 - Capture NHL 20 sync checks during repeated Online Versus faceoffs

- Expand Windows F8 diagnostics with NHL 20's native packet numbers, checksums, animation timers, position inputs and recorded mismatch reasons. The paired analyzer reconstructs and compares the checksums.

- Documented the native Online Versus sync checks and reproduced the faceoff retry and disconnect sequence locally.

- Documented the first repeatable rink position difference in paired 0.2.7 faceoff captures.

## 0.2.7 - Compare player and puck movement during repeated Online Versus faceoffs

- Expand optional F8 reports for repeated faceoffs with frame-by-frame rink positions, packet checksums, random API call counts and paired analysis of clock resets and sampling gaps.

- Recorded the matched 60 fps faceoff retest and remaining diagnostic gaps.

- Documented the 0.2.6 mixed frame rate Online Versus control and the limits of CPU fingerprint comparisons.

## 0.2.6 - Press F8 at the main menu to diagnose repeated Online Versus faceoffs

- Press F8 before Online Versus on Windows to save an optional local CPU and faceoff report after exit. Compare two reports with tools/diagnostics/compare_faceoff.py. The mixed-CPU loop remains under investigation.

- Document standing CPU requests and the separate 30-day profile expiry.

- Add optional post-game CPU measurements for Online Versus on supported Ryzen 5000 desktop PCs, with sharing controls and an offline comparison tool.

- Documented the 0.2.5 launcher upgrade, public download and local Online Versus checks in the development log.

## 0.2.5 - Test the Online Versus fix for repeated faceoffs across different CPUs

- Online Versus now uses the same reciprocal math at 99 more instructions in NHL 20 1.00 on Windows. This addresses a cause of repeated faceoffs and disconnects between different CPUs. Two local clients completed the first period. Mixed Zen 3 and Zen 5 testing is still pending.

- The runtime now logs a sample of native CPU differences from the shared reciprocal table for Online Versus troubleshooting. Removed a development switch that could change the results on one PC.

- Discord shows the match mode above the live score and period. The home team comes first. If either abbreviation is unavailable, the score uses Home and Away.
- With a compatible game server, players can opt in to show their one-on-one Online Versus opponent on Discord. Set General.crosscrease_discord_opponents to true in user/config.json while the game is closed. This setting is off by default.

- **Live rink: penalties, the penalty box and offside.** The runtime now reports every penalty with the player, his number, what it was for and the minutes; who sits in the penalty box and how long he has left; a delayed offside, power plays and power-play time; and which dot is the goalie. Read from the game's own event log and player variables (`documents/live-rink.md`). Needs the server update that accepts the new fields first.

## 0.2.4 — Show NHL 20 on Discord with CrossCrease

- Discord shows the game cover, CrossCrease badge, 'Plays on CrossCrease' and elapsed time. This is on by default after updating when Discord Desktop is running and activity sharing is allowed. To opt out for this game, set General.crosscrease_discord_presence to false in user/config.json while the game is closed.
- The runtime log is now nhl20_log.txt and includes CPU and GPU details. Launch and runtime logs hide personal paths.

## 0.2.3 — Try 120 fps in offline games and real-time cutscenes

- Choose 120 fps in NHL 20 settings with launcher 0.20.1 or newer. The default stays at 60 fps. Use 60 fps online.
- Real-time cutscenes and menus can now run at full refresh. Wide arena shots and some scenes after whistles still drop below 120 fps.
- Reduced texture lookup work and GPU readback stalls. Late frames can use an empty refresh interval.

## 0.2.2 — Look for a match and chat with anyone from F3, every team stat on the live rink

- **F3 panel: looking for a match and chat with anyone.** The CrossCreaseNet panel (0.2.0 plus a fix) can post that you are looking for an Online Versus match (any mode, Competitive or Casual) and shows other NHL 20 players' posts with a Play button that sends them a challenge. You can write to players who are not your friends (click them in NHL 20 players); their chats appear under Messages. The account page has "Players who are not my friends can message me" (on by default). Also fixes the game closing when "Make a sign-in code" or "Disconnect Discord" was pressed in the panel.
- **Live rink: all team stats.** The live rink now gets every stat in the game's own stats screen: passing, time on attack, penalty minutes, power plays and shorthanded goals join shots, hits, blocked shots and faceoffs. The runtime finds them by the game's own variable names instead of through the scoreboard, which only carried the stats on screen.
- **Live rink: delayed penalties.** While the referee's arm is up for a delayed penalty, the runtime reports which team will be penalized (`delayed`), so the website can show it.
- **Live rink: no more dots where no player is.** A player in the penalty box, the players frozen near the benches between periods, and a goalie pulled for an extra skater are no longer shown as players on the ice.
- **Live rink: team colours fixed.** Home and away were mixed up in the game's player slots (slot team 0 is the home team), so the home goalie was shown with the away players.
- Test switch `CROSSCREASE_LIVE_DUMP=<file>` writes every live-rink report to a file, also offline.
- Needs the game server that accepts the new `shGoals` and `delayed` keys: deploy the server first.

## 0.2.1 - Online Versus no longer loops back to the faceoff between different CPUs

- Online Versus between two different PCs no longer keeps going back to the faceoff: approximate math instructions now give the same result on every CPU.

## 0.2.0 — Watch Online Versus matches live on crosscrease.com, a fix for matches that never started, and hair and crash fixes

- **Live rink.** While an online match runs, the runtime reads the puck, every player including both goalies, the clock, the period, goals and the team stats (score, shots, hits, blocked shots, faceoffs, and any other stat the game's scoreboard names) from NHL 20 1.00's memory, and reports them twice a second over the player's existing sign-in connection, so crosscrease.com and the launcher can show the match live. The server shows only online matches. Addresses and how they were found: `documents/live-rink.md`.
- The NHL 17 notes and scripts that came with the NHL 17 runtime moved to `reference/nhl17/`, kept as reference only, so they are no longer mixed in with NHL 20's own files.
- The game window is now named `CrossCrease/<game> v.<runtime version> | <title ID> - <game title> <<game version>>`, for example `CrossCrease/nhl20 v.0.1.1 | CUSA15447 - NHL™ 20 <01.00>`.
- The taskbar shows the game's own icon instead of the shadPS4 logo.
- Fixed a crash that could close the game during a match, for example when resuming from the pause menu (report #42). A memory readback could write old GPU data over memory the game had just written (seen as an allocator tag overwritten with all ones); readback snapshots are now written on the GPU thread, and only to pages no other fault has served.
- Fixed long dark wedges and streaks from players' hair and beards in replays, cutscenes and on the bench. The game hides single hair strands by giving their vertices an invalid (NaN) position; the PS4 drops every triangle with such a vertex, PC graphics cards drew it stretched across the screen. Such triangles are now clipped away, which also removes the black blocks in replays and the black columns above the players at team select.
- Fixed hair drawn in the wrong place: long black strands in replays and cutscenes, black columns above players at team select, a hair blob under a skate and streaks across faces. The game reads GPU results back when it fits each player's hair, and the runtime served those reads from stale memory (readback mode Relaxed). NHL 20 now runs with Precise readbacks; the start program and the default config set it, so existing players get it too. No frame-rate change was measured.
- Fixed Online Versus getting stuck on a dark screen or on "Finding opponent" when the PC's microphone sends no sound, for example a wireless headset that is switched off. Reading the microphone held its port for up to a second at a time, and the game's voice chat, which the match start waits for, queued behind it. A microphone read now waits at most one short audio block and gives silence for what is missing, as a PS4 does.

## 0.1.1 — Choose the picture resolution: 720p for slower PCs, up to 1440p

- **Resolution choice.** The start program takes `-Resolution 720p|900p|1080p|1440p` (900p, NHL 20's own
  1600x900 scene, stays the default) and adds that choice's patch from `patches/resolution/`. 720p draws
  the game scene at 1280x720 for weaker graphics cards; 1080p draws it at 1920x1080; 1440p draws scene
  and picture at 2560x1440. Checked on 1.00: every scene target has the chosen size, and a Play Now
  match had a correct picture and HUD at 60 FPS with each choice.
- No 120 FPS choice for NHL 20: at a 120 Hz display its game clock ran at about half speed (NHL 17's
  120 FPS option does not carry over). The start program stays at 60.
- `SHADPS4_LOG_RENDER_TARGETS=1` logs each new render target size and format once (texture cache), to
  check what resolution a game really draws at.

## 0.1.0 — First NHL 20 runtime, with the friends panel (F3)

- NHL 20 has its own server ports (sign-in 32318, PSN WebAPI 32319, CTS 32314, redirector 42231),
  so its server can run beside NHL 17's on one machine. The start program and
  `run_nhl20_online.ps1` send the game's built-in redirector port to the one in
  `online/server_connection.json`. Checked on 1.00: two players signed in, entered the Versus hub,
  were matched and played at 60 FPS.

- **First NHL 20 runtime release.** The CrossCrease launcher installs and updates this runtime for
  NHL 20 from this repository's releases (`crosscrease-nhl20-feed.json`). The feed names the package
  `nhl20-runtime`, not `runtime`, so the NHL 17 runtime 0.4.x that launchers installed for NHL 20 does not
  count as newer. Until now NHL 20 ran in
  the NHL 17 runtime, which lacks the NHL 20 fixes below.
- Runtime package: `tools\crosscrease-nhl20.exe` (start program for the launcher's Play, also under
  Wine/Proton; built from `tools/start/CrossCreaseNhl20.cs`), `tools\run_nhl20_game.ps1`,
  `tools\run_nhl20_online.ps1`, and `online\` with NHL 20's public connection files (default server
  `nhl20.crosscrease.com`, the CrossCrease CA certificate and the 1.00 trust patch), now tracked in
  this repository (`online/`).
- Friends panel: CrossCreaseNet ef75b29 (list of every player of the game on CrossCreaseNet, with
  Add), the same panel as NHL 17 0.4.17.
- Test scripts no longer apply NHL 17's code patches to NHL 20. The runtime matches patches only by
  game version and file name, so `run_nhl20_game.ps1` wrote NHL 17's 1.00 shot crash guard (26
  bytes at NHL 17 addresses) into NHL 20 1.00's code in every scripted test. The NHL 17 patches are
  removed from this repository; NHL 20 patches go in `patches/nhl20-*.xml`. Players were not
  affected (the launcher's Play passed no patches).
- Friends panel (CrossCreaseNet e97b721): Join with Discord / Sign in with Discord (in the web browser); Connect Discord under Your ID.
- Friends panel (CrossCreaseNet 7e8444b): join CrossCreaseNet in one click (a name, no password); sign in with a one-time code from another PC; Your ID (person icon) makes codes and adds or changes the password.
- Security review: the friends panel (CrossCreaseNet a302af5) asks for a one-time ticket for this game account only; a wrong PC clock no longer signs the player out.
- Friends panel (F3): **Join CrossCreaseNet** for players without a CrossCrease ID: create one (name and password) or sign in, right in the panel; a PC that already has an ID (from the launcher or another game) links on its own.
- **CrossCrease friends panel (F3).** The same friends panel as NHL 27, shared by every CrossCrease
  game (`externals/friends-panel`): friends from your CrossCrease ID with the game they are running
  and their name there, friend requests and search, private chat, and Online Versus challenges
  (Casual or Competitive) to friends in NHL 20 on the same version. Notices for new messages,
  requests and challenges can be clicked while the panel is closed. The game links your NHL 20
  account to your CrossCrease ID when the launcher passes a ticket (`CROSSCREASE_ID_TICKET`).
- Sharp overlay text: the runtime's ImGui fonts use FreeType with light hinting (the friends panel
  and the runtime's own overlays), and the friends panel keeps whole-pixel text at its designed
  size or larger.
- Test tools: the pad pipe's `text` command types the whole rest of the line, spaces included.
- The friends panel repository is now `CrossCrease/CrossCreaseNet` (submodule path unchanged).
- F3 opens the friends panel; the emulator settings moved to F2. Saved `global.ini` files with
  the old keys (settings F3, friends F2) are swapped once on start.
- Test tools: the pad pipe also takes keyboard keys, mouse clicks and text (`key`, `mouse`,
  `text`); `tools/control_nhl20.ps1 -KeyboardKeys F3 -Click 640,360 -Type abc`.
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
