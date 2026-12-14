# iOS / iPadOS build

Branch `ios-port` (worktree `fe10-ios`): `port-plan` plus `mod-layer`, and on top the iOS
target of `fe10_host` with Aurora (Metal) and the host sound engine (CoreAudio RemoteIO), and
the touch overlay as the first port-side source of the shared input mapping (INPUT.md).

Status (2026-11-15): runs in the iOS Simulator (iPhone Air, iOS 27.0): strap screens, title,
New file → save created → File Menu, with sound, 4:3 pillarboxed, touch overlay working
(+ on the title, 2 confirms, d-pad moves the menu cursor). The device build compiles and links;
it has not run on hardware yet (needs signing, see below).

Status (2026-11-19, port-plan e3f3f404): rebuilt without changes (0 errors). iPhone Air
(iOS 27.0): intro movie, title, new file, New Game, slot select by touch; the prologue battle
save resumes onto the map with HD portraits, sharp font and map HP bars. iPad Pro 11-inch (M5):
the same map; the simulator keeps the iPad in portrait although Info.plist allows only
landscape (iPadOS ignores UIRequiresFullScreen now), so the 16:9 picture sits in a band in the
middle and the touch buttons overlap it; a portrait layout (buttons below the picture) is open.

HD pack and saves in the simulator: the app cannot follow symlinks into the Mac's folders, so
clone the packs into the app's own user folder (`cp -cRL`, APFS clone, no space):
`$(simctl get_app_container DEV local.fe10.host data)/Library/Application Support/fe10_host/mods/`
(hd-textures, sharp-font); a save template goes into `.../fe10_host/nand/title/00010000/52464545/data/`.
`simctl install` (also in ios_run.sh) moves the data container to a new path, so look the path
up after installing and start with `simctl launch` (SIMCTL_CHILD_* for the environment).
Resume presses for the prologue_pp1 save on the iPhone Air:
`FE10_TOUCH_SIM="830:0.9125,0.08:10;1230:0.9125,0.08:10;1600:0.947,0.69:10;2000:0.947,0.69:10"`.

## Build and run (simulator)

    tools/ios/ios_build.sh            # -> build/port-ios-sim/fe10_host.app
    tools/ios/ios_run.sh [DEVICE] [-- ENV=VALUE ...]

`ios_build.sh` needs `build/RFEE01/asm` (clone it from a worktree with an MWCC build, as for
`host_build.sh`) and, next to the worktrees, `deps/aurora` and `deps/ios` (below). It reuses the
Mac build's small FetchContent sources (fmt, imgui, json, tracy, xxhash) and builds SDL3,
abseil, libpng, zstd and freetype from source for iOS (downloaded once into the build dir).
Homebrew is ignored on purpose (`CMAKE_IGNORE_PREFIX_PATH`): its packages are macOS builds.

`ios_run.sh` installs the app, APFS-clones `orig/RFEE01/{files,sys}` into the app container's
`Documents/` (simulator apps cannot read `~/Documents` on the Mac; a clone costs no space) and
launches it; game output goes to `build/port-ios-sim/run.log`. Default device: the booted one,
else "iPhone Air". Screenshots: `simctl io <udid> screenshot x.png`.

