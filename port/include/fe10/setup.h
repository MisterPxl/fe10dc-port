/* fe10/setup.h: the pages the app shows in its window before the game starts (setupui.cpp,
   modbuild.cpp) and the look they share; the same on every platform (the design of the Path of
   Radiance port's pages). docs/port/RELEASE.md "First start". */
#ifndef FE10_SETUP_H
#define FE10_SETUP_H

#include <functional>
#include <string>

/* ---- the game disc (gamesetup.cpp, per platform) ---- */
/* the tree to run from when one is stored and usable (settings.ini game.root, <user>/game):
   its files/ folder, else "" */
std::string fe10_game_stored(const std::string& userDir);
/* the system's file dialog (folder = an extracted disc); blocks, call it off the main thread.
   "" = cancelled. err: why no dialog could be opened ("" = fine) */
std::string fe10_game_choose(bool folder, std::string& err);
/* a chosen path: an extracted disc is checked and used in place; a disc image is checked and
   extracted to <user>/game (progress(bytes done, bytes total) on the calling thread, cancel
   stops it). Returns "" and the files/ folder, or why it cannot be used (for the player). */
std::string fe10_game_use(const std::string& path, const std::string& userDir, const std::string& exeDir,
                          std::string& files, const std::function<void(double, double)>& progress,
                          const bool* cancel);
bool fe10_game_is_image(const std::string& path);   /* not a folder: extracting needed */
/* can the chosen path be used (game, region, revision)? "" or why not; copies nothing */
std::string fe10_game_check(const std::string& path, const std::string& exeDir);

/* ---- setup pages (setupui.cpp) ---- */
/* host_main.cpp: the files/ folder to run from, after the pages when something is to set up
   (no stored disc, or the page not seen yet); opens the window when it shows them.
   automated runs and FE10_DISC never show pages (they use fe10_game_setup's old path) */
const char* fe10_setup_run(int argc, char** argv, const char* userDir, const char* exeDir);

/* ---- HD pack and mod folder (modbuild.cpp) ---- */
void fe10_modbuild_options(void);         /* draws "Generate HD Pack" and the mod folder */
bool fe10_modbuild_wanted(void);          /* something is chosen there */
bool fe10_modbuild_start(void);           /* starts it; false: nothing to do */
void fe10_modbuild_rows(void);            /* draws the progress */
enum { FE10_BUILD_IDLE, FE10_BUILD_RUNNING, FE10_BUILD_MOVIES, FE10_BUILD_OK, FE10_BUILD_FAILED };
int fe10_modbuild_state(void);            /* MOVIES: only the movies are left, the game can start */
void fe10_modbuild_cancel(void);
void fe10_modbuild_done(void);            /* the result was seen: idle again */
void fe10_modbuild_background(void);      /* the game starts while the movies are converted */
void fe10_modbuild_resume(void);          /* go on with movies left over from the last session */
void fe10_modbuild_stop(void);            /* the window was closed: stop a running build */
void fe10_modbuild_frame(void);           /* game thread, inside an ImGui frame (mods.cpp) */
/* the mod menu's windows: "Generate HD Pack", "Set Mod Folder", "Import HD Movies from Blu-ray" (ALL: first start) */
enum { FE10_WIN_ALL, FE10_WIN_PACK, FE10_WIN_FOLDER, FE10_WIN_MOVIES };
void fe10_modbuild_show(int win);
bool fe10_modbuild_have_pack(void);       /* all parts of the HD pack are there */
int fe10_modbuild_movies(void);           /* how many of the Blu-ray's ten movies are converted */
int fe10_modbuild_open(void);             /* the window is shown (the game ignores its input) */
bool fe10_modbuild_choosing(void);        /* its folder dialog is open: the result is not for mods.cpp */
/* the package's mod builder folder (tools/mods/build_all.py inside) and its Python; "" = none */
std::string fe10_modbuilder_dir(void);
std::string fe10_modbuilder_python(void);

namespace fe10ui {
enum Font { Body, Small, Heading, Title, kFonts };

void initFonts(void);      /* inside Aurora's ImGui init callback */
float scale(void);         /* window units per layout unit (display scaling, smaller in a small window) */
void windowSize(int* w, int* h);   /* of the setup window, so that its page fits */

/* the light look of the pages, for the lifetime of the object */
class Look {
public:
    Look();
    ~Look();
    Look(const Look&) = delete;
    Look& operator=(const Look&) = delete;
private:
    void* old;
    float oldFontScale;
};

/* centred panel with a title, scrolling content and a footer for the buttons:
     beginPanel(); content; beginFooter(); buttons; endPanel(); */
void beginPanel(const char* title, bool wholeWindow);
void beginFooter(void);
void endPanel(void);

void text(const char* s);       /* wrapped */
void hint(const char* s);       /* small, grey, wrapped */
void path(const char* s);       /* one line, a long one keeps its end */
void heading(const char* s);
void error(const char* s);      /* boxed */
void gap(float units);
void progress(const char* name, float f, const char* state, bool failed);
enum ButtonKind { Primary, Secondary };
bool button(const char* label, ButtonKind kind);       /* at the cursor */
/* footer buttons, placed from the right edge inwards (first call = rightmost) */
bool footerButton(const char* label, ButtonKind kind);
bool footerLeft(const char* label);
bool checkbox(const char* label, bool* on);            /* heading-sized */

/* test hook (no mouse needed): FE10_SETUP_AUTO=word[,word...] presses the button `what` once
   it has been shown for FE10_SETUP_AUTO_DELAY frames (default 300), so that a screenshot can
   be taken first. Words: disc, folder, mods, nopack, start, play, cancel, go, again */
bool autoPress(const char* what);
}  // namespace fe10ui

#endif
