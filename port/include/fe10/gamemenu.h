/* In-game mod settings (port/rvl-extra/gamemenu.cpp, docs/port/MOD_MENU.md).

   The menu is a list of pages; a page is a list of rows that the code owning the settings builds
   fresh every frame (so a row always shows the current value). The desktop RmlUi view and the
   game-style fallback share the rows and the port's input actions. C++ only. */
#ifndef FE10_GAMEMENU_H
#define FE10_GAMEMENU_H

#ifdef __cplusplus
#include <cstdint>
#include <functional>
#include <string>
#include <vector>

struct GRow {
    enum Kind {
        Section,   /* opens a page (act); names[0], if any, is shown as its value (Action too) */
        Toggle,    /* names = {Off, On}; cur 0/1; set(v) */
        Choice,    /* names[]; cur; set(i); left/right steps, Confirm steps forward */
        Action,    /* act() on Confirm */
        Info,      /* text only, not selectable */
        Binding,   /* input binding: names = {keyboard text, controller text}; left/right picks the
                      column (cur), Confirm captures a new input for it (set(col)) */
    } kind = Info;
    std::string label;
    std::vector<std::string> names;
    int cur = 0;
    std::function<void(int)> set;
    std::function<void()> act;
    std::string help;        /* shown at the bottom while the row is selected */
    bool enabled = true;
    bool warn = false;       /* Info: highlighted note (restart needed ...) */
    bool wrap = false;       /* Info: wrapped over several lines */
    bool slider = false;     /* Choice: a slider over the names in the RmlUi view; Confirm does nothing */
    bool focus = false;      /* select this row; set for one build when the page's rows change */
    bool dismiss = false;    /* Action: Cancel / Back runs it instead of leaving the page */
    bool scroll = false;     /* Info: can be selected, so that a long text scrolls */
};
using GRows = std::vector<GRow>;

/* row helpers (gamemenu.cpp); the setters save settings.ini and tell the mod layer */
GRow grow_info(const std::string& text, bool warn = false);
GRow grow_toggle(const std::string& label, const char* key, const std::string& help, int def = 0);
GRow grow_choice(const std::string& label, const char* key, std::vector<std::string> vals,
                 std::vector<std::string> names, const std::string& help, const char* def = nullptr);
GRow grow_action(const std::string& label, std::function<void()> act, const std::string& help = {});

/* A small game-style list window (rewind steps ...): same frame, font, highlight bar, gauntlet and
   button glyphs as the menu. The caller owns the selection and the input; this only draws it
   (every frame while it is shown, from the game thread inside the ImGui frame) and reports the
   mouse. */
/* one key or button in the hint line at the bottom of the menu (input.cpp fills it, gamemenu.cpp
   draws it) */
struct GKey {
    enum Shape { Cap, Pill, Face, Cross, Circle, Square, Triangle, DpadV, DpadH };
    Shape shape = Cap;   /* Cap: key of the keyboard; Pill: shoulder button, stick ...; Face: round, one letter */
    std::string text;
    int color = 0;       /* Face: 0 white, 1 green, 2 red, 3 blue, 4 yellow */
};
/* what the player presses for action a (and b: a pair of directions), for the device used last:
   keyboard and mouse (also at the start) or the controller. Empty: the touch overlay */
std::vector<GKey> fe10_input_hint(int a, int b = -1);

struct GPopupItem {
    std::string label;   /* left, in the menu font */
    std::string tag;     /* right, dimmer (turn number ...) */
    bool dim = false;
    std::string sub;       /* second, smaller line: the list gets higher rows with a picture on the left */
    std::string picture;   /* its key for GPopup::load */
};
struct GPopup {
    std::string title;
    std::vector<GPopupItem> items;
    int sel = 0;
    int rows = 6;                         /* visible rows; more items scroll */
    int width = 300;                      /* game pixels (the full mod menu is 520) */
    std::vector<std::string> notes;       /* lines below the list */
    int warnNote = -1;                    /* note index drawn in the warning colour */
    struct Hint { int glyph; std::string text; };   /* glyph: 0 up/down, 1 left/right, 2 cancel, 3 confirm */
    std::vector<Hint> hints;
    int anim = 0;                         /* frames since opened (fade in) */
    bool fit = false;                     /* wider than width when an entry needs it (up to 600) */
    std::string help;                     /* wrapped text below the notes, up to three lines */
    std::string big;                      /* key of a larger picture above the list */
    bool (*load)(const std::string& key, std::vector<uint8_t>& png) = nullptr;   /* pictures, kept once loaded */
};
struct GPopupResult {
    int clicked = -1;   /* item under a mouse click, or -1 */
    int wheel = 0;      /* -1 / +1: mouse wheel over the window */
};
GPopupResult fe10_gamemenu_popup(const GPopup& p);

