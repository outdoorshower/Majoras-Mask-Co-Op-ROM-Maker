# Majora’s Mask Co-Op ROM Maker

Experimental local co-op for one to four players on a shared N64 screen. Players share the camera, game progression and inventory. The patch adds teammate carrying, double jumps, character selection with duplicate prevention and supply refills.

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

Enable 8 MB of RDRAM (Expansion Pak) and configure a controller per player. Load a save with player one, enter normal gameplay and press Start on each extra controller to join or leave. D-pad left and right cycle available identities. Press A to jump and tap A again in midair to double-jump. Some actions, transitions and cutscenes restrict jumping or joining.

Use a separate save directory and keep a backup of your saves. This is a work in progress. The emulator smoke test covered joining and double-jumping with a second player. Four-player progression and hardware compatibility need further testing.

## Source and assets

The repository contains patch code, rig mapping data and build tools. models.py reconstructs guest data locally and draws numeric player badges. No game, save, prebuilt patch image or emulator is included. Please keep ROMs and extracted assets out of issues and pull requests. This is an unofficial fan project.
