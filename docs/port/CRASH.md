# Crash reports and "Continue" after a memory error (2026-11-22)

Code: `port/rvl-extra/crashreport.cpp` (GitHub issue: `crashissue.cpp`), called from the signal handler `crash()` in
`os_min.cpp` (after `emulateHw`, which still silently handles the known patterns: hardware
registers, raw / sign-extended Wii addresses, the wide area, NULL+4..0xFFFF). On-screen notice:
`crashBadge()` in `mods.cpp`.

## What a player sees

**Fatal crash** (abort, trap, illegal instruction, a fault inside a system library, an
instruction the handler cannot decode, or "Quit" chosen below). The desktop launcher opens
[Session recovery](#desktop-diagnostics) when the game exits. A standalone macOS game shows an
alert with the reason and report folder: **Show Report** reveals it in Finder and
**Report on GitHub** opens a filled-in issue (below). The game
exits with the same exit code as before (128 + signal).

**Bad pointer in game code** (a load/store through an invalid address: an unmapped Wii address
in the window, a 32-bit value used as a host pointer, NULL, ...; or a call through a bad
function pointer): an alert "Radiant Dawn: memory error" with **Continue** / **Quit** /
**Quit and Report** (Quit, then the filled-in GitHub issue).
Continue skips that one instruction: a load gives 0, a store is dropped, the bad call returns 0
to its caller. The same code site is skipped silently afterwards (counted). A red notice at the
bottom says so for 10 s (with the report name and "make a Battle Save in a NEW slot"), then a
small badge "Unstable: N memory errors skipped" stays for the session. Honest limits: skipping
is a guess like Dolphin's "ignore invalid access"; the game can misbehave or crash later, and a
save made afterwards can contain wrong values. More than 64 different sites or 5 million skipped
accesses (a loop over garbage) end the game with a fatal report.

## Report on GitHub

The button opens GitHub's "new issue" form of this repository in the browser, with title and text
filled in from `report.txt`: what happened, code site, the build's commit, system, game state, call
chain and as many of the newest log lines before the crash as fit. The game sends nothing itself; the player adds what
they were doing and submits it (GitHub account needed).

An issue is public, so every line is cut where a file path begins (`<path removed>`), the user name
and the computer name are replaced, and registers, `mem1.bin`, the saves and `settings.ini` stay out.
The address is at most 4,500 characters long (Windows 2,000, its limit for opening addresses), so on
Windows there are fewer log lines. Windows asks with Yes (report) / No (open the folder) / Cancel.

`fe10_host --fe10-crash-issue <report folder>` prints the address without opening it (tests).

## Report folder

`$FE10_USER_DIR/crash_reports/<session start>_<n>/` (default
`~/Library/Application Support/fe10_host/crash_reports/`):

- `report.txt`: reason, code site with `fn_` names, return address, call chain (frame-pointer
  walk from the fault), handler backtrace, registers, frame / chapter id / turn / phase, last
  process callback, skipped faults so far, the last 200 log lines, the player's choice.
- fatal + interactive only: `mem1.bin` (Wii MEM1 0x80000000..0x81800000, 24 MB), `nand/`
  (copy of the saves) and `settings.ini`.

Interactive runs also write the whole log to `$FE10_USER_DIR/last_run.log` (log tee: stderr
goes through a pipe to the terminal, a ring buffer and that file; capped at 64 MB). Windows: the program has no console
window (linked with `-mwindows`); without redirected output `last_run.log` is where its messages are.

## Desktop Diagnostics

Open **Settings → General → Diagnostics** in the RmlUi launcher to read reports in reverse session order or
inspect **Last recorded game log**. Previous and Next page (or Left/Right) move through
the text. **Copy text** copies the open report or log to the clipboard with the same
path redaction as a saved bug report. The viewer itself shows the file unchanged. It reads
the first 256 KiB of a report or the last 256 KiB of a log and labels excerpts.

After a failed launch or session, **Session recovery** offers **Try again** and
**Play once without mods** when the installation is valid. Select **Set up game**
if the launcher cannot validate the installation. **Play once without mods**
starts a child with the no-mods flag. It skips file overlays, replacement textures,
custom pointers and external model motions. Stored mod selections, variants and
priority remain available for the next normal launch. **Reset graphics** asks for
confirmation before saving the defaults for the six `graphics.*` controls.
[Save backups](SAVE_TRANSFER.md#restore-an-automatic-backup) opens the restore list.

**Diagnostics** opens the newest report created during the failed session, or
explains that there was no new report. Unchanged older logs are excluded from
that failure. Standalone runs retain their existing alerts, as does the macOS
Continue/Quit prompt for a recoverable fault.

**Preview bug report** shows build information and redacted excerpts from the
available session log and matching report. When browsing an older report, the
preview excludes unrelated logs. **Save bug report** writes the preview locally to
`<profile>/bug_reports/<unique folder>/bug-report.txt`. Nothing is uploaded.
Only these text sources are read. Save files, disc data, settings and memory
dumps are excluded. The path filter drops text from a path-like token through
the end of its line. This can hide useful details and cannot identify every
personal detail in free text. Inspect the preview before sharing.

On 2026-12-14, a macOS ARM64 Metal preview launched RFEE01 Rev 0 with a scratch profile.
An injected abort at frame 450 exited with code 134. That earlier build reopened on the new
report, and the log viewer showed the crash after paging back from the end. Launcher tests
also cover report ordering, missing new reports, escaped text and the log size limit.

### Automated launcher session test

The graphics CI job runs `fe10_launcher_session` on macOS and Windows. It drives the
launcher RmlUi document with SDL's dummy video driver and launches a fixture process
through the regular Play subprocess path. The fixture returns to the launcher, fails
with a new report, fails with only a log, then exits normally. The test checks restored
window visibility, reloaded settings, report selection, log access and clean exit.
It also covers General, direct startup and bypass, a cancelled and confirmed reset,
one launch without mods, normal retry and the presentation preferences.
It uses only a temporary profile and an empty game folder.

```sh
cmake --build build/ci-gfx --target fe10_launcher_session_tests
ctest --test-dir build/ci-gfx --output-on-failure --no-tests=error -R '^fe10_launcher_session$'
```

No emergency save of the running state: running game code (the suspend-save writer) inside a
fault handler on possibly corrupt state would risk overwriting a good save with a broken one.
After "Continue" the player can make a Battle Save in a new slot themselves.

## Automated runs (bots, tests)

Interactive = none of `FE10_BOT FE10_OFFSCREEN FE10_FAST FE10_HEADLESS FE10_AUTOPRESS
FE10_INPUT_SIM FE10_QUIT_FRAME FE10_VPAD_PRESS FE10_MOUSE_SIM FE10_TOUCH_SIM FE10_STATEDUMP_AT
FE10_SHOT FE10_SET_AT FE10_TEX_FLIP` is set. Otherwise: no alert, no continue, no log tee: the
run stops exactly as before (same stderr output and exit code) and only `report.txt` is written
in addition. Bots must never continue past a caught error.

Switches: `FE10_CRASH_DIALOG=0/1` overrides the interactive check; `FE10_CRASH_CONTINUE=1`
continues without asking (only for testing this file, never in bot runs);
`FE10_CRASH_DIALOG_TIMEOUT=N` closes the alert after N s as if the right-hand button was pressed
(tests); `FE10_CRASH_TEST=FRAME:KIND` (read, write, null, call, abort) provokes one fault at that
frame; `FE10_NO_LOG_TEE=1`; `FE10_NO_CRASH_HANDLER=1` (sanitizer builds) turns all of it off.
The alert is the game binary run again as `fe10_host --fe10-crash-dialog ...`
(CFUserNotification: floats above the game, no permissions needed), started with `setsid` so
it outlives the game and the Terminal window. iOS: reports only, no alert.

## Tests (2026-11-22)

| Test | Result |
|---|---|
| FE10_CRASH_TEST read/null/call/abort, offscreen | report.txt, exit 138/139/138/134 as before |
| same with FE10_CRASH_CONTINUE=1 (read, write, null, call) | skipped, game runs on to FE10_QUIT_FRAME, exit 0 |
| windowed, alert timeout -> Continue (read, write) | game continues, red notice drawn, report has log lines + choice |
| windowed abort | alert, folder with report.txt, mem1.bin, nand/ |
| FE10_FAST windowed bad read | no alert, report, exit 138 |
| no fault, offscreen to frame 3000 vs. unchanged build | shots 1500/2900 byte-identical |
| playtest.py --fast prologue_pp1, new vs. unchanged build | same results (2900 map_menu ~2 % DIFF in both: pre-existing) |

## Windows (2026-12-13)

Same folder and switches, less in it: no "Continue" (every fault that is not emulated is fatal), no `fn_` names in the report
(symbolize the addresses with the unstripped exe of the same build). Exit codes: 139 for a fault, 3 for `abort`.

Until this date an interactive crash left much less than this page says. Fixed, each checked offscreen with `FE10_CRASH_TEST`:

- `mem1.bin` was never written (the code gave up when the window base was 0, which is its normal value on Windows);
- the alert was a message box opened by the game thread, and in an automated test it came back at once. It is the program run again
  now, as on macOS, with `FE10_CRASH_DIALOG_TIMEOUT`; the window was seen on screen by its title;
- `abort` wrote no report;
- the log tee did not exist: `last_run.log` and the last 200 log lines of the report. The console of a double-clicked game closes with it;
- a garbage Wii pointer was described as a "missing window base".

The files in the report folder hold local paths (the program, and the disc image in `settings.ini`) and a copy of the saves: look before sharing one ("Report on GitHub" leaves all of that out).
Not checked: the button that opens the folder.
