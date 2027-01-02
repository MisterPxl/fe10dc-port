# Frame interpolation in FE10

See the [team audit](FRAME_INTERPOLATION_AUDIT.md) for the January 2027 findings,
the evidence behind them and the remaining release checks.

The graphics path interpolates between two completed game updates.
It covers cameras, actor poses and weapons, the map cursor, selected weather
and impacts, map battle lighting, moving panels and screen animations.
This trades some latency for known endpoints. Input, AI,
animations, timers, damage, text and the RNG keep their original update rate.
The game still advances on its own VI clock.

### Graphics settings

Open **Settings → Graphics → Frame interpolation** in the launcher or
**F1 → Graphics** during play. Use **Save and return** in the launcher.
The in-game menu saves immediately and shows the active target in the
help text when interpolation is running.

| Choice | Behavior |
| --- | --- |
| Auto (default) | Follow the refresh rate of the display containing the window, up to 240 FPS. |
| Off | Present the original game frames only. |
| 90, 120, 144, 165, 240 | Select a fixed target in FPS. |
| Custom | Show a slider from 90 to 240 FPS in steps of one. The initial value is 120. |

The host rounds the SDL display rate to the nearest integer and caps all
targets to that rate. Below 90 Hz or with no usable display mode it keeps
the original cadence. A 240 FPS preference on a 144 Hz display requests
144 FPS and keeps 240 in the profile. SDL display and mode changes trigger
a fresh check. Actual performance depends on the GPU and scene.

The shared `settings.ini` keys are `[graphics] interpolation` (`auto`, `off`,
a preset number or `custom`) and `interpolation_fps` (the remembered custom
value). Switching modes preserves the slider value. Resetting the graphics
tab restores Auto and 120. With no window, Auto leaves interpolation off.
An explicit preset or custom target still works for offscreen tests.

Changes take effect between frames. A new target invalidates the previous
camera sample and the double-buffered actor poses prepared for the old
cadence. Off also stops Aurora from recording replay offsets. Use a graphics
build with the current [patch 0013](../../port/aurora-patches/0013-view-replay.patch).

### Test overrides

`FE10_INTERPOLATE` overrides the profile for a single process. Unset the
variable to use the menu. The following example starts the macOS host
with a 240 FPS request from the repository root.

```sh
FE10_INTERPOLATE=240 build/ci-gfx/fe10_host orig/RFEE01/files
```

On Windows use `$env:FE10_INTERPOLATE = "240"` before launching the host.
Run `Remove-Item Env:FE10_INTERPOLATE` afterwards to restore menu control.

| FE10_INTERPOLATE | Target | Samples between game updates |
| --- | --- | --- |
| Unset | Saved setting or Auto | Depends on the display and selection |
| 0 | Game rate | None |
| 1 or 120 | 119.88 views/s | 50% |
| 180 | 179.82 views/s | 33⅓%, 66⅔% |
| 240 | 239.76 views/s | 25%, 50%, 75% |
| Other integers from 90 to 240 | Requested Hz, e.g. 144 or 165 | Varying phases, up to four |

Run `bash tools/port/script_checks/interpolation/settings.sh build/qa-fps`
with a fresh directory, a desktop session and an RmlUi build. The check
opens two short windowed sessions with a temporary profile, then checks
live changes and environment overrides offscreen.

On the 120 Hz Mac display a fresh profile selected Auto at 120 Hz. The
windowed F1 menu test switched through Off and the presets to Custom,
saved 121 FPS, then read 121 FPS on a second launch while the renderer
used 120 Hz. Launcher tests cover the choice buttons, slider, profile
round trip, resetting and simulated display rates. Windows x64, physical
high-refresh displays above 120 Hz and moving between monitors still
need hardware validation.

A separate native prologue check changed the target during cursor movement
and Edward's walk, including Off, 90, Custom at 119, 144, 165 and 240.
Both runs seeded the gameplay and weather random streams and synchronized
at frame 30100. The [map check](../../tools/port/script_checks/interpolation/verify.py)
matched all 1,334 values before and after the move against a run with
interpolation disabled. Edward crossed the same tiles on frames 30465,
30474 and 30488. This checks native game state across rate changes.

### Scheduling

The [scheduler](../../port/rvl-extra/interpolation_cadence.hpp) places display
deadlines in the interval after the preceding tick through the current tick.
It uses integer remainders indexed by frame number. This prevents a skipped
draw from shifting all subsequent phases. The three integer multiples of 60
follow the 60000/1001 Hz VI clock. Other rates use their own exact grid.
For example, 144 produces two or three samples per tick. The trace expresses
a phase in quarters, so 2 denotes the midpoint even at fractional rates.

Every original packet still executes once for callbacks, EFB copies and
game readbacks. If a valid replay is available and the last deadline falls
before the original endpoint, Aurora presents the replays and leaves that
endpoint off the display. Without a safe replay it presents the original.
The render worker drops overdue intermediate pictures under load, keeping at
least one presentation per drawn tick. Offscreen checks disable pacing and
preserve every requested readback. The [unit test](../../port/rvl-extra/map_interpolation_tests.cpp)
compares all 151 integer rates over 60,000 ticks each with absolute deadlines.

For a windowed run, set `AURORA_TRACE_PRESENT=1` and redirect stderr to a
log. [present.py](../../tools/port/script_checks/interpolation/present.py)
uses inclusive Aurora packet numbers, for example
`python3 tools/port/script_checks/interpolation/present.py run.log 9400 9599`.
Each line records the game frame of a replay (zero for ordinary packets),
number of intermediate samples, whether the endpoint was due, submitted
sample (zero for the endpoint) and the monotonic nanosecond timestamp from
`after_present`. A zero timestamp means the primary surface never reported
success for that call. Missing intermediate slots count as expired. The
percentiles use adjacent packets with replay work and include the interval
from the last view of one tick to the first of the next. The rate covers
all successful primary presents within the range. These are CPU timings.
The compositor, scanout and input latency require separate measurements.

### Windowed 120 Hz measurement

A real-time Metal run on the M2 Max requested 240 and used 120 as reported by
SDL. The paired run disabled interpolation. Both used the same seeded
falcon knight fixture with local user directories, sound disabled, every
tick drawn and no readbacks or fast forward. `FE10_TRACE_RETRACE=1` logged
the VI clock. Align by the bot's fight marker, 9174 with interpolation
and 9192 without it. Aurora packet IDs led the replay frame by one.

