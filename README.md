# Majora’s Mask Co-Op ROM Maker

Play with up to three friends on one screen. Each player controls a character, the camera follows the group, and everyone shares progress and supplies.

<p align="center"><a href="docs/party.jpg"><img src="docs/party.jpg" width="640" alt="Zelda, Ruto, Saria and Link in Clock Town"></a><br><em>Zelda, Ruto, Saria and Link in Clock Town. This lineup comes from an earlier character test. The four shots below show the public build.</em></p>

[Build the ROM](#build-from-your-own-backup) · [Set up controllers](#play) · [Screenshots](#screenshots)

## Controls

![N64 controls for joining, switching characters, jumping and regrouping](docs/controls.svg)

Press **Start** on an extra controller to join or leave. Use **D-pad left or right** to choose a free character. Each character can be selected by only one player at a time.

Tap **A** to jump and tap it again in the air for a second jump. To bring the group back to you, hold **Z + C-left + D-pad down** together.

## Screenshots

Select a screenshot to open it at full size.

<table>
<tr>
<td width="50%" valign="top"><a href="docs/clock-town.jpg"><img src="docs/clock-town.jpg" width="100%" alt="The group in Clock Town just before the pause menu opens."></a><br>The group in Clock Town just before the pause menu opens.</td>
<td width="50%" valign="top"><a href="docs/items.jpg"><img src="docs/items.jpg" width="100%" alt="Player one opens the shared inventory. Look for the green P1 badge."></a><br>Player one opens the shared inventory. Look for the green P1 badge.</td>
</tr>
<tr>
<td width="50%" valign="top"><a href="docs/guest-jump.jpg"><img src="docs/guest-jump.jpg" width="100%" alt="Saria takes off beside the rest of the party."></a><br>Saria takes off beside the rest of the party.</td>
<td width="50%" valign="top"><a href="docs/double-jump.jpg"><img src="docs/double-jump.jpg" width="100%" alt="Link rises above the group after a second tap of A."></a><br>Link rises above the group after a second tap of A.</td>
</tr>
</table>

## Build from your own backup

Use **Majora’s Mask US**, big-endian .z64, MD5 `2a0a8acb61538235bc1094d297fb6556`. Check the digest of the uncompressed file. Other revisions use different memory addresses.

Tested on Linux with Python 3, GNU Make, Clang 18 and GNU MIPS binutils. From the repository root run

```sh
sudo apt install python3 make clang binutils-mips-linux-gnu
python3 run.py /path/to/backup.z64 Party.z64
```

Choose a fresh output filename. The build runs in a temporary directory and refuses to overwrite an existing output. Keep Python assertions enabled for revision and address checks.

By default guests use the native player model. To display Saria, Ruto and Zelda, append `--cast /path/to/ocarina-us-1.2.z64` to the build command. That optional backup must have MD5 `57a9719ad547c516342e1a15d5c28c3d`. The main player hooks are in coop.c.

## Play

Enable 8 MB of RDRAM (Expansion Pak) and configure a controller per player. Load a save with player one, enter normal gameplay and join using the extra controllers. Some actions, transitions and cutscenes restrict jumping or joining.

Use a separate save directory and keep a backup of your saves. This is a work in progress. The emulator smoke test covered joining and double-jumping with a second player. Four-player progression and hardware compatibility need further testing.

## Source and assets

The repository contains patch code, rig mapping data and build tools. models.py reconstructs guest data locally and draws numeric player badges. No game, save, prebuilt patch image or emulator is included. Please keep ROMs and extracted assets out of issues and pull requests. This is an unofficial fan project.
