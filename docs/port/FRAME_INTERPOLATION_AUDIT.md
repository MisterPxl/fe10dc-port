# FE10 frame interpolation audit

**Full implementation review · 2 January 2027 · RFEE01 revision 0**

**Status after the audit — Auto is now the default.** The audited build
used an opt-in environment variable. The launcher and F1 menu now share
[frame interpolation settings](FRAME_INTERPOLATION.md#graphics-settings).
Windows x64 validation remains open.

The prototype now covers the rendering path from frame scheduling through
map navigation, skeletal combat, particles, lighting, menus and weather.
The strongest evidence comes from native gameplay runs, per-draw traces
and controlled image comparisons. The most important open questions are
display pacing, input delay and coverage beyond the tested sequences.

| Question | Finding |
| --- | --- |
| Does the game run faster? | The game clock stays at approximately 59.94 Hz. Extra views come from two completed states. |
| Is the result visible? | Two 13,499-interval prologue captures measured 98.51% and 98.58% distributed motion. The initial prototype measured 96.66%. |
| Can it present at 240 Hz? | The 240 setting produced the expected intermediate images offscreen. The available display ran at 120 Hz. |
| Does gameplay agree? | Paired native tests agreed on the checked movement, combat and weather outcomes. Console parity and a full campaign remain open. |
| How does it compare with Fullerga? | The tests directly exercise the Light spell and sliding UI. The capture methods differ, so a ranking would be misleading. |

**Build and evidence.** Tests ran on the local `win64` working tree based on
`f930c7be`, Aurora `f77492f` with patch 0013. Apple M2 Max, macOS ARM64,
Metal, local US revision 0 game extract. This report combines development
captures with final reruns of the prologue, movement, Light and weather
checks. The windowed and UI measurements are from earlier checkpoints.
See [implementation notes](FRAME_INTERPOLATION.md) for individual routes.

## 1. Engine design and frame pacing

The host records camera transforms, actor poses and tagged draws at the
game tick. Aurora reuses the recorded geometry and prepares private copies
of the uniforms, vertices and skinning uploads needed for each intermediate
view. It still executes the original packet once for game callbacks, frame
buffer copies and readbacks. Replays do not advance input, AI, movement,
animation clocks, combat, emitters or random draws.

The renderer waits for the next known pose. That can add approximately
one game tick (16.7 ms) before render and display latency. A camera cut,
incompatible projection, missed update, unsupported render pass or long
stall can drop an intermediate view. An independent overlay may continue
to fade. The render worker skips expired views under load.

| Startup setting | Scheduled views | Evidence |
| --- | --- | --- |
| Unset or 0 | Game rate | Disabled control |
| 1 or 120 | 119.88/s, midpoint | Real-time Metal action sample |
| 144 | Variable phases | Light, 350 samples on 146 of 150 ticks |
| 165 | Variable phases | Walk, 1,401 samples on 509 of 510 ticks. Weather, 1,551 on 564 of 574 ticks. |
| 180 | 179.82/s, thirds | Scheduler test |
| 240 | 239.76/s, quarters | Offscreen image and state tests |

The scheduler checks all 151 integer rates from 90 to 240 over 60,000
ticks each against absolute deadlines. Computing phases from frame number
avoids accumulating timing error across skipped draws. The windowed
host in this test capped the target to the display mode reported at startup.

### Real-time measurement

The same seeded mounted encounter ran at normal speed with sound disabled
and no readbacks. Requesting 240 selected 120 on the available display.

| Window | Successful primary presents | Rate | Median | p99 |
| --- | ---: | ---: | ---: | ---: |
| Title | 660/660 | 119.88/s | 8.23 ms | 9.36 ms |
| Mounted action | 540/540 | 119.87/s | 8.36 ms | 9.16 ms |
| Same action, disabled | 270/270 | 59.94/s | — | — |

These are CPU timestamps after primary presentation. Including three
native-only packets in a wider window gave 118.84/s. Battle entry paused
for 99.09 ms with interpolation and 100.76 ms without it. The comparison
does not identify the cause. Physical scanout and end-to-end input latency
still require instrumentation.

## 2. Camera, units and cursor

The renderer interpolates camera centres and relative rotation in world
space. It rejects discontinuities such as moves of at least two map units,
turns over roughly 15 degrees or interactive stalls of at least 50 ms.
The battle path also accepts gradual symmetric zoom changes below 3%.

* **Nevassa pan.** Tracking image corners over 199 intervals put the
  intermediate view at a median 49.5% of the displacement. Median distance
  to the ideal midpoint was 0.08 pixels. The game clock advanced 199 retraces.
* **Units.** Actor identity, mesh and owner determine continuity. The port
  handles root movement, local joints, CPU skinning and GPU palette slots.
  Shadows, HP bars, status markers and growing movement tiles have separate
  draw tags. Teleports and abrupt changes break history.
* **Cursor.** The centre and eight corner actors preserve their individual
  terrain heights. Joint palettes now follow the animated arrow and corners
  even while the cursor is stationary.
* **Native rerun.** The trace recorded all three extra phases in 44 moving
  cursor intervals and 36 unit intervals. Edward reached (10,10) in both
  runs. The six actor positions, selection, animation records and gameplay
  RNG agreed before and after the walk. The sole raw difference among 1,334
  values in each comparison was the session field `gamestate.h94`.

## 3. Battle animation and impact effects

Each fighter is matched by actor, mesh, node array and joint count. The
host reconstructs local transforms, blends translation and scale, interpolates
quaternion rotation and rebuilds the hierarchy before skinning. This preserves
a child joint's arc as its parent rotates. Invalid hierarchies fall back
to the current pose. Private vertex and normal buffers account for the
one-tick delay between skinning and drawing. Rigid weapons follow the
intermediate hand socket.

| Fixture | Evidence | Boundary |
| --- | --- | --- |
| Sword duel | 98- and 84-joint fighters. 304 of 308 intervals had a distinct midpoint at 120. All 19 close-up intervals had five distinct views at 240. | Selected move and camera path |
| Sword knight | 140-joint rider, 275 intervals with both skins and sockets, 97.75% distributed motion | One mounted class |
| Falcon knight | 212 joints, 274 intervals with both skins and sockets, 98.09% distributed motion | One flying class |
| Light in the hall | 346 of 350 intervals had five distinct images. The longer duel capture measured 96.23% distributed motion. | Four skipped intervals and hard cuts |

Particles, ribbons, trails, compatible material parameters and impact
opacity use the identity of the emitter, draw and pass. New particles fade
in at their own position. Reused slots reset. Texture atlas swaps, changes
in strip length and disappearing geometry may still step. The separate
full-screen flash path was not exercised by Light.

### Light spell case study

Fullerga identified Light as the weakest of four Radiant Dawn scenes
(97.4%) and noted abrupt room lighting. The River Post fixture uses a hall
and a fixed wall region. The same draw packet supplies both sets of views.

| Mean wall brightness | Start | 25% | 50% | 75% | End |
| --- | ---: | ---: | ---: | ---: | ---: |
| Effects held at game rate | 9.73 | 25.35 | 25.47 | 25.59 | 25.71 |
| Interpolated effects | 9.73 | 13.68 | 17.66 | 21.67 | 25.71 |

The rerun tracked both skins and both sockets over 52 intervals and the
combined particle, ribbon, material and birth paths over 14. Both runs
reached the final marker at frame 10,915 with 22 and 30 HP and identical
gameplay RNG. Of 861 fields, 855 matched directly. Five relocated actor
or selection pointers resolved correctly. The sixth difference was the
session field. Weapon lighting, morph targets and independently skinned
weapons still need dedicated checks.

## 4. Panels, preparations, base and shops

The 2D queue carries draw identities across sorting and delayed submission.
The renderer applies translation, scale, brightness and opacity to copies of
orthographic projections and vertex colours. This keeps glyphs, icons and
borders together and leaves hit testing and menu logic unchanged.

Distances below are pixels remaining to the final position in 1280 × 733
captures. All controls reached zero in the first intermediate view.

| Element | 120 setting | 240 setting |
| --- | --- | --- |
| Terrain and objective panel | 29 → 15 → 0 | 29 → 22 → 15 → 7 → 0 |
| Base Shop label and border | 34 → 17 → 0 | 34 → 25 → 17 → 8 → 0 |
| Armory hand | 23 → 11 → 0 | 23 → 17 → 11 → 6 → 0 |
| Item shop, Bargain tab | 23 → 12 → 0 | 22 → 16 → 12 → 6 → 0 |
| Preparation arrow | 53.5 → 27 → 0 | 52.5 → 40.5 → 27 → 14 → 0 |

* **Scrolling.** Stable row identities fixed an options value jumping
  sideways by up to 92 logical units. Twelve upward and four downward
  steps now move eight units vertically with no horizontal drift.
* **Combat UI.** Nameplates, HP gauges, damage indicators and the experience
  bar follow the draw. Digits and hit results change on the game clock.
  Map lighting recovery fell from 1,772 jumps in 2,037 moving tiles to 26
  in 2,036 after blending active light and ambient colours.
* **Dialogue and transitions.** Portraits, help, file slots, fades and
  phase banners have dedicated histories. A closing dialogue bar fell
  from 121 jumping tiles out of 123 to five. Text reveals and changing
  artwork remain discrete. Countdown panels, clipping, purchase confirmation
  and some submenus still need testing.

## 5. Weather

Nine active map presets plus a rain fade were checked using the same packet
with and without weather corrections. The table shows the largest share
of absolute RGB change in one of four steps. **25% is evenly distributed.**
Each window uses one fixed mask of affected pixels in a 710 × 265 crop for
both arms. Steady samples cover 40 intervals and the fade covers 68.

| Map preset | Control | With interpolation | What moves |
| --- | ---: | ---: | --- |
| Overcast (1) | 48.97% | 31.90% | Projected shadow |
| Low overcast (2) | 51.25% | 31.47% | Projected shadow |
| Rain (4) | 89.41% | 26.42% | Falling streaks and splash banks |
| Light rain (5) | 87.68% | 26.35% | Lower opacity |
| Heavy rain (6) | 94.13% | 26.60% | Higher opacity |
| Snow (7) | 97.25% | 25.29% | Position and opacity |
| Light snow (8) | 99.35% | 25.19% | Sparse particle pool |
| Blizzard (9) | 90.40% | 25.67% | Snow and two scrolling layers |
| Sandstorm (11) | 88.70% | 25.98% | Two scrolling layers |
| Heavy rain fade | 93.73% | 26.94% | Two 400 ms opacity ramps |

Rain matches the seven surviving splash banks and fades in fresh drops.
Snow uses pool identity and age. The storm layers take the shorter path
over texture seams. Each storm crossed three seams. Both cloud presets
matched 75/75 projected matrices per measured tick. Two 400 ms rain ramps
produced 48 opacity changes. Switching presets resets the history.

### Original terrain fixtures

A temporary three-unit opening loads original terrain and lets its own
flags select the weather. Each map produced all three extra phases over 50
stationary and 98 cursor-travel intervals, including settling. That gives
2,664 views over 888 intervals. Camera motion dominates the moving crop,
so the table uses the stationary windows.

| Terrain | Weather | Stationary peak share, control → corrected |
| --- | --- | ---: |
| `bmap0102` | Overcast | 73.6% → 29.5% |
| `bmap0104` | Overcast | 77.6% → 25.2% |
| `bmap0312` | Low overcast | 100.0% → 25.1% |
| `bmap0313` | Rain | 95.3% → 27.4% |
| `bmap0314` | Snow | 97.5% → 25.1% |
| `lmap09` | Blizzard | 94.9% → 25.0% |

The first two maps exposed visible cloud motion 1,630 ticks after an
initially uniform sample. Sandstorm used a forced prologue preset.
The separate Storm label (13) has no map draw handler. None of the 129
inspected map headers or 60 chapter weather fields selected it. Separate
scripted skies and original chapter sequences remain unverified.

### State comparison

All 1,334 extracted state values matched before and after the weather route.
The separate effects RNG agreed at 14 checkpoints. One early pair had a
one-tick offset before the first preset. This matters because rain renews
streaks every four ticks. The harness now matches both the menu frame
and initial game tick. One run exhausted three attempts to match the
start. The following run aligned on the first attempt. Peak shares varied
by at most 0.02 percentage points across two matched pairs.

Of 574 endpoint crops, 366 matched exactly on the final pair and 374 on
the earlier pair. Other crops differed by at most two channel levels in
one pixel. Only 30 full frames matched exactly in the final run. A unit
panel icon outside the crop also varied between two disabled runs.

## 6. How to read the motion scores

The test divides the screen into 32 × 18 tiles. A tile counts as moving
when four substeps accumulate a mean absolute RGB change of at least two
byte levels per channel. If one substep carries over 80% of the change, it
counts as a jump. Distributed motion is the fraction of moving tile
intervals without a jump. The measure includes cuts and ticks without replay.

| Prologue sweep | Moving tile intervals | Jumps | Distributed |
| --- | ---: | ---: | ---: |
| Earlier prototype | 1,046,420 | 34,988 | 96.66% |
| Current run A | 1,046,126 | 14,882 | 98.58% |
| Current run B | 1,044,983 | 15,546 | 98.51% |

Both current runs measured 13,499 intervals. Run A recorded 35,160
intermediate phases on 11,720 ticks. Run B recorded 34,941 on 11,647
ticks. All recorded phases followed the schedule. The same full-screen
cut moved by 73 ticks between runs.

| Selected development captures | Earlier prototype | After targeted changes |
| --- | ---: | ---: |
| Title | 34.87% | 96.96% |
| File menu | 0.00% | 94.98% |
| Dialogue | 10.03% | 95.40% |
| Tutorial | 27.10% | 84.83% |
| Map battle lighting and HUD | 1.96% | 98.72% |
| Player Phase | 48.90% | 98.10% |
| Cursor and walk | 99.36% | 99.57% |
| Light duel | 79.40% | 96.23% |

Other captures included the options list (95.75%), status screen (89.08%),
forge weapon selection (93.59%) and material selection (96.58%). The preceding
text-heavy prompt reached 51.86%. Letter-by-letter reveals contribute to jumps.

The scores describe how change is distributed. They cannot establish
correct direction, latency, scanout or a percentage of the entire game
covered. Fullerga's *Frame interpolation in the Fire Emblem PC ports*
(29 December 2026, pp. 4–7) measured different scenes and pacing statistics.
A direct comparison requires the same build inputs, captures and scorer.

## 7. Reproduction and release priorities

On the Mac test machine the graphics and headless hosts linked, 17/17
graphics tests passed, the Aurora patch check passed and 70/70 edited
preprocessed game units were unchanged. These are native and source-level
checks. No new Dolphin or Windows validation is claimed.

Use a graphics build containing [patch 0013](../../port/aurora-patches/0013-view-replay.patch)
and a local game extract. Set `FE10_INTERPOLATE=240` at startup. Set it
to 0 to force the original cadence. Leaving it unset uses the saved setting
or Auto. Run each check in a fresh directory.

```sh
P=tools/port/script_checks/interpolation
bash "$P/settings.sh" build/qa-fps
bash "$P/check.sh" build/qa-movement 240
bash "$P/coverage.sh" build/qa-prologue prologue 240
bash "$P/battle.sh" build/qa-light 240 light
bash "$P/menus.sh" build/qa-menus 240
bash "$P/coverage.sh" build/qa-weather weather 240
bash "$P/weather_maps.sh" build/qa-terrains
```

The duel requires the campaign packer. Allow about 15 GB for the prologue
capture. See [the full guide](FRAME_INTERPOLATION.md) for image capture,
state comparisons, fractional rates and the menu route.

1. Reproduce the fixtures on Windows x64 with the same game revision.
2. Measure missed presentations, scanout, input latency and battle-entry
   stalls on physical 144 and 240 Hz displays.
3. Exercise original weather chapters, other mounted classes, spells,
   cinematics, shop transactions and save/load transitions. Check gameplay
   against Dolphin separately from visual smoothness.
