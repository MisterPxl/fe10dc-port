# Desktop release checks

A packaged session must reach the game and return to the same launcher. The
standalone `fe10_launcher` exits on Play. It cannot verify that handoff.
The [Phase 2 checklist](ROADMAP.md#phase-2-release-checklist) remains open.

## 2026-12-14 · M2.7 · macOS

Tested the local working tree based on `adc82402f8d3`, including the uncommitted
launcher changes, on macOS 26.5.1 (25F80), Apple M2 Max, ARM64, Metal. The app
was built with [RFEE01 Rev 0](DISC_REVISIONS.md) and bundled dtk 1.8.3.
SHA-256 of the signed `Contents/MacOS/fe10_host` was
`23b69d98f94072b01380aa546d7267bc7e6688a5864835579bb0be91af07d5cd`.

| Check | Disc used at runtime | Result | Limits |
| --- | --- | --- | --- |
| Local graphics CI commands | None | All five CTest suites passed. The registration check found all five. | Local macOS run. Hosted CI and Windows are unverified. |
| Desktop disc replacement | Rev 0 extract | Accepted a valid folder and rejected invalid data. Rollback and cancellation tests passed. | Folder checks only. No image extraction in this test. |
| App integrity and first start | None | Strict deep signature verification and bundled dtk version check passed. A blank profile opened with **Set up game** focused. | Ad hoc signature. The test stopped the launcher after observing focus. |
| Packaged boot and return | Rev 0 extract | A second fresh profile remembered the folder, entered game main and closed normally. Reopening with direct launch enabled started the game through the launcher. A virtual Xbox pad opened the menu and confirmed return. The child exited with status 42 and the parent focused **Play**. | Folder supplied through `FE10_DISC` on first boot only. Null audio output, preset confirmation page and simulated controls. The test stopped the parent after return. |
| RmlUi layout and Play | Rev 0 extract | A local Metal driver checked Home, General, setup choices and Appearance. Play started the packaged game. Simulated F1 and confirmation restored Play focus in a 760 × 540 window and at 3456 × 2234 fullscreen with custom PNGs and reduced motion. | Instrumented launcher, real game child. Geometry and state checks only. Fullscreen used `SDL_VIDEO_MAC_FULLSCREEN_SPACES=0`. |

For the package checks the app and extracted folder were outside the checkout.
The runtime had a new home, profile, NAND and working directory, a system-only
PATH and a macOS sandbox denying reads from the checkout, Homebrew, `/usr/local`,
Xcode and `/Library/Developer`. This checks runtime dependencies on a development
Mac. A clean-machine Finder run, a real image import on this build, native
Spaces, physical controllers, signed iCloud, Rev 1 and Windows x64 remain open.
The runs establish startup and return only. Gameplay parity requires the
[separate verification procedure](GAMEPLAY_VERIFY.md).

## 2026-12-15 · manual checks · Windows x64

Reported as passing by the tester. Disc image format, controller
models, per-step observations and the build used before the General checks were not recorded.

| Check | Result |
| --- | --- |
| Disc image import, Explorer and save transfer | Passed |
| F1 and return to the launcher, fullscreen | Passed |
| Crash and session recovery | Passed |
| Controllers | Passed |
| Play available while shaders compile | Passed |
| Appearance images, launcher audio and Reduce motion | Passed |
| General: wrong disc, recheck, folders, cache clearing, direct launch and Shift | Passed |

The General settings were checked last, with a package whose `fe10_host.exe` has SHA-256
`443a1d348dc67ea0fd25f7c91dfea9a1971ac11ae8ca8bc28457850667173008`.

Not covered by this report: a machine without development tools, and macOS.

## 2026-12-14 · automated checks · Windows x64

Tested `0f2ff14` plus uncommitted launcher changes on Windows 10.0.26300.10251, Ryzen 7
9800X3D, RX 9070 XT, D3D12, built with LLVM-MinGW from [RFEE01 Rev 1](DISC_REVISIONS.md).
SHA-256 of the packaged `fe10_host.exe` was
`443a1d348dc67ea0fd25f7c91dfea9a1971ac11ae8ca8bc28457850667173008`.
No launcher window was driven by hand. Everything in the
[Windows checklist](WINDOWS.md#phase-2-launcher-validation-still-required) that needs
Explorer, a native dialog or a controller remains open.

| Check | Result | Limits |
| --- | --- | --- |
| Five graphics suites | All passed. | Local run, no hosted CI. |
| Desktop disc replacement | Passed with the Rev 1 extract. | Folder only, no image extraction. |
| Non-ASCII profile path (`é`, ANSI code page) | The five suites passed with an accented temporary folder. The packaged game booted from an accented profile, read a mod named `Épée` and closed normally. | The launcher window was not opened on that profile. The first run failed in `fe10_desktop_tests`: the test mixed UTF-8 and code page paths. Only the test was changed. |
| Descriptor seed on D3D12 | See below. No failed run. | Offscreen 640x480, fast forward, intro loop. Play availability in the launcher was not observed. |

`pipeline_bench.py --backend D3D12 --frame 21000`, values as (ms, queued, created):

| Run | Initialization | Frame 21,000 |
| --- | --- | --- |
| Cold | 853, 0, 0 | 28745, 0, 215 |
| Seeded, 5,537 descriptors | 1109, 5537, 0 | 30016, 0, 5708 |
| Warm | 413, 215, 0 | 26786, 0, 215 |

The seed was drained between frames 6,000 and 9,000, 12 to 17 s after start. The
seeded run still created 171 pipelines during the intro loop, so that seed did not
cover most of these scenes. The cause was not investigated. The default frame 6,600
is too early on Windows: the cold run had created only 2 pipelines.

## 2026-12-14 · review fixes · not yet rebuilt

A code review of the launcher changed the following after the M2.7 run above. None
of it has been built or run on macOS or Windows yet, so the table above does not
cover it. Repeat the five suites and the packaged session before relying on them.

| Change | Checked so far | Still open |
| --- | --- | --- |
| Host-encoded paths for `settings.ini`, the mod catalog and Diagnostics on Windows | Compiles on Linux, where the conversion is the identity. | A Windows profile path with a non-ASCII character. |
| A disc of another revision than the build's is refused, `FE10_ALLOW_REVISION_MISMATCH=1` allows it with a notice | Compiles on Linux for the UI part. | CMake definition, both platforms, a real mixed pair. |
| Replaced and stale extractions are deleted, a closed window stops dtk | The folder sweep and the POSIX process runner passed scratch tests on Linux. | A real image import on macOS, all of it on Windows. |
| **Replace mod** when the ID is already installed | `fe10_mod_install_tests` with the new replacement cases passed on Linux. | The confirmation in the launcher, a locked folder on Windows. |
| **Remove** in Mods, cached conflict scan | The extended `mod_manager` case of `fe10_launcher_tests` passed on Linux with a stand-in for Aurora's filename parser. | The real suite, focus and Back in the launcher. |
| Redacted **Copy text**, slot export over an existing file, quit during a session, font fallbacks and startup alert | Compiles on Linux. | All behavior. |

## Repeat the checks

On a configured graphics build, run the same suites as the shared
[CI workflow](../../.github/workflows/host-objects.yml).

```sh
cmake --build build/ci-gfx --target fe10_launcher fe10_graphics_tests
ctest --test-dir build/ci-gfx -L '^graphics$' --output-on-failure --no-tests=error
```

The desktop, launcher, launcher session, mod install and save manager suites run
without game files. Session tests cover pending audio and direct launch edits,
keyboard focus after leaving each tool, appearance persistence, recovery report
selection and successful or failed one-shot launches. To include real folder
validation, run `build/ci-gfx/fe10_desktop_tests orig/RFEE01` separately.

After [building the Mac app](MAC_APP.md), run either command from the checkout.
Both accept an optional final app path and print the temporary folder to inspect
or remove after testing. Use only disposable saves in that folder.

```sh
tools/macos/test-package.sh
tools/macos/test-package.sh --smoke orig/RFEE01
```

The first command is interactive. The second runs the boot and return check
above using an extracted disc. It writes `first.log` and `return.log`. The
script clears inherited environment variables for the app. It does not impose
the additional filesystem sandbox used for the recorded run.

For release sign-off, copy the package to a machine without development tools
and start from Finder or Explorer in a new OS account. Select the disc through
the picker, configure a controller, install a ZIP mod and verify Play, F1 return,
relaunch and normal quit. Follow the [Mac checks](MAC_APP.md#testing-an-app-build)
or [Windows checklist](WINDOWS.md#phase-2-launcher-validation-still-required).
Keep local paths, saves, game files and binaries out of this log.

Add a dated entry for each build. Include the commit and any local changes,
package or executable hash, OS version, architecture, graphics backend, disc
revision and input format. For each check record the observed result, how inputs
were provided, remaining limitations and any failure that needs a retest.