| Window | Successful primary presents | Rate | Median interval | 99th percentile |
| --- | ---: | ---: | ---: | ---: |
| Title, packets 3420–3749 | 660/660 | 119.88/s | 8.23 ms | 9.36 ms |
| Mounted action, 9380–9649 | 540/540 | 119.87/s | 8.36 ms | 9.16 ms |
| Same action without interpolation, 9398–9667 | 270/270 | 59.94/s | — | — |

The 270 packets of interpolated action spanned 269 VI intervals. The longer
9360–9960 window included three native-only packets and 1,199 successful
presents (118.84/s). At the entrance to battle, 189 packets after the fight
marker, the longest pause was 99.09 ms with interpolation and 100.76 ms
without it. A single pair cannot establish the cause. The table excludes
this transition from the action interval. No 240 Hz scanout was measured.

## Coverage checks

Use a fresh output directory for each run. The [scene script](../../tools/port/script_checks/interpolation/coverage.sh)
uses the local disc and a separate user directory. The 240 mode needs
Python with NumPy. Allow about 4 GB for the longer sequences at 768×440.
The script writes `ranges.txt` with the start and length of each capture.

```sh
bash tools/port/script_checks/interpolation/coverage.sh build/check-title title 240
bash tools/port/script_checks/interpolation/coverage.sh build/check-file file 240
bash tools/port/script_checks/interpolation/coverage.sh build/check-mapfight mapfight 240
bash tools/port/script_checks/interpolation/coverage.sh build/check-phase phase 240
bash tools/port/script_checks/interpolation/coverage.sh build/check-walk walk 165
bash tools/port/script_checks/interpolation/coverage.sh build/check-status status 240
bash tools/port/script_checks/interpolation/coverage.sh build/check-options options 240
bash tools/port/script_checks/interpolation/coverage.sh build/check-forge forge 240
bash tools/port/script_checks/interpolation/coverage.sh build/check-weather weather 240
bash tools/port/script_checks/interpolation/coverage.sh build/weather-165 weather 165
bash tools/port/script_checks/interpolation/weather_maps.sh build/weather-maps
```

The `title`, `part`, `prompt`, `mapfight` and `phase` checks use 384×220
captures. At 240 Hz they request control views from the same packet before
effect and panel corrections. `tiles.py --paired` requires a net decrease
in jumps across tiles classified as moving on both sides. A full
`prologue` sweep of frames 15860–29359 uses the same resolution without
controls. Allow 15 GB. Other routes are `pan`, `dialogue` and `tutorial`.
File and story captures use fixed prologue times, which can drift.
Walk, status, options and forge use bot markers.
Forge follows the chapter shortcuts in the E3 check, enters Sell, then goes
through weapon and material selection. It stops before confirming a purchase.

At 240, [tiles.py](../../tools/port/script_checks/interpolation/tiles.py)
compares the previous endpoint, three intermediate images and the current
endpoint. It divides the centred image into 32×18 tiles and sums absolute RGB
differences over the four steps. A moving tile has a total mean change of at
least two byte levels per channel. If one step accounts for over 80% of that
change, it counts as a jump. The table gives the fraction of moving tile
intervals without a jump. It includes cuts and frames without a replay.
This detects concentrated changes. It cannot verify geometry, correct timing
or monitor presentation, and its values cannot be compared directly with
Fullerga's scores.

| Sequence, inclusive frame numbers on the initial route | Earlier prototype | With added coverage |
| --- | ---: | ---: |
| Title 3390–3931 | 34.87% | 96.96% |
| Part I card 6000–6259 | 47.97% | 99.33% |
| Tutorial question backdrop, first ten intervals | 0.03% | 99.89% |
| Terrain brightening and map HUD, 22 intervals | 1.96% | 98.72% |
| Player Phase, 102 intervals | 48.90% | 98.10% |
| File menu 4600–5054 | 0.00% | 94.98% |
| Nevassa pan 15900–16709 | 99.96% | Already covered |
| Dialogue 16890–17234 | 10.03% | 95.40% |
| Tutorial 21500–21919 | 27.10% | 84.83% |
| Cursor and walk 29820–30329 | 99.36% | 99.57% |
| Light duel 9370–10079 | 79.40% | 96.23% |
| Return transition within that duel 9997–10041 | 4.04% | 99.97% |

These are separate development captures on macOS ARM64, Metal, RFEE01 rev 0.
The five new overlay and terrain rows use 384×220 captures. Some runs
shifted by 73 ticks. The tutorial starts at 20229 or 20302, the terrain
window at 26299 or 26372 and the phase banner at 29218 or 29291. Align
by the start of the fade or banner before comparing the same animation.
The earlier prototype already included camera, root motion, battle skinning,
impact effects and menu tracking. The measurements isolate individual
sequences at successive stages of implementation. They are neither an
aggregate game score nor a guarantee for other chapters. In particular,
several hard camera cuts account for much of the remaining change in Light.
The status route reached 89.08% over 299 intervals after handling the first
and last page opacities. Forge navigation reached 93.59% during weapon
selection and 96.58% during material selection. The preceding text-heavy
prompt measured 51.86%. Letter reveals are intentional game events.

On the 13,499-interval sweep, the first build registered 34,988 jumps
across 1,046,420 moving tiles (96.66% distributed). After adding the
screen effects, tutorial backdrop, HUD and map lighting, the sweep
registered 17,390 jumps across 1,046,580 moving tiles (98.34% distributed).
The scene cut at 29206 accounts for 576 jumps. Several remaining jumps
coincide with dismissing movement tiles, revealing text or changing a menu.
After the final dialogue adjustment, a rerun recorded 15,921 jumps
across 1,045,247 moving tiles (98.48% distributed). In 13,500 ticks
the recorder accepted 11,647 replay packets, with all 34,941 intermediate
phases matching the 240 schedule. The other ticks include static images,
first draws and cuts. Loading shifted events by 73 ticks between runs, so
the change in the aggregate cannot be assigned solely to dialogue.
These are measurements of one scripted route.

With the cursor palette and weather changes, two captures of the same
13,499 intervals measured 14,882 jumps in 1,046,126 moving tiles (98.58%)
and 15,546 in 1,044,983 (98.51%). The full-screen cut moved from frame
29206 to 29279. The latter run accepted 11,647 of 13,500 packets and
matched all 34,941 extra phases. Retain the range when reporting the result.
A small change between runs can reflect a different part of a transition.

