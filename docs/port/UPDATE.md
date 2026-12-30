# Updates from the mod menu

Mod menu, page **Updates**. The game goes online only when the player presses "Check for Updates"
or "Install Version X", or has switched on "Check at Start" (settings.ini `updates.auto`, off by
default). The requests go to GitHub (`api.github.com`, `github.com`) and carry the user agent
`ferd-updater`, nothing about the player.

| Part | Where |
|---|---|
| version of this build | `port/version.txt`, compiled into fe10_host (`fe10_host --fe10-version` prints it), Finder version of the Mac app |
| asking, download, checks, unpacking | `tools/mods/app_update.py`, run with the Python of the package |
| page, swap, restart, way back | `port/rvl-extra/update.cpp` |

## Course of an update

1. **Check**: the highest release above the installed version that is no draft or prerelease and
   has this system's file with a SHA-256 from GitHub. While the files of a release are still being
   uploaded it is not offered to that system. The page shows the notes of every version in between.
2. **Install**: the file goes to `.ferd-update` in the game's folder. Size and SHA-256 must be the
   ones GitHub states. It is unpacked (`new/`) and the new program is started once with
   `--fe10-version`: it must run on this computer (a too old glibc shows here) and be that version.
   Until then nothing of the installed game was touched.
   There is no Cancel, and a second press does nothing. A download that gets less than 1000 bytes per
   second for 30 seconds gives up with a message; closing the game ends it and removes the files.
3. **Swap**: the entries of `new/` replace those in the game's folder, which go to `old/`. Linux:
   the AppImage (it keeps its file name). Mac: the .app. Windows: what lies next to fe10_host.exe,
   the program last. "Radiant Dawn Data" and files the package does not hold stay as they are;
   saves and the Mac's settings lie elsewhere anyway. Then the game restarts, at once when the
   player waited on the page, else with "Restart Now".
   A program that can be started lies in the folder all the time (`swapEntry`): on Linux the new
   AppImage is renamed over the old one, which has a second name in `old/` before; on the Mac the two
   bundles change place in one step (`RENAME_SWAP`). Windows cannot replace a running program, so
   both files of every pair are opened for renaming first (`Grip`). If one of them is held by another
   program for 4 seconds, nothing is touched and the page says so. Once they are open, no other
   program can keep them from being renamed, and the two renames follow each other directly; only a
   power cut or a killed game in between could still leave the folder without the program or a DLL.
   Files that are the same in both versions (most DLLs) are therefore not swapped at all. A folder
   (`modbuilder`) can still be held through a file in it. If it cannot be put back at once, the
   running game tries again every 2 seconds, when it is closed and at its next start.
   A game killed while `modbuilder` was away finds it in `old/` at its next start and puts it back.
   The restart is an `execv`, which resets signal handlers: SIGUSR2 (the timer thread's preemption) is
   ignored across it, or a late one ends the new program before its `main` (savetransfer.cpp `restart`). An AppImage
   starts the new file, not its own mounted program.
4. **First start**: after 600 game frames the new version counts as started and `.ferd-update` is
   removed. If it crashed before that, its next start puts the old version back and starts it, and
   the page and the file menu say so. Closing the window early is not a failure.
   `<user dir>/update-state.ini` holds this between the starts.

If the game cannot write to its folder (or is started from the .dmg, or from Downloads without
being moved: macOS then runs it from a read-only place), the page offers the download page instead.
A package with the player's own game or mods inside is never replaced: the release would drop them.
While the mod builder runs, Install and Restart Now wait: its scripts lie in the package.

## Rules for a release

* Raise `port/version.txt` before building; the tag is `v` + that number. A package whose program
  says another number is refused by every installed game.
* File names stay as they are (`ASSETS` in app_update.py), and each package keeps its layout.
* A file replaced under the same tag is not noticed by those who have that version already: make a
  new version instead.
* Notes: the menu shows the release text up to "The native Radiant Dawn port" or "**No
  game data included" (or a line `<!-- end of changes -->`), without tables and formatting, ASCII only.
* A mod whose built files changed gets a new version, see [MODS.md](MODS.md) "Versions of the built
  mods". Only then is the player told to rebuild it.

## Tests

`FE10_UPDATE_API=http://127.0.0.1:PORT` takes a server on this computer in place of GitHub (other
hosts are refused), `FE10_UPDATE_AUTO=check,install` presses the entries, `FE10_UPDATE_CRASH=1` lets
a new version die in its first start. Results: see the pull request that added this page.
