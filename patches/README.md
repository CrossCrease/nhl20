# NHL 20 patches

Game patches for **NHL 20 1.00 and 1.20** (CUSA15447, AppVer `01.00` and `01.20`, `eboot.bin`). Every
file has one `Metadata` block per game version, and the runtime applies the block whose version and
file name match the running game. NHL 17 also has a `01.00`, so only NHL 20 files belong here and
NHL 17's patches must never be copied in.

An update moves code and data, so no address may be reused for another version. A game version without
a block gets no patch. When adding a version, compare the original bytes at every address with those of
1.00, and check numbers inside a patch value too: a stack offset or a line number can change while the
code around it looks the same.

Addresses are the ELF virtual address + `0x400000` (where the runtime loads `eboot.bin`).

## `nhl20-hut-coop-end.xml` — the end of a HUT Challenge with a friend (always on)

Files named `nhl20-*.xml` in this folder are applied at every start and are part of the player package.

After a HUT Challenge played online with a friend, the invited player got an empty page and had to close the
game. The game's own script (`features/gameplay/vvms/postgame/hutendofgamehub.lua`) asks for the challenge
picked in the HUT Challenges menu, and a player who joined by invitation has not picked one. The patch leaves
out the first tab for that player and shows the others.

It is a `chunkzip_text` patch: it replaces text of the same length in one record of the player's own
`databigs/boot.big` while the game reads it. The script is the same in 1.00 (record `0xc93b60`) and 1.20
(record `0xcb1e30`). The corrected text has to compress into the space of the old one, which is why one
developer comment is emptied. If a line no longer fits a game file, the log says "File patch ..." and the game
runs with its own script.

## `nhl20-world-of-chel-classes.xml` — player classes of the update (1.20 only, always on)

The game keeps a copy of its World of CHEL class file (`onlineplayerclass.brk`) in the saved profile and reads the file of
the installed game only while the profile has none. A profile that began on 1.00 so keeps the 1.00 classes after the update,
and a player with a new 1.20 profile has the 1.20 classes. Both in one match end it in its first second, because each game
computes the match itself. With this patch (one byte) the game always takes the way for a profile without a copy: it
reads its own installed file, checks it and stores it in the profile. The patch and the runtime hold nothing of that file.

Loadouts, traits and progress are stored next to the class file and stay. Everybody who plays World of CHEL on
1.20 should have this patch; a player without it keeps the old classes and can only play with others who have them.
The number of the class file changes with it, from 1991313407 to 2201577729.
There is no block for 1.00. Evidence: `devlog.md`, "World of CHEL classes of the update".

## `nhl20-pro-am.xml` — Pro-Am starts and ends (1.20 only, always on)

A Pro-Am match stopped with "Game configuration failed". While it sets up the match, the game asks which beginner hints to show
for the game type, with the names `RESORT_PROAM` and `RESORT_PROAM_SOLO`. The place that answers knows them only as
`ONLINE_RESORT_PROAM` and `ONLINE_RESORT_PROAM_SOLO`, answers with an error, and the setup stops. The patch points the two
questions at the names the game knows. The same mismatch is in 1.00 (vaddr `0x21631c` and `0x216325`), which has no block because it
was not tried there. Evidence: `devlog.md`, "Pro-Am starts".

After the match the screen stayed black. At the end of a match the game asks whether it is a network game and only then ends the
online match. Its list of network game types lacks the one of Pro-Am alone, so the match never counted as finished. The patch leaves
the question out and looks for the online match itself. Offline games have none and end as before.
Evidence: `devlog.md`, "Pro-Am ends".

## `resolution/` — render resolution option

NHL 20 draws its game scene at **1600x900** on a base PS4 and scales it to a **1920x1080** picture.
That is the launcher's **900p** choice and needs no patch. The start program adds one of these files
when the player picks another size (`crosscrease-nhl20 play -Resolution <choice>`,
`tools/run_nhl20_game.ps1 -Resolution <choice>`):

| File | Scene | Picture |
|---|---|---|
| `nhl20-resolution-720p.xml` | 1280x720 | 1920x1080 |
| `nhl20-resolution-1080p.xml` | 1920x1080 | 1920x1080 |
| `nhl20-resolution-1440p.xml` | 2560x1440 | 2560x1440 |

What each file changes (1.00 addresses; renderer setup around vaddr `0x2a26f13`):

- the base-PS4 size table at vaddr `0x4b23180` (`1600,900,1600,900`), which the renderer copies into the
  scene width and height and the target-size lanes (the Pro table next to it, `0x4b23190`, is unused here);
- the second scene target size at vaddr `0x4b23230` (`1600,900`);
- the `movabs rax,0x38400000640` immediate at vaddr `0x2a2aae9` (stored to `[r14+0x100]`);
- 1440p only: the picture size immediates `mov esi,0x780` (`0x2a26f20`), `mov edx,0x438` (`0x2a26f25`)
  and `mov dword [r13+0x58],0x780` (`0x2a26f63`), so the picture is not smaller than the scene.

The same places in 1.20 (the code around them is identical): size table `0x4b63b50`, second scene
target `0x4b63c00`, `movabs` `0x2a52929`, picture size `0x2a4ed60`, `0x2a4ed65` and `0x2a4eda3`.

Checked on 1.00 on 2026-12-12 with `SHADPS4_LOG_RENDER_TARGETS=1` (the runtime logs every new render
target size): with each patch every scene target has the chosen size, and a CPU-vs-CPU Play Now match
showed a correct picture and HUD at 60 FPS. Details in `devlog.md`, "Resolution options".

There is no frame-rate patch: at a 120 Hz display NHL 20's game clock runs at about half speed, so the
frame rate stays 60 (devlog, "Frame rate 120").

## `test/` — developer test patches (never shipped)

Release packages take only `patches\nhl20-*.xml` and `patches\resolution\`, so nothing in `test\`
reaches players.

| File | Added by | Effect |
|---|---|---|
| `nhl20-test-computer-plays.xml` | `tools\online_test.ps1` (default, off with `-NoComputerPlays`); `-ComputerPlays` on `run_nhl20_online.ps1` and `run_nhl20_game.ps1` | The computer plays every skater, also the ones a player would control. |

`nhl20-test-computer-plays.xml` turns the function that gives a controller a skater (vaddr `0x756150`, in 1.20 `0x7604a0`,
arguments: controller record, player) into `xor eax,eax; ret`. No controller ever gets a skater, so
every skater stays with the computer. Menus, the pause menu and the screens between periods still
take the pad. In an online game both players must use it: each game computes the match itself, and
the two must compute the same one.

Checked on 1.00 on 2026-12-26 with two local clients in Threes Online; details in `devlog.md`,
"Computer-played test games".
