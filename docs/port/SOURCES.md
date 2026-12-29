# Where each part comes from

State on 2026-12-29. "Next" is a proposal, not a decision.

| Short name | Project | What it is |
|---|---|---|
| **Ours** | MisterPxl/fe10dc-port | This repository |
| **Cenzo port** | [Cenzo239/fe10dc-port](https://github.com/Cenzo239/fe10dc-port) | The port this one is forked from. Active: 57 commits on 26 and 27 December |
| **Cenzo decomp** | [Cenzo239/radiant-dawn-decomp](https://github.com/Cenzo239/radiant-dawn-decomp) | Radiant Dawn, USA. All functions match, about 96 % of the data |
| **PtD decomp** | Path to Dawn, archive of 2026-12-23 | Radiant Dawn, Europe and USA. All code and data from source, with names. CC0 |
| **PtD port** | Path to Dawn, Windows test 22c | Seen as a program and its documents only. We do not have its source |

## The base

| Aspect | Today | Next |
|---|---|---|
| Game code (`src/game`) | Cenzo decomp, adapted to 64-bit by Cenzo port and us | Keep our files. Replace drafts (`wip/`, `equiv/`) by matched code one at a time |
| Function and data names | `fn_XXXXXXXX` | **PtD decomp**: names for 9,223 functions and about 3,000 data symbols, matched by address |
| Structures, script commands | Our `docs/formats/` | Add field names and command descriptions from **PtD decomp** |
| Bugs of the original game | Found one by one | List in **PtD decomp** (`port_hazards.md`). Two sites to fix here: a 19th skill, a class without another form |
| European disc | Not supported | **PtD decomp** has the differences between the two versions |
| Fixes of the port | Cenzo port, up to 0.5.0. 0.6.0 is merged on the branch `merge/upstream-v0.6.0` | Bring that branch in, then take the fixes we choose from **Cenzo port** |
| Graphics, window, sound | Aurora, SDL3 | No change |

## What the player sees

| Aspect | Today | Next |
|---|---|---|
| Launcher, disc import, recovery | Ours, on patterns from Dusklight | Keep ours |
| Rewind, checkpoints, speed, HD pack, HD movies | Cenzo port | Keep following Cenzo port |
| Import and export of saves | Cenzo port, launcher side ours | Keep |
| macOS, Linux | Cenzo port | Keep |
| Windows | Ours, now in Cenzo port too | Keep |
| Frames between frames, FXAA, SMAA | None | Idea from PtD port. Start from Dusklight (CC0) |
| Casual, Ironman, reclassing, weapon choice in the forecast, direct movement | None | Idea from PtD port, to write in the engine |
| Randomizer | Two small example mods, ours | Extend them as Luau mods, ideas from PtD port |
| Rom hacks as xdelta patches | None | Idea from PtD port, in the launcher, installed as a mod |
| Android | None | Later. Ask how PtD port does it |

## Modding and editor

| Aspect | Today | Next |
|---|---|---|
| Mod packages, load order, virtual files | Ours | Keep ours |
| Luau scripts and services | Ours, on patterns from Dusklight | Keep ours |
| New skills from a data file | Possible in Luau only | Look at the format of PtD port (`skills.json`) |
| Event scripts to text and back | We read them, and write small patches | Tool in **PtD decomp** (`tools/fe10files/cmb.py`, `cmbc.py`) |
| 3D models to Blender and back | Recipes on models of the disc, ours | Tool in **PtD decomp**. Its edited models were not tried in the game yet |
| Campaigns, Campaign Studio | Ours | Keep ours |
| Comparison with Dolphin | Cenzo port tools, runs on Windows ours | Keep |

## Rules when we take something

- **Rewrite, do not paste, from PtD port.** Its Windows build is 32-bit and ours is 64-bit: structures that hold pointers differ.
- **Ask first for work of other modders.** Its credits name ATMachine/Forerunner (Direct Movement, Weapon Choice in Forecast), klg-tellius
  (Map Randomizer, skill rules) and AbuYousfi (Shoulder Camera, Target to Act, Extended Camera). A permission given to them does not cover us.
- **No game data.** Its package carries patches and models derived from the discs (`res/builtin/`). They stay out of this repository.
- Name the source in the commit and in the credits.

## Not known yet

- The licence of the PtD port source, announced as CC0 but not received.
- Whether its Linux and Android builds are 32-bit too.
- Whether either port was played from start to finish on Windows.