For other rates, [cadence.py](../../tools/port/script_checks/interpolation/cadence.py)
compares every traced phase with the absolute deadline calculation and reads
each intermediate image. A trace confirms replay work. Distinct pixels
separately establish visible change. The offscreen Light run at 144 recorded
350 samples across 146 of 150 ticks (9520–9669), with distinct pictures on
those 146. The 165 walk recorded 1,401 samples across 509 of 510 ticks, with
509 GPU palette and 508 CPU skinning traces. Identical images can occur in
a static area or for offscreen geometry. A first draw has no history.

A repeat on the final build measured 95.75% across 6,797 moving tile
intervals in the file menu. In separate captures of the same range the UI
trace verified 137 samples at 120, 354 at 144 and 465 at 240. The number of
active ticks can change with menu timing.

For a windowed run save the trace as `log` or `game.log` and use
`python3 tools/port/script_checks/interpolation/cadence.py DIR 90 1 4730 --trace-only`.
On the M2 Max the host reached frame 4730 with 4794 retraces, requesting
163 samples on 110 ticks. All 57 UI phases on the 39 ticks with UI traces
matched the 90 Hz schedule. At the time, the other 71 scheduled ticks lacked a per-phase
trace, including fade-only work. The recorder now emits `replay:` after
packet validation, including orthographic-only frames. Per-draw traces
still give separate evidence of pose and UI processing.

## Units and cursor

[The model draw hook](../../src/game/rA_800068A0/fn_80018888.cpp) reads the computed
world matrix after `objectLocalMatrixBuild`. The [unit matrix builder](../../src/game/rE_800E5DE4/fn_800F7890.cpp)
includes movement offsets. The actor starts at +0x28 in each 0x3f0-byte unit record.
[The cursor](../../src/game/rH_80112B48/fn_80133034.cpp) uses actor b and four pairs
of corner actors in its work area. Each corner has its own terrain height.

The host pairs consecutive draws by actor address, mesh and (for units) person slot.
It reuses the first displacement for all material layers of an actor in one frame,
and rejects missing frames, non-finite motion and jumps over 1.1 tiles. The host brackets
moving draws with a FIFO command carrying a transform index. Zero ends the tag.
Both boundaries invalidate the cached uniform. The host samples the previous
and current roots, preserving translation alone on a sharp turn, a singular
matrix or a large scale change. The cursor keeps its terrain-aware translation.
Nine separate palettes cover its centre and the two sets of four corners.
Their local joints can keep moving when the root is stationary. Tracking
only the root concentrated motion in the first quarter even under clear skies.
It converts the correction to eye space before applying camera motion.

On the map, the host also samples the local skeleton. It keeps CPU skinning
history separate from battle actors. For rigid or GPU-skinned draws a FIFO tag
identifies each loaded GX matrix slot. The replay adjusts the copied position
matrix and its inverse-transpose normal transform for each matching slot.
The host resets slot identities when leaving an actor. A missing match leaves
the original palette intact. `FE10_INTERPOLATE_MAP_POSES=0` disables the map
pose path for comparison. No intermediate position is written to the game.

HP bars, cycling status indicators and the shadow texture matrix have their
own draw tags. Range tiles match by grid coordinates and interpolate the
positions and colour of compatible vertices. A change of status icon or
sprite cell remains discrete. The optional replacement sprite translation
and socket attachments need dedicated scene checks.

Run `tools/port/script_checks/interpolation/check.sh build/movement-check` with a fresh
output folder. The script runs the native prologue twice (on and off) and compares
gameplay state with the state oracle. It expects original new-game timings. On macOS
Metal, Edward crossed (10,12), (10,11) and (10,10) at the same game frames in both
runs. The trace recorded 44 moving cursor frames and 36 for Edward. Both RNG states
matched. The full comparison differed on `gamestate.h94` only. The check reports
that field, then repeats the comparison without the [known session-dependent words](SERVICES.md).
All other 1,333 values agreed. A third run with interpolation off reached cursor
control 73 frames later and also differed from the first control in nine map-load
fields of three enemy records (u118, b378, h37a). These remain visible failures
in the script. Check initial state and input timing when reproducing. This is a
native comparison, with no Dolphin reference for this route.

In a separate offscreen run, `FE10_RENDER_EVERY=8 FE10_SHOT_RANGE=29800,480` forced
consecutive rendering during the capture. The 480 pairs included all nine cursor
pieces moving, Edward walking for 36 frames and Micaiah stepping aside for 24.
Frame numbers vary with loading time. The comparison video holds each endpoint
for two display slots on the control side and uses the captured intermediate view
in the second slot on the other side. This tests spatial motion, not display timing.

## 3D battle poses

[fxEntityDrawLayers](../../src/game/rG_800A3D88/fn_800AADBC.cpp) marks the fighter
before [CPU skinning](../../src/game/rA_800068A0/wip/fn_8001CD78.cpp). The host pairs
consecutive samples by actor, mesh, node array and joint count. The
[pose code](../../port/rvl-extra/pose_interpolation.hpp) recovers each local transform
from the joint and parent matrices. It interpolates translation and scale
linearly and interpolates quaternion rotations at the scheduled phase.
Rebuilding the hierarchy before applying the
inverse binds preserves the arc of a child under a rotating parent. The original
[world matrix builder](../../src/game/rA_800068A0/fn_8000DA60.c) defines the node
layout and bind flags. Invalid hierarchies skip interpolation. Singular parents
and ambiguous rotations fall back to the current transform.

The game skins each intermediate palette into private memory first, then runs its
regular pass with the original palette and destination. The scene draws those
double-buffered vertices one tick after preparation. In the River Post trace,
the draw for tick 9570 referenced the previous destination, one buffer length
away from the next write. Aurora records indexed position and normal uploads
and substitutes those slices in a private storage copy for the replay. The
regular command buffer uploads the unmodified arrays. The host also interpolates
the model root, the battle view and gradual symmetric zoom changes under 3%.
[fxWeaponPoseUpdate](../../src/game/rG_800A3D88/fn_800BFA4C.cpp) identifies rigid
weapons by actor, owner and joint. The weapon draw gets the world transform
of the intermediate socket times the inverse current socket, preserving its grip.

Run `tools/port/script_checks/interpolation/battle.sh build/battle-check` with
a fresh output directory and the campaign packer built. The check runs the same
seeded plain-ground fight with and without interpolation and requires both skins,
two socket tags and matching RNG. It prints the oracle differences and verifies
any relocation of the three actor references and the two selected actors.
The known session field `gamestate.h94` varies independently of interpolation.

