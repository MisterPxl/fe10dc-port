/* Mod layer: settings file, mod folder, texture replacement switches, overlay menu.
   docs/port/MODS.md. Implementation: port/rvl-extra/settings.cpp, port/rvl-extra/mods.cpp
   (Aurora builds only). */
#ifndef FE10_MODS_H
#define FE10_MODS_H

#ifdef __cplusplus
extern "C" {
#endif

/* ---- settings (settings.cpp) ----
   One INI file, $FE10_USER_DIR/settings.ini (default ~/Library/Application Support/fe10_host;
   Radiant Dawn.app: ~/Library/Application Support/Radiant Dawn).
   Keys are "section.key". Values are strings; unknown keys are kept when the file is saved. */
const char* fe10_user_dir(void);
/* FE10_USER_DIR has a new value: forget the old folder and its settings. Before any other use only. */
void fe10_user_dir_changed(void);
/* mod folder: $FE10_MODS_DIR, else <user dir>/mods (read only) */
const char* fe10_mods_dir(void);
/* Set by the host for one recovery child session. */
int fe10_session_mods_disabled(void);
void fe10_settings_load(void);
int fe10_settings_save(void);  /* nonzero when the file was replaced */
int fe10_settings_backup(const char* suffix);   /* copy settings.ini to settings.ini<suffix>; 0 = failed */
const char* fe10_setting(const char* key, const char* def);
int fe10_setting_int(const char* key, int def);
int fe10_setting_bool(const char* key, int def);
void fe10_setting_set(const char* key, const char* value);
void fe10_setting_set_int(const char* key, int value);

/* mod.ini "default" / "variants" + settings.ini [mods]: is a mod on, and which variant
   subfolder (<mod>/<variant>/) is active ("" = the mod has no variants) */
int fe10_mod_enabled(const char* modsDir, const char* id);
const char* fe10_mod_variants(const char* modsDir, const char* id);
const char* fe10_mod_variant(const char* modsDir, const char* id);

/* screen shape (settings.ini graphics.aspect, default 16:9; env FE10_ASPECT): STRETCH fills the window (the
   game draws 4:3), 4_3 pillarboxes, 16_9 tells the game the TV is wide (SCGetAspectRatio, read
   once at boot: anamorphic 2D, wider 3D view) and shows the frame buffer at 796:456 */
enum { FE10_ASPECT_STRETCH = 0, FE10_ASPECT_4_3 = 1, FE10_ASPECT_16_9 = 2 };
int fe10_aspect_setting(void);  /* current setting */
int fe10_aspect_boot(void);     /* setting at the first call (fixed for the session) */

/* ---- gameplay rules (gameplay.cpp, settings.ini [rules]) ----
   levelups: how a level-up decides each stat gain. fe10_levelup_gain() replaces the game's
   per-stat roll statGrowthRollCount in levelUpGainsRoll (level = the unit's level, stat 0..7 HP..Res);
   in mode ORIGINAL it is that roll. */
enum { FE10_LEVELUP_ORIGINAL = 0, FE10_LEVELUP_FIXED = 1, FE10_LEVELUP_MAX = 2, FE10_LEVELUP_HALF = 3, FE10_LEVELUP_NONE = 4 };
int fe10_levelup_mode(void);
int fe10_levelup_gain(int growth, int blossom, int level, int stat);
/* unlock_hard: 1 = Hard selectable in the new-game difficulty window without a Normal clear */
int fe10_unlock_hard(void);

/* ---- tempo, text, skips (gameplay.cpp; settings [speed] [battle] [text], MODS.md) ----
   Hooks the game code calls (TARGET_PC only): */
int fe10_gamespeed(int mode);          /* Game Speed option as the map movers should see it */
int fe10_animopt(int mode);            /* Attack Animations option as unitSideFromFlags should see it */
int fe10_text_instant(void);           /* 1: Message Speed acts as "Max" */
int fe10_danger_zone(void);            /* 1: mapDangerAreaRebuild marks the area of every enemy */
int fe10_map_danger_toggle(void);      /* Y tapped on the free map cursor: toggle it, returns new state */
int fe10_danger_rgb(unsigned char* rgb); /* 1: draw the marked danger area in rgb[3] instead of the
                                          game's orange (global danger zone on, map.danger_color) */
void fe10_talk_begin(const char* text);
void fe10_talk_end(void);
int fe10_talk_autoskip(void);          /* 1: skip this conversation (already read) */
void fe10_text_char(void);             /* one character printed */
int fe10_text_auto_wait(int timeout);  /* [A] wait: timeout in frames (+1), 0 = wait for a button */
int fe10_treasure_sure(void);         /* 1: buried treasure is always found (GetTT kind 0x15) */
int fe10_hidden_begin(unsigned char mask[64 * 64]); /* buried treasure tiles (0 = switch off / none) */
float fe10_gameplay_frame(void);       /* per frame: re-read settings; clock factor for the scene */

/* ---- mods (mods.cpp) ---- */
void fe10_mods_init(void);           /* after aurora_initialize: scan the mod folder, apply settings */
void fe10_mods_event(const void* sdlEvent); /* main thread: SDL events (hotkeys F1/F2) */
void fe10_mods_frame(void);          /* game thread, right after aurora_begin_frame: apply pending
                                        switches, build the overlay menu (Dear ImGui) */
int fe10_mods_menu_open(void);       /* the game should ignore its input while this is 1 */
int fe10_gfx_skipping(void);         /* gx_aurora.cpp: 1 while FE10_RENDER_EVERY drops this frame's draws */
unsigned fe10_gfx_interpolation_hz(void); /* game thread: current target after the display cap, 0 for native */
void fe10_mods_menu_toggle(void);    /* open/close the menu (touch overlay menu button, input.cpp) */
void fe10_mods_flip_textures(void);  /* all texture categories original <-> HD (any thread) */
int fe10_mods_msaa(void);                     /* samples per pixel of this session (1 or 4) */
void fe10_mods_gfx_config(void* auroraConfig); /* before aurora_initialize: settings.ini [graphics]
                                        values that need a restart (msaa, anisotropy, vsync) */

#ifdef __cplusplus
}
#endif

#endif
