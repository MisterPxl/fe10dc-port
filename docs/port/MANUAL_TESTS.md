# Manual tests to run by hand

Items the automated checks cannot cover. Tick an item only after running it, and record the
build, platform, disc revision and result in [RELEASE_CHECKS.md](RELEASE_CHECKS.md). If scripts
will not run (`execution disabled`), use the `.cmd` wrappers or
`powershell -ExecutionPolicy Bypass -File <script>`.

## Phase 1: Windows playthrough

An interactive playthrough has not been done. The oracle and `ppcdiff` sweeps
(GAMEPLAY_VERIFY.md, round 10) compare memory with Dolphin through a bot; they do not replace it.

- [ ] Menus, battle animations, THP movies and audio sync
- [ ] Base conversations, shops, convoy
- [ ] Saves, save transfer, rewind, danger zone
- [ ] Mouse, Xbox, PlayStation and Switch controllers
- [ ] Close the window with the title-bar button during a map
- [x] **Torch on a fog map** (2026-12-19, tester's report: works in the port, same save also opened in Dolphin; no details recorded). `.\tools\windows\test-saves.cmd -Kit Torch`. Chapter 3-P, save slot 2 is the
  base camp. Micaiah carries a Torch and an Unlock staff. Go to the map, use Torch from her
  menu: the lit area grows around the target and the staff loses a use. The oracle compared Torch on this
  chapter once (ORACLE.md, "Other staves"); this checks it by eye. Your own saves are not touched.
- [x] **Unlock** (2026-12-19, tester's report: works in the port; no details recorded, not compared with Dolphin). `.\tools\windows\test-saves.cmd -Kit Unlock`. Chapter 1-3 (id 4), turn 1, a suspended game: the game
  resumes it by itself and opens on the map (seen 2026-12-19, ~35 s after the start); the game then erases the
  suspend, so add `-Reset` to play it again. Allies are at the class cap of every stat (`unlockkit.py --max-allies`). Laura stands at 18,11, next to the door at 18,12 (terrain "Door", endurance 30), and carries
  an Unlock staff (10 uses). Her menu: Staff, Unlock, pick the door. Do it before ending the turn: an enemy fighter
  is next to her and she has 16 hp. Expected: the door becomes plain floor, the staff loses a use, Laura gets EXP.
  A bot run on the same save (2026-12-19, port only, nothing compared with Dolphin) saw the Staff menu list Unlock
  10/10, the door offered as target, the EXP bar (17), and the tile 18,12 read "Plain" afterwards instead of "Door".
  Not seen: the staff uses going 10 to 9, the door animation by eye, a door in the original game. The save is the
  game's own suspend of a bot run (1-2 skipped with the test shortcut that sets gf_complete, so the army is the one
  of the 1-2 save, not a played 1-2); the staff and Laura's tile were put in by `tools/port/bot/unlockkit.py`.
  How it was made (`build\` is ignored, the save is not in the repository): from a save with a 1-2 slot, copy that
  slot to slot 0 (`cheatsave.py IN OUT --src N --dst 0 --layout {} --last`, `{}` being an empty JSON file),
  run the bot with that as `FE10_NAND_TEMPLATE`, `winafter 1`, End turn, wait for chapter 4 and its first player
  phase, then map menu, Suspend, Yes (`tutno 0` first: `tutno 1` answers No to it). Then
  `unlockkit.py NAND\FE10_US.dat build\testsaves\kits\Unlock\FE10_US.dat --at 18 11`.
  (Hard mode has no Battle Save: only Suspend writes a map save.)

## Phase 2: launcher

See the checklist in WINDOWS.md ("Phase 2 launcher validation still required") and
`tools\windows\test-package.ps1`.

- [ ] Packaged build on a clean machine: `tools\windows\test-sandbox.ps1` (Windows Sandbox must be enabled once)
- [ ] First run with Rev 1, then Rev 0
- [ ] Two controllers, Port 1 selection, remap, disconnect and reconnect
- [ ] Profile path with a non-ASCII character: `$env:FE10_USER_DIR = "$env:TEMP\fe10-qa-é"`
- [ ] Cold D3D12 start with and without a descriptor seed
- [ ] macOS: Rev 1, native fullscreen, PNG picker and running icon, signed iCloud sync