On macOS ARM64 Metal, a 1280x832 offscreen run with `FE10_RENDER_EVERY=8` and
`FE10_SHOT_RANGE=9370,510` drew the capture range at every tick. Between shots
9527 and 9835, 304 of 308 intervals had a distinct intermediate picture, with
two skin buffers (98 and 84 joints), 14 uploads per replay and hand sockets 51
and 36. The comparison holds each regular shot for two slots on the left. On the
right the second slot uses the replay before the next shot, holding the first
slot if no replay occurred. Both sides use the same timeline because separate
runs can start animations on different frames. A separate control reached the
same bot marker at 10915, HP 26 and 18 and identical RNG. Of 857 values only
`gamestate.h94` differed in this capture pair.

The host now tags the battle HUD, HP gauges, nameplates, damage popups
and experience window. The experience bar scales around its left edge.
Changing digits and hit results still use the current game sample.
Rigid socket rotation
affects projected geometry only, so weapon lighting may still step. This test
leaves independently skinned weapons, morph targets and cinematics
untested. Profile CPU skinning and the GPU storage uploads separately
when evaluating performance.

### Mounted duels

The `rider` and `pegasus` presets of the [duel check](../../tools/port/script_checks/interpolation/battle.sh)
use a sword knight and falcon knight against the same 98-joint sentry.
The generated test map changes two ford squares to banks. Canto retains
the active unit and clears the target. Only these presets require a null
target in both dumps. The foot duel still requires the sentry.

```sh
FE10_RENDER_EVERY=8 FE10_SHOT_RANGE=9400,120 bash tools/port/script_checks/interpolation/battle.sh build/check-rider 240 rider
FE10_RENDER_EVERY=8 FE10_SHOT_RANGE=9400,120 bash tools/port/script_checks/interpolation/battle.sh build/check-pegasus 240 pegasus
```

Both tests traced both skins and both weapon sockets at all three phases
for 118 intervals. The two pairs of state dumps matched 850/851 and
858/859 fields respectively. The difference was `gamestate.h94`. RNG,
selection, animation records and actor links agreed. Longer 9370–9659
captures measured 275 such intervals for the 140-joint rider and 274
for the 212-joint falcon knight. Distributed motion reached 97.75%
of 52,128 and 98.09% of 97,087 moving tile intervals respectively.
The fixtures cover these two mounted classes.

In the windowed pair, ten of 859 raw fields differed. In addition to
`gamestate.h94`, three animation pointers moved. Six addresses across
two units referenced the same relocated model pack. The mounted verifier
checks the 12 members by name, relative offset, length and contents.
Differing words must resolve to the same byte of a member, with the
host and game byte orders considered separately. In this fixture, unit
offset +0x68 points to `skeleton.g`, +0x70 to `body.gs` plus 32 bytes and
+0xe0 to the pack header. Both runs matched the actor positions, animation
identifiers, model names, HP, selected unit, null Canto target and RNG.

## Map information panels

The [terrain process](../../src/game/rF_8017F400/fn_801AD0D0.cpp) moves the
terrain and objective panel over ten updates. Its first float at +0x30 is
the horizontal offset in [statusOverlayDraw](../../src/game/rF_8017F400/fn_801ACD98.cpp),
despite the name `y` in the update routine. The unit card, bottom controls
and countdown use separate opacity values. The unit card follows its owner.

The [host hooks](../../port/include/fe10/panel_replay.h) save the previous
position and opacity per panel. Byte 7 of each queued 2D command carries
the panel tag through sorting. Two batches of corrections cover the delay
between queueing and drawing. The renderer requests intermediate views when
the tagged commands draw, including on an otherwise stationary map. Applying
one translation to each orthographic projection keeps the glyphs, icons and
border together. The replay scales vertex alpha relative to the endpoint.
It leaves input coordinates, menu logic and the original draw data intact.
Use `FE10_INTERPOLATE_PANELS=0` to disable these corrections.

For paired captures use the following commands in a fresh directory.
`FE10_SHOT_PANELS_AB=1` requests the same offscreen control views as
`FE10_SHOT_EFFECTS_AB=1`. Each control keeps the original panel and effect
data, with the same intermediate poses and camera. The check uses the
sword duel after the battle effects have ended.

```sh
FE10_SHOT_PANELS_AB=1 FE10_SHOT_RANGE=10028,32 \
  tools/port/script_checks/interpolation/battle.sh build/panels-240 240 sword
python3 tools/port/script_checks/interpolation/panels.py build/panels-240/1
```

For 120 use `120` in the first command and `--rate 120` in the second.
If the timing changes, pass `--frame N` for the seventh sliding interval
after combat (the seventh consecutive `ui:` frame with nonzero projections).
The [pixel test](../../tools/port/script_checks/interpolation/panels.py)
matches four patches against the endpoint and checks for progressive
changes in the portrait and control strip.

On macOS Metal at 1280×733 the terrain name, icons, objective and border
all gave the same remaining distance in pixels between frames 10043 and
10044. The control jumped from 29 to 0 at the first intermediate picture.
At 120 the distances were 29, 15, 0. At 240 they were 29, 22, 15, 7, 0.
Both native runs and the control had the same RNG and HP. Only the session
field differed among 857 compared values. In a separate prologue capture,
closing Edward's action menu gave all three phases across ten slide-in
intervals (30188–30197). The four patches agreed within one pixel at 30194.

The countdown hook has not been exercised. Abrupt owner changes, missing
draws at the end of a fade, changes to the text itself and clipping can still
step.

## Base, shops and battle preparations

[Menu rows](../../src/game/rK_800CF8BC/fn_800D4528.cpp) and
[shop windows](../../src/game/rI_801DD7D4/fn_801E5448.cpp) bracket their drawing
callbacks on PC. The host matches each queued primitive by menu, widget,
draw role, command type and ordinal within that type. The selected
[preparation arrows](../../src/game/rO_80065D64/fn_8006E278.cpp) have one
identity across rows. The base moves the selected label and its border
horizontally. Shop windows move a pointing hand and highlight independently.
The hand already eases toward the selected item over several game updates.