It calls CoreSimulator's own `simctl` (`/Library/Developer/PrivateFrameworks/CoreSimulator.
framework/Versions/A/Resources/bin/simctl`): this Mac's CoreSimulator (1174.9.2) is older than
Xcode 27.2 expects (1174.21), so `xcrun simctl` first runs `xcodebuild -runFirstLaunch`, which
waits for an admin password and hangs in scripts. Running `sudo xcodebuild -runFirstLaunch`
once in a terminal fixes that for good.

Test switches (environment, after `--`): everything the Mac build knows (`FE10_AUTOPRESS`,
`FE10_TRACE_PAD`, ...) plus `FE10_TOUCH_SIM="F:X,Y[:N];..."`: from frame F a simulated finger
rests at the normalised window position X,Y for N frames. The run above:
`FE10_TOUCH_SIM="3050:0.9125,0.08:20;3450:0.947,0.69:20;3900:0.947,0.69:20;4300:0.106,0.80:15"`
(+, 2, 2, d-pad down on the iPhone Air's 2.17:1 screen).

## What changed for iOS

| Where | What |
|---|---|
| `port/CMakeLists.txt` | `if(IOS)`: app bundle (`port/ios/Info.plist.in`: landscape only, iPhone + iPad, Files-app sharing for `Documents/`), UIKit/AVFAudio, `FE10_IOS` define, Threads before Aurora (Dawn's package links it), SDL headers for `host_main.cpp`, SDL in host_link's `--extern-libs`; option `FE10_WIN_BASE` |
| `host_main.cpp` | `SDL_main.h` on iOS (SDL starts `main` from `UIApplicationMain`; it never returns, the main thread pumps events as on the Mac); files root `$FE10_FILES`, else `~/Documents/files` |
| `os_min.cpp` | iOS SDK has no `mach_vm.h`: `vm_remap` (same call, 64-bit `vm_address_t`) |
| `gx_aurora.cpp` | `AuroraSetViewportPolicy(AURORA_VIEWPORT_FIT)` on iOS (pillarbox instead of stretching 4:3 over 19.5:9); touch events, touch frame hook, port buttons ORed into KPAD channel 0, `WPADProbe` reports a remote while the overlay is active |
| `host_link.py`, `gen_data.py` | marker objects built for the target (`FE10_MARKER_CFLAGS`), system symbols from `$SDKROOT`, window base from `$FE10_WIN_BASE` |
| `tools/ios/macho_sim.py` | retags Mach-O members of a static library from iOS device to iOS Simulator in place (Encounter's Dawn releases have `dawn-ios-arm64` for devices only; the arm64 code is identical) |

Dependencies in `deps/ios` (never committed): `dawn-dl` = `dawn-ios-arm64.tar.gz` of the Dawn
release Aurora pins (v20260807.225922, 5 MB), `dawn-sim` = copy of it with
`python3 -I tools/ios/macho_sim.py dawn-sim/lib/libwebgpu_dawn.a`.

Nothing changes for the Mac build: every iOS path is behind `IOS` / `FE10_IOS`, and
`FE10_WIN_BASE` defaults to the old address.

## Touch (port/rvl-extra/touch.cpp, port/include/fe10/input.h)

`fe10/input.h` is step 1 of INPUT.md: the shared action set is the core-button mask of a
sideways Wii Remote; every port source ORs into channel 0 in `fe10_KPADRead`, so controllers and
keyboard (through Aurora) and touch can be used at the same time. The touch overlay is a virtual
sideways remote drawn with Dear ImGui on top of the game (and on the pillarbox bars):

- d-pad bottom left (8-way, a finger can slide between directions), `2` (big, confirm), `1`
  (cancel), `A`, `B` bottom right, `-` top left, `+` and the menu button top right. The menu
  button opens the mod menu (mods.cpp, `fe10_mods_menu_toggle`); while it is open, touches go
  to ImGui as a touch-screen mouse and the game gets no touch buttons.
- free screen space: drag = hold the d-pad direction of the drag (map cursor), two-finger tap = 1.
- sideways orientation: screen up = remote RIGHT, screen left = remote UP (verified: d-pad down
  moves the File Menu cursor down).
- settings.ini `[touch]`: `overlay = auto|on|off` (auto: on iOS always, on the Mac from the first
  touch event), `opacity = 0..100` (35), `dpad = sideways|upright`.

Layout positions are in window heights (left column from the left edge, right column from the
right edge), so the controls keep their size on iPhone and iPad. Next steps from INPUT.md: tap
on a map tile = move the cursor there + confirm and pinch zoom (need the map camera hook),
layout editing in the mod menu, hiding the overlay while a controller is connected.

## Real devices

Two things differ from the simulator:

1. **Game window address.** The Mac/simulator window sits at `0x5000'0000'0000`, far above what
   an iOS process may map (its address space ends at a few tens of GB). The window base is now
   a build option (`-DFE10_WIN_BASE`, `ios_build.sh --win-base`); device builds default to
   `0x8'0000'0000` (32 GB). The generated data are absolute symbols at base + Wii address, so the
   base is fixed at link time. Verified in the simulator: the same run with
   `--win-base 0x800000000` behaves identically. Reserving 4 GB of address space on a device
   needs the `extended-virtual-addressing` entitlement (`port/ios/fe10.entitlements`, together
   with `increased-memory-limit`); without it the reservation may fail and the app exits with
   "cannot reserve the game window".
2. **Signing.** `tools/ios/ios_build.sh --device` builds `build/port-ios/fe10_host.app`
   (unsigned). To install it: an Apple developer team (paid account for the two entitlements),
   an App ID matching the bundle id (`-DFE10_IOS_BUNDLE_ID=...`, default `local.fe10.host`),
   then `codesign -s "Apple Development: ..." --entitlements port/ios/fe10.entitlements` with an
   embedded provisioning profile, and `xcrun devicectl device install app`. Not done yet: needs
   your team id and a connected iPhone.

### iCloud save sync

`port/rvl-extra/cloud.cpp` mirrors the NAND save files to `<iCloud container>/Documents/Saves`
(iOS: `URLForUbiquityContainerIdentifier`, `cloud_apple.mm`; Mac: the same container under
`~/Library/Mobile Documents/iCloud~...`). Info.plist publishes the container as the iCloud Drive
folder "Radiant Dawn". What the app needs on top of the device signing above:

1. Apple Developer > Identifiers: an explicit App ID for the bundle id with the **iCloud**
   capability (CloudKit not needed, "iCloud Documents" only), and an iCloud container, e.g.
   `iCloud.<bundle id>`, assigned to it.
2. Build with `-DFE10_IOS_BUNDLE_ID=<bundle id> -DFE10_ICLOUD_CONTAINER=iCloud.<bundle id>`
   (the Mac build takes the same `FE10_ICLOUD_CONTAINER`, so both use one folder).
3. Sign with `port/ios/fe10-icloud.entitlements` (container id and TEAMID filled in) and a
   provisioning profile that includes iCloud.

Without the entitlement, iCloud sync is unavailable. The iOS setting can be set in `settings.ini` as `[cloud]` with `saves = icloud`.
The simulator can test it when signed into an Apple ID with the same signing.

Game files on a device: copy the extracted disc's `files` and `sys` folders into the app's
folder with the Files app or Finder (the app enables file sharing); the game reads
`Documents/files` and `Documents/sys`. Never ship game data with the app.

Also still open on hardware: memory budget (the window maps host memory 512 MB, MEM1 24 MB,
widened statics 64 MB and MEM2 64 MB read/write, fe10/host.h; only touched pages use RAM),
first-frame shader compilation time (Aurora's pipeline cache), thermal behaviour.
