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

## `nhl20-world-of-chel-goalies.xml` — goalies in World of CHEL (1.20 only)

A player who chooses the goalie in Drop-In sat on the bench. The game builds that line-up twice, for the two visible teams and
for the template teams the players come from, and takes the lines from the first and the players from the second. The two
goalies stand in the other order there, so the backup started, for computer sides too. With this patch the first build
gives the two goalies the other place. A club game has one build and keeps the game's own order. The changed function
builds World of CHEL line-ups only; Versus, HUT and the offline modes have another one. It is always on
(`patches\nhl20-*.xml` are part of every package and start).

**Every player of a match needs it**, also when nobody is a goalie, because each game computes the match itself. So it is
for 1.20 only: the released runtimes for 1.00 (up to 0.2.20) do not have it, and with one of them in the match the games
would not agree. It has to be in the first runtime that players get for 1.20. Seen in the game on
1.20: 3-on-3 and 6-on-6 Drop-In, and a 3-on-3 club match. Online Versus, HUT and Online Shootout play as before with it.
Evidence: `devlog.md`, "The goalie patch in club games" and "Goalies in World of CHEL".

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