The host captures the local origin, separate X/Y scales, translation, opacity and
brightness at the end of the command. Each queue batch can use 123 distinct
corrections in addition to the map panel tags. Identical corrections share
a tag. Aurora applies them to copies of orthographic projections and vertex
colors, including frames without a 3D camera. A missing previous sample,
unsupported matrix, large jump or full tag table keeps the current draw.
Changes to stock, prices and text content are discrete. Matching assumes
stable primitive order inside a widget. This is not a general transition
between independent screens. Disable menu and panel corrections together
with `FE10_INTERPOLATE_PANELS=0`.

Run the [native route](../../tools/port/script_checks/interpolation/menus.sh)
with a fresh directory per rate. It reuses the E3 chapter-end shortcuts to
reach C0105, then drives the menus with controller input. The bot command
`shotrange N` captures the next N frames relative to a menu event, so
variable chapter load times do not move the test out of its capture range.
Allow about 8 GB at 240 and 4 GB at 120.

```sh
tools/port/script_checks/interpolation/menus.sh build/menus-240 240
tools/port/script_checks/interpolation/menus.sh build/menus-120 120
```

The [pixel test](../../tools/port/script_checks/interpolation/menus.py) compares
the same recorded commands with and without corrections. On macOS ARM64
Metal with RFEE01 rev 0, the remaining distances to the next tick in 1280×733
captures were as follows. The preparation estimate tracks the median height
of bright arrow pixels. The controls were already at zero in the first extra
view in all four cases.

| Feature | 120, pixels | 240, pixels |
| --- | --- | --- |
| Base Shop label and border | 34, 17, 0 | 34, 25, 17, 8, 0 |
| Armory hand | 23, 11, 0 | 23, 17, 11, 6, 0 |
| Item shop hand on Bargain tab | 23, 12, 0 | 22, 16, 12, 6, 0 |
| Preparations arrow | 53.5, 27, 0 | 52.5, 40.5, 27, 14, 0 |

The brightest red channel in the Reposition label rose from 128 to 255
through 160, 192 and 223 at 240. The checks cover selection changes.
Purchase confirmation, every submenu, sustained scanout and parity with
Dolphin remain unverified.

### Other screen elements

The same [queue tags](../../port/include/fe10/panel_replay.h) cover file slots
and prompts, help windows, tutorial dialogue, portraits, unit information
pages, the combat forecast, options and message history. Portrait identity
includes the face and its texture. Face slices move together while eyes and
mouths change artwork at the game rate. A unit page key includes its page
number to prevent interpolation between unrelated inventories. Uniform
quads can fade down to a zero byte using the previous opacity. Text masks
and vertex gradients retain their original per-vertex shading.

Queued effect models track the owner and actor. World draws use their root
and joint transforms. Screen models match the final rigid position matrix
of each primitive, including animated children. The replay blends the two
screen rows and keeps the original depth. Mirroring, jumps of 192 units or
more and per-vertex matrix indices are excluded. The file selector parks
both parts near (−1000, −1000) when hidden, so these motions are ignored.
The title and part cards animate their color channels. The phase banner
also scrolls a glow over the geometry. Its moving-tile result rose from
82.19% with geometry and tint alone to 98.10% after blending the active
texture matrices. A texture matrix step over 0.125 skips the correction.
Tutorial questions use the previous uniform opacity of the backdrop.
Nameplates, damage highlights and shrinking health bars are tagged
separately so the changing width stays anchored to the left edge.

A lens flare tracks its projected centre after the
game's depth test, without another Z peek. Lens flares and the full
options tree still need dedicated visual coverage.

The `options` route exercises vertical list scrolling in both directions.
Originally the settings shared one list-wide draw ordinal. Crossing a
whole row could send a value sideways by 92 logical units or move a
label 24 units the wrong way. Each entry now gets its own history.
The test measured 12 upward and four downward deltas of eight units
with zero horizontal displacement. Across 679 intervals, distributed
motion was 95.75%. Of 17,817 shared moving tiles, 17,047 lost a jump
and none gained one. This covers scrolling without changing any setting.

At zero opacity `talkWindowDraw` normally omits the bar behind the text.
When the previous bar was at most 64 alpha levels from zero, the host
queues one transparent endpoint, allowing the last fractional interval
to fade. A solid alpha can be restored on a type-3 quad only if all four
corners agree. The prologue closing step at 25189 (25262 on the delayed
route) dropped from 121 jumping tiles out of 123 to five. The bottom
85 rows matched at the aligned endpoints of that fade. Other pixels
varied between runs. Despawns without an endpoint remain discrete.

Full-screen fade tasks supply their own previous opacity even on a camera
cut. The replay changes the two channel alphas on a copied uniform when
the difference is at most 64 byte levels. Larger changes stay instantaneous.
A valid overlay can still move when no perspective camera is available.

### Map battle lighting

The [map battle light task](../../src/game/rK_800CF8BC/fn_800D5B4C.cpp)
assigns the fighting units a separate light group. While it owns that
group, ordinary lit materials on the map are also tracked. The replay
matches the same primitive and pass, rejects a changed light mask and
blends only ambient RGB and the colors of enabled lights. It preserves
light positions, attenuation, integer masks, alpha and TEV registers.
The original packet and game light arrays remain unchanged.

During the prologue attack the light returned in visible steps on
26305–26307. In the 22 intervals around recovery, interpolating the map
battle HUD alone left 1,772 jumps in 2,037 moving tiles. Including the
light change left 26 in 2,036. All three brightest steps then had zero
jumps. This covers the on-map battle task. Other scripted light groups
and fog transitions still need their own checks.

### Weather on the map

The [weather dispatcher](../../src/game/rL_80133EB4/fn_80146BAC.cpp)
creates a different set of draws for each preset. The PC hooks identify
draws without advancing any effect a second time. Creating a weather parent
or changing the kind starts a new generation. This prevents a recycled
emitter address from joining unrelated effects.

* [Snow and light snow](../../src/game/rL_80133EB4/fn_80144CD0.cpp) use
  direct XYZ and RGBA data. Match a pool node by owner, address, generation
  and a held or single-step age. Only newly born points may fade in from
  zero. The engine can prewarm a pool by 60 steps in one update.
* [Blizzard and sandstorm](../../src/game/rL_80133EB4/fn_801445E8.cpp)
  use two layers with independent scroll speeds. The replay takes the
  shorter path over the 128-texel seam. Blizzard also draws snow.
* [Rain](../../src/game/rL_80133EB4/equiv/fn_80145980.cpp) advances
  streak height inside the game draw. The replay offsets the copied
  position matrix only for a continuous fall. A return to the top starts
  a new streak. Two unlit alpha values track scripted changes of intensity.
  Packed splash quads rotate through eight banks. Match the seven survivors,
  fade in fresh drops and keep bank order on a held step.
