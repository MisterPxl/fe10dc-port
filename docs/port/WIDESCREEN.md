# 16:9 widescreen

Status (2026-11-16): works and is the default (also on iOS). `settings.ini [graphics] aspect`
= `16:9` | `4:3` | `stretch` (menu F1 → Graphics → Aspect ratio; 16:9 on/off needs a restart). Checked
with FE10_FAST/FE10_OFFSCREEN and the HD pack: strap screen, title, File Menu, dialogs,
difficulty, prologue movie, talk scene, map with unit/item windows.

## How the Wii game does it

The game reads the Wii system setting once: `main` (800227D4) calls `SCGetAspectRatio()` and
stores `== 1` (16:9) with `widescreenFlagSet` in `lbl_804CB9F0`; `widescreenFlagGet` returns it. About 90
functions read it (most in rF, rN, rK, rG). A debug/options apply path (`optionsApplyFromConfig`, Cfg bit
0x400) can switch it at run time and then reloads windows and fonts.

Widescreen on the Wii is **anamorphic**: the frame buffer stays 608x456 and the TV stretches
it. The game designs its widescreen screen as 796x456 virtual pixels and squeezes 2D by
608/796 = 0.7638 (`drawStateWidescreenSqueeze` 2D projection: translate -304, scale x 0.7638; `screenXWidescreenAdjust`
x' = 304 + (x - 304) * 0.7638; map tiles 32 → 24.44 px in rK `iconSheet32CellWidth`..; window
positions `608 * x / 796` in rG `faceImageDraw`). The 3D camera gets the wider view (more map
visible left and right). Some files have widescreen variants, picked by `[lang][wide]` tables
(e.g. `lbl_80381300` window/monitor/monitor*.cms) and font selection in rJ `systemFontPreload`.

## Port side

- `SCGetAspectRatio` (os_rvl.cpp) returns 1 when `fe10_aspect_boot()` is 16:9. The value is
  fixed at the first call (the game reads it once in `main`), so 16:9 on/off needs a restart.
- Presentation (mods.cpp `applyAspect`, live):
  - `stretch`: `AURORA_VIEWPORT_STRETCH`, the 4:3 frame fills the window (the old behaviour).
  - `4:3`: `AURORA_VIEWPORT_FIT`, pillarbox/letterbox at the frame buffer's 4:3.
  - `16:9`: `AURORA_VIEWPORT_FIT` + `VILockAspectRatio(796, 456)`: the content frame buffer is
    rendered at 796:456 (e.g. 2560x1467 offscreen), so the anamorphic 608x456 picture is
    unsqueezed with square pixels; bars where the window has another shape. (A 16:9 TV shows
    it 1.8 % wider; 796:456 is what the game's own math assumes.)
- `VILockAspectRatio` is declared in Aurora's `dolphin/vi.h` but has no implementation upstream:
  `port/aurora-patches/0001-vi-lock-aspect-ratio.patch` adds it (efb `calculate_size` uses the
  locked aspect when aspect-fit is on). Apply with `git -C <aurora> apply <patch>`. The port
  references it weakly, so an unpatched Aurora still links (16:9 then fills the window).
- iOS uses the same default (16:9; phones are wider).
- `FE10_ASPECT=stretch|4:3|16:9` overrides the setting; `playtest.py` sets `stretch` unless
  given, so reference images keep their size. Other test runs with FE10_SHOT now get
  796:456 images (e.g. 2560x1467 offscreen) unless they set FE10_ASPECT=stretch.

## Black side borders

`[graphics] black_borders = on` (F1 → Graphics → Black side borders, default off, applied at once)
shows black (0,0,0) instead of the ornamental side panels, for OLED screens.

The panels are one texture, `window/fence.tpl` (92x448). `menuObjectSetup` loads it in 16:9 for every
layout with flag 0x80 (byte +0xF), and `objectFrameDraw` draws it over the layout: 72 units solid on each
side (exactly what is left beside a 4:3 picture: (608 - 464.4) / 2) and 20 units fading into the
picture. No other code draws it. The flag is set in 436 layouts, all in `s/rect.bin`: the talk
backgrounds, the single pictures of the story and the support background.

With the option only the solid 72 units are drawn, with black vertex colours, so the picture ends in a
straight edge and is visible in full (its outer 20 units are otherwise under the fade). The texture is
still bound but multiplied by zero, so the HD pack makes no difference. 4:3 and stretch have no panels.
Checked: talks of the prologue and 1-1, a base conversation, HD pack, 4x MSAA, switching during a talk.
The world map, title and game over fill the 16:9 picture and stay as they are.

## What still looks off

- Pictures designed for 4:3 stay 4:3 inside the wide frame: the talk-scene backgrounds have
  ornamental side panels (the game's own widescreen layout), the title background fills the
  width.
- The B-button icon in the help bar ("B + 1 Help") is drawn narrower in 16:9, also with the
  original textures, so it comes from the game's layout code (it may be squeezed twice); not
  compared with a real Wii yet.
- Not checked yet: battle scenes, base/shop screens, world map, credits.