/* the rewind window (rewind_ui.cpp): a list of moments beside the map, which stays in sight */
struct GTimeline {
    struct Row { std::string label; int turn; };
    std::vector<Row> rows;                /* oldest first; the last one is the present */
    int sel = 0;
    int left = -1, limit = 0;             /* uses; limit 0 = unlimited */
    std::string note;                     /* line below the list */
    bool warn = false;                    /* the note in the warning colour */
    std::vector<GPopup::Hint> hints;
    int anim = 0;
};
GPopupResult fe10_gamemenu_timeline(const GTimeline& t);
void fe10_gamemenu_picture_changed(const std::string& key);   /* load it again */
/* RGBA to a PNG of at most w x h, every pixel the mean of those it covers (any thread) */
std::vector<uint8_t> fe10_small_png(const uint8_t* rgba, unsigned sw, unsigned sh, unsigned w, unsigned h);
/* the picture of the game without any window, to fn on a thread of its own (gx_aurora.cpp, any thread) */
void fe10_gfx_request_picture(const std::string& key, void (*fn)(const std::string& key, const uint8_t* rgba, unsigned w, unsigned h));
/* one-line message in a small window near the top of the picture; frames = how long it has been shown */
void fe10_gamemenu_message(const std::string& text, int frames, bool warn = false);

bool fe10_gamemenu_value_fits(const std::string& text);   /* a value of this length is shown without "..." */

/* page builders, each in the file that owns the state */
void fe10_rows_graphics(GRows& r);    /* mods.cpp */
void fe10_rows_textures(GRows& r);
void fe10_rows_mods(GRows& r);
void fe10_rows_tempo(GRows& r);
void fe10_rows_rules(GRows& r);
void fe10_rows_turbo(GRows& r);       /* input.cpp */
void fe10_rows_controls(GRows& r);
void fe10_rows_bindings(GRows& r);
std::string fe10_input_key_name(int action);   /* its first key, "" without one */
void fe10_rows_touch(GRows& r);       /* touch.cpp */
void fe10_rows_rewind(GRows& r);      /* rewind_ui.cpp */
void fe10_rows_checkpoints(GRows& r); /* checkpointmenu.cpp: part of the same page */
std::string fe10_checkpoints_status(bool* warn);   /* its last line */
void fe10_gamemenu_bindings();   /* opens the page "Button Bindings" */
GRow fe10_input_control_row(int action);   /* a control of the page "Button Bindings" (input.cpp) */
void fe10_rows_saves(GRows& r);       /* savetransfer.cpp */
void fe10_rows_save_folders(GRows& r);
[[noreturn]] void fe10_saves_restart();
void fe10_rows_updates(GRows& r);     /* update.cpp */
void fe10_saves_menu(void);           /* savetransfer.cpp: Advanced View section */

/* replacement PNG for a texture key "tex1_..." in the enabled mods (mods.cpp), honouring the
   texture category switches (cat: 2 fonts, 3 other); "" = none */
std::string fe10_mods_find_texture(const std::string& key, int cat);
#endif

#ifdef __cplusplus
extern "C" {
#endif
void fe10_saves_frame(void);            /* game thread, every frame: save export/import jobs (savetransfer.cpp) */
void fe10_gamemenu_frame(int drawUi);   /* game thread, from fe10_mods_frame (input, sounds, draw) */
void fe10_gamemenu_opened(int how);     /* the menu was opened (0 key/pad, 1 game menu entry) */
void fe10_gamemenu_closed(void);
int fe10_gamemenu_classic(void);        /* 1: the classic ImGui window is shown instead */
void fe10_gamemenu_set_classic(int on);
void fe10_menu_sound(const char* name); /* game thread: one of the game's SFX_SYS_* sounds */
void fe10_mods_settings_changed(void);  /* re-apply mod/texture switches (mods.cpp) */
int fe10_present_aspect(void);          /* FE10_ASPECT_* the picture is shown with (mods.cpp) */
#ifdef __cplusplus
}
#endif

#endif