* [Cloud shadows](../../src/game/rL_80133EB4/fn_8014348C.cpp) use a
  world-space texture projector. Sample its offset once per tick, then
  correct only the two offsets of the matching local texture matrices.
  A uniform patch of the texture can scroll without a visible pixel change.

#### Reproducing the weather checks

Use the three weather commands in [Coverage checks](#coverage-checks).
Allow 6 GB for the 240 run including retries, 2.5 GB at 165 and 7 GB for the six maps.
All files stay under the requested output directories. Both 240 tests
use `FE10_SHOT_WEATHER_AB=1` for paired offscreen replays of each packet.
Only the weather corrections differ. Other effects, camera, poses and
panels are shared. This is separate from `FE10_SHOT_EFFECTS_AB`.

The [prologue route](../../tools/port/script_checks/interpolation/coverage.sh)
uses the game's weather and opacity script functions. Each of 12 presets
has 120 warm-up ticks and 42 captured ticks. The last window captures 70
ticks with two 400 ms heavy rain fades. The route restores clear weather.
For the 240 run, an independent process repeats the bot commands with
interpolation off. The opening tutorial can take another 73 ticks.
The bot waits for host frame 30100 before seeding the effects stream.
The game's own counter can still differ by one tick at the first
checkpoint, before the forced sequence. The rain update uses that
counter modulo four. An early pair opened the same menu at frame 29413
but had game counters 30110 and 30111 in the first dump and later drew
different rain. Check both the menu frame and the starting game tick.
The script retains unmatched runs and retries only the native process
up to twice. If no pair starts together it exits with an error. It never
retries a state or image failure on matched starts.

`rngset` initializes gameplay randomness. The separate `stirset` command
calls `randSeedSet` for the stream consumed by weather and other effects.
`stirlog` reads the game clock and that state without consuming a draw. The final pair
agreed on all 14 checkpoints, the six actor positions and animation
records, selection and all 1,334 extracted values before and after the
sequence. The [state check](../../tools/port/script_checks/interpolation/verify.py)
also follows relocated actor and animation references. Unlike unseeded
session checks, it requires `gamestate.h94` to match.

[weather.py](../../tools/port/script_checks/interpolation/weather.py)
checks phases, matching cloud matrices, streak and splash counts, point
motion, layer wraps and the 48 fade steps. It excludes two history ticks
per window. Within x=20–729, y=100–364 at 768×440, it takes the union of
pixels that differ between the paired views at least once in that window.
Both arms use this fixed mask for every interval, including both endpoints.
It sums absolute RGB change per quarter and divides by total change.
A share of 25% in each quarter would be even. See the [audit table](FRAME_INTERPOLATION_AUDIT.md#5-weather)
for the largest share in each window. Co-located motion still contributes.

The native comparison uses the *entire* crop. Of 574 endpoints, 366
matched exactly on the final run and 374 on an earlier matched pair.
All remaining crops differed by at most two channel levels in one pixel.
Outside the crop, differences above two levels were confined
to the unit panel icon at x=284–306, y=72–94. Two interpolation-off runs
also showed this variation. On the final pair, 30 of 574 full frames were identical.
The test allows up to four pixels with at
most two levels of variation in the crop. It makes no claim of full-frame
identity. At 165 Hz, all 1,551 requested samples matched the schedule
on 564 replayed ticks. On 562 ticks all images were distinct.

[weather_maps.sh](../../tools/port/script_checks/interpolation/weather_maps.sh)
builds a temporary C0101 opening with three units on each original map.
It never sets the weather. The original terrain flags select the effect.
For each map, it checks 50 stationary and 98 cursor-movement intervals,
including the settle time. A map name can be supplied as the second
argument. The first cloud cycle gave no visible difference on bmap0102
or bmap0104 despite matching matrices. Capturing 1,630 ticks later gave
visible differences on both. During the pan the camera dominates the
measurement, so only the stationary segment requires a smaller peak share.

The [flag decoder](../../src/game/rL_80133EB4/fn_80138000.cpp) maps the
five-bit environment code to a different weather ID. For example, code 7
selects blizzard (9) and code 9 would select Storm (13). On RFEE01 rev 0,
`tools/formats/mapdata.py` found code 9 in none of the 129 zmap headers
read from map.cmp or map.pak. None of the 60 `ChapterData` weather names
read by `tools/formats/fe10data.py` was Storm. The dispatcher has no case
for decimal 13. Hexadecimal 0x13 is decimal 19, the lamp spark path.
Forcing 0, 3 or 13 produced no tracked weather draws. This evidence
does not exclude separate scripted skies, films or battle backgrounds.

## Battle particles and impact lighting

The weakest Radiant Dawn scene in the supplied report (pp. 6–7) was casting
Light, with 97.4% on the moving-tile test. The report mentions abrupt room
lighting and sliding panels. It does not identify a chapter. The test here
uses the River Post duel on the hall ground, with Nell casting `IID_LIGHT`.
It measures the light change separately from the map panel test above.

The [game hooks](../../port/include/fe10/effect_replay.h) tag complete GX
primitives. Aurora records the vertex and uniform ranges in FIFO order.
The history owns the endpoint bytes and matches consecutive frames by actor,
emitter or material, slot, draw part, layout, pass and occurrence. It resets
on missed replays. A decreasing particle age breaks the match. The replay
writes only its own buffers and never advances the emitter or calls the RNG.

* Points, lines, billboards, spell ribbons and weapon trails interpolate XYZ
  and RGBA8 for compatible direct vertex layouts. UV coordinates stay on the
  current atlas frame. New particles fade in at their first recorded position.
* Tagged material and flash draws interpolate float parameters, preserving
  integer light masks. The yellow glow at impact is a new unlit translucent
  model in pass 3. Its first visible alpha is already about 0.20. The replay
  ramps the two channel alphas from zero on first appearance.
* When a draw disappears there is no geometry left to replay. Despawns,
  changing strip lengths, animated textures and untagged effects can still
  step. The dedicated full-screen flash path was not exercised by Light.
  Set `FE10_INTERPOLATE_EFFECTS=0` to keep camera and skeletal interpolation
  while disabling effect tags.

Run the check in a new directory with the campaign packer built. The second
command checks the first bright frame of the spell. If the timeline shifts,
locate the burst of about 100 new draws in the `effects:` trace in `1/game.log`.

```sh
FE10_SHOT_EFFECTS_AB=1 FE10_RENDER_EVERY=8 FE10_SHOT_RANGE=9625,55 \
  tools/port/script_checks/interpolation/battle.sh build/light-240 240 light
python3 tools/port/script_checks/interpolation/verify.py build/light-240/1 9644
```

In offscreen captures `FE10_SHOT_EFFECTS_AB=1` saves an extra
`control_{q1,mid,q3}_N.ppm` for each requested phase. Both sets use the
same packet, including the same camera shake and poses. The endpoints
are shared. Independent runs showed different camera shake at impact.
The following values are the mean of the captured RGB bytes (0–255) on the
left sixth of the hall, middle 60% vertically, at 1280×733 on macOS Metal.

| Frame 9643 to 9644 | Start | 25% | 50% | 75% | End |
| --- | ---: | ---: | ---: | ---: | ---: |
| Effects at game rate | 9.73 | 25.35 | 25.47 | 25.59 | 25.71 |
| Interpolated effects | 9.73 | 13.68 | 17.66 | 21.67 | 25.71 |

Across frames 9520–9870, 346 of 350 intervals had five distinct pictures
including the endpoints. The four skipped intervals ended at 9530, 9615,
9732 and 9759. All 19 intervals in the separate sword close-up had five
distinct pictures. This counts changed pictures and cannot reproduce the
report's tile score or establish sustained display performance.

Both Light runs reached the final marker at frame 10915 with 22 and 30 HP
and RNG `4417 8e3b 10b3`. The duel check verifies relocated map actor
references and both selected actors. Unit +0xdc is a native pointer to a
big-endian [UnitRef](../../src/game/rE_800E5DE4/mapunit.h). In this duel
the records contain `AID_MIKAYA1` and `AID_BARBARIAN`. The check resolves
the IDs, model strings and four bytes at +8 before accepting a relocation.
The only other difference was the session field `gamestate.h94`.

## Camera and rendering checks

* [The map pass](../../port/rvl-extra/mouse.cpp) already reads the view and projection
  for pointing. [The host](../../port/rvl-extra/gx_aurora.cpp) records a sample per
  drawn game frame. [The camera correction](../../port/rvl-extra/map_interpolation.hpp)
  interpolates relative rotation and camera centres in world space. Missing samples,
  skipped frames, restarts, stalls of 50 ms or more, changes in projection, turns
  above roughly 15 degrees and moves of at least two map units break interpolation.
* Aurora collects perspective uniform offsets during GX recording. For a matching
  frustum it composes the intermediate view change into the projection and replays
  the current frame's geometry before submitting the unmodified command buffer.
  The packet stays alive for both submissions. The regular submission owns game
  readbacks and callbacks. Custom draws, encoder tasks and multiple presentation
  targets disable replay. The render worker spaces presentation calls by the
  selected period with absolute deadlines. It resets after stalls or a frame
  without replays. There is no monitor feedback.
* `FE10_TRACE_INTERPOLATE=1` reports matched perspective uniforms per candidate.
  For consecutive captures set `FE10_SHOT_DIR` to an existing folder and
  `FE10_SHOT_RANGE=16200,200` (start,count). With interpolation on, `mid_N.ppm`
  comes before `shot_N.ppm`. At 240 the order is `q1_N.ppm`, `mid_N.ppm`,
  `q3_N.ppm`, `shot_N.ppm`. At other rates the intermediates are
  `sample1_N.ppm` through at most `sample4_N.ppm`. The unmodified endpoint
  is always `shot_N.ppm`. If replay is skipped the extra captures contain
  the regular view. Only offscreen range capture bypasses the 50 ms wall-clock
  stall check because readback and file writes can exceed the threshold.
  Leave time for asynchronous readback before quitting. Use private captures only.
* Tested on macOS ARM64, M2 Max, Metal, with local game data. With the new-game
  inputs from [the script checks](../../tools/port/script_checks/lib.sh) and confirm
  every 70 frames from 5900 to 14999, the Nevassa pan was visible at frames
  16200–16399. Timing varies by run. The fast offscreen run at 960x624 reached
  frame 16500 and produced 200 pairs at 960x550. VI advanced by 199 retraces over
  those 199 intervals. On each interval, track up to 180 corners in the left part
  of the scene (x 20–539) with pyramidal Lucas-Kanade, keeping successful tracks
  with error below 10 and endpoint motion above 0.6 px. The median across frames
  of the median projected motion fraction was 0.495, with a median distance to the
  halfway point of 0.08 px. This measures a pan in one scene.
* A windowed Metal smoke run reached frame 16360. It logged 90 consecutive
  intermediate views on frames 16231–16320. Under fast forward and repeated
  high-resolution readbacks those 90 frames spanned 132 VI retraces. Do not
  infer sustained 120 Hz or timing parity from this run. Separate control runs
  also varied in start frame and pixel values. No Windows run, Dolphin comparison,
  or measurement of actual scanout or input latency has been made.
* Risk areas include reflections or other passes sharing the same projection,
  persistent render targets, visibility changes and world markers drawn as HUD.
  Unsupported map skeletons keep their current pose while the camera moves.
  [Unit tests](../../port/rvl-extra/map_interpolation_tests.cpp) cover rigid motion,
  joint arcs, inverse binds, cycles, cuts and invalid input. Run `ctest -R fe10_map_interpolation` in the graphics build.

## Background

Source review began on win64 at `f3da5271` with Aurora at `f77492f`. The external reference is
*Frame interpolation in the Fire Emblem PC ports* (29 December 2026), supplied for review.
Its results describe a separate test build.

## What the audit establishes

The timing fix reduced the relative standard deviation of motion steps on a scripted
Radiant Dawn map from 80% to 3% at simulated 144 Hz. It was still 12% at simulated
240 Hz (pp. 4–5). The four Radiant Dawn scenes scored 97.4–99.89% on a separate test of
how change was spread over moving tiles (p. 6). Smooth motion in the wrong direction
could also pass that test. The report lists UI elements still at the original rate,
including shops, and a delay of one update plus rendering time (p. 7).

## What the current port can expose

* **Time.** In [os_rvl.cpp](../../port/rvl-extra/os_rvl.cpp), the recurring VI alarm uses
  `kTimerHz * 1001 / 60000` integer ticks, about 16.6833 ms. At exactly 120 Hz, two
  refreshes per retrace would fall short by one refresh in about 8.35 seconds.
  Timestamp actual game samples and estimate when each picture will be displayed.
  Use the same timeline for original and intermediate pictures. Account for missed
  retraces and reset history on a pause, restart or scene cut.
* **Presentation.** [fe10_gfx_frame](../../port/rvl-extra/gx_aurora.cpp) also advances
  counters and runs host callbacks. Keep it at the game rate. Aurora's local
  `lib/gfx/frame.cpp` unmaps staging memory, moves callbacks and clears the packet
  in `end_frame`. Replaying a retained packet pointer would be unsafe. Capture owned
  render data before recycling, preserve pass dependencies, and run side effects
  only once. Limit queued work and drop intermediate pictures first under load.
* **Shop window.** [sellShopDetailWindowSlideIn](../../src/game/rI_801DD7D4/fn_80200E50.cpp)
  targets x = 216. The open routine supplies x = 300 and sets the duration field to 8.
  [uiSlideTaskCreateModeB and uiSlideStep](../../src/game/rI_801DD7D4/fn_801E41E4.cpp)
  preserve both endpoints, use a denominator of 8 + 1 in this example, then truncate
  the displacement to a signed integer. [easeValue mode 5](../../src/game/rF_8017F400/fn_8017F68C.cpp)
  gives a continuous path of `x(u) = 216 + 84 * (1 - u)^3` for that start and end.
  At half the first step, u = 0.5/9 gives x ≈ 286.76. A linear blend of the first
  two stored positions, 300 and 275, gives 287.5. This calculation illustrates the
  curve. Check the actual start and phase in a trace before using it as a reference.
* **Actors.** [gAnimClockAdvance](../../src/game/rA_800068A0/fn_800081D4.cpp) collects
  events. [gActorPoseUpdate](../../src/game/rA_800068A0/fn_80006CF8.c) can advance
  particles. Calling either for extra pictures risks simulation changes. The battle prototype
  above samples the completed pose without calling either function again.

## 240 Hz combat test

Run the following checks separately in fresh directories. The rate argument
defaults to 120. A 340-tick capture needs about 4.8 GB with the
control. All shots and dumps stay outside the source tree.

```sh
tools/port/script_checks/interpolation/check.sh build/map-240 240
FE10_TRACE_RETRACE=1 tools/port/script_checks/interpolation/battle.sh build/duel-240 240
FE10_RENDER_EVERY=8 FE10_SHOT_RANGE=9515,340 tools/port/script_checks/interpolation/battle.sh build/shots-240 240
```

With the same macOS Metal setup, the 120 and 240 checks without readback
each recorded 613 intervals with both fighter buffers and both rigid weapons
in every requested phase. Both modes and both controls reached the last bot
marker at frame 10915. The final state had 26 and 18 HP and RNG b532 a3ac
fb47. Only `gamestate.h94` differed among 857 compared values in each pair.
In the 240 run, frames 9527 through 9835 spanned 308 VI retraces without
readback, matching the control.

In a separate fast offscreen run at 1280x832, timing the arrival of
`FE10_TRACE_RETRACE` lines on stderr gave 0.786 s for the same 308 updates
with 912 replay traces. This measures host progress with logging, not GPU
completion or display cadence.

On the first 240 map run, the control and test reached the cursor 147 frames
apart. The same nine enemy fields as in the earlier control comparison differed.
The test now pins blinking from the start and compares states before and after
movement. In a repeat, both reached cursor control at frame 29818. All 1,333
values other than the session field agreed at both checkpoints. All 44 cursor
and 36 unit motion intervals had phases 1, 2 and 3. This does not establish
the cause of the earlier map-load differences.

The separate 1280x832 capture covered all 308 combat intervals in that excerpt.
In 304 intervals the two endpoints and three intermediate pictures all had
different pixel data. The other four switched directly to the new shot
(frames 9530, 9555, 9656 and 9777). The trace recorded 14 array uploads per
intermediate view. The side-by-side video uses one capture timeline to keep
the attacks aligned. For each tick, the 60 column holds the last endpoint
for four slots, the 120 column switches to the midpoint after two slots,
and the 240 column uses all three samples. At cuts all columns hold the
old image until the new shot. Playback at 60 fps slows the motion by about
4x, with close-ups slowed by about 16x. The separate full-frame video uses
240000/1001 fps, four times the original 60000/1001 update rate.

Writing four images per tick slowed this capture to 469 VI retraces over
308 intervals. Video timing follows the sequence of rendered frames. Neither
the file nor the offscreen check establishes sustained 240 Hz presentation.
The available panel reports a maximum of 120 Hz. Actual scanout intervals,
missed deadlines, input latency and the Windows path still need testing.

## Verification limits

The native checks at 240 reproduced all three phases across 44 moving
cursor and 36 unit intervals. The two map states each agreed on 1,333 of
1,334 values. Light at 240 agreed on 860 of 861 and sword at 120 on 856 of
857. Only `gamestate.h94` differed in each of those pairs. The RNG states
agreed. A repeat of Light after the weather changes matched 855 of 861 raw
values. In addition to the session field, the three unit actor pointers and
two selection pointers moved. The verifier checked the spacing of the actor
records, the units referenced by both selections and the animation data.
All these checks and the RNG comparison passed.
The walk check prints raw differences before verifying the six actor
slots, their XYZ positions, and the active unit (5 before, 6 after).
In one repeat all six actor addresses and the selection moved together.
A later repeat differed in five animation references and the session
field in both dumps. Each animation ID, model and four bytes of flags
were compared by following the reference. The check rejects a change
of position, selection, animation or RNG even if the addresses match.

Two runs with interpolation off also showed different camera shake around
Light's impact. For pixel checks, compare the same packet with and without
the relevant corrections. At frame 9644 the wall brightness ran through
9.73, 13.68, 17.66, 21.67 and 25.71. The control jumped from 9.73 to
25.35 at the first intermediate and ended at 25.71.

Verify other chapters and console parity separately with the
[gameplay checks](GAMEPLAY_VERIFY.md). Intentional cuts, visibility changes,
atlas swaps, text reveals and removed primitives can still step. The tests
above do not exhaust rare particles, weather in later chapters,
cinematics or other mounted classes.
Measure input-to-visible delay, missed deadlines and displayed intervals on
Windows and on high-refresh hardware, including a GPU-bound scene.
A CPU submission timestamp alone cannot establish visible latency.
