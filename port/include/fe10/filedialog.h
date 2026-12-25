/* fe10/filedialog.h: the desktop's own file chooser on Linux (docs/port/LINUX.md "Dialogs").
   SDL3's file dialog through xdg-desktop-portal (D-Bus): KDE shows its own dialog, GNOME its own,
   no external program is started (zenity / kdialog are not used: zenity crashed on the AppImage's
   libraries, and the portal dialogs look like the rest of the desktop). Blocking: pumps SDL events
   until the user closes the dialog. Header-only, Linux only. */
#ifndef FE10_FILEDIALOG_H
#define FE10_FILEDIALOG_H
#if defined(__linux__)
#include <SDL3/SDL_dialog.h>
#include <SDL3/SDL_error.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_hints.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_properties.h>
#include <SDL3/SDL_timer.h>
#include <atomic>
#include <stdio.h>
#include <string>

struct fe10_pick_result {
    std::string path;    /* "" when cancelled or failed */
    bool failed = false; /* no portal (or another error): the caller explains a manual way */
};

/* type: SDL_FILEDIALOG_OPENFILE / SAVEFILE / OPENFOLDER. filters: pairs "name", "pattern;pattern"
   (SDL syntax: extensions without dots, "*" for all), may be NULL. */
static inline fe10_pick_result fe10_pick(SDL_FileDialogType type, const char* title, const SDL_DialogFileFilter* filters,
                                         int nfilters, const char* location = nullptr, const char* accept = nullptr,
                                         bool many = false) {   /* many: several files, one path per line */
    struct State {
        std::atomic<int> done{0};
        std::string path;
        bool failed = false;
    } st;
    SDL_SetHint(SDL_HINT_FILE_DIALOG_DRIVER, "portal");   /* never zenity */
    if (!SDL_WasInit(SDL_INIT_EVENTS)) SDL_InitSubSystem(SDL_INIT_EVENTS);
    SDL_PropertiesID p = SDL_CreateProperties();
    SDL_SetStringProperty(p, SDL_PROP_FILE_DIALOG_TITLE_STRING, title);
    if (accept) SDL_SetStringProperty(p, SDL_PROP_FILE_DIALOG_ACCEPT_STRING, accept);
    if (location) SDL_SetStringProperty(p, SDL_PROP_FILE_DIALOG_LOCATION_STRING, location);
    if (many) SDL_SetBooleanProperty(p, SDL_PROP_FILE_DIALOG_MANY_BOOLEAN, true);
    if (filters && nfilters > 0) {
        SDL_SetPointerProperty(p, SDL_PROP_FILE_DIALOG_FILTERS_POINTER, (void*)filters);
        SDL_SetNumberProperty(p, SDL_PROP_FILE_DIALOG_NFILTERS_NUMBER, nfilters);
    }
    SDL_ShowFileDialogWithProperties(
        type,
        [](void* ud, const char* const* list, int) {
            State* s = (State*)ud;
            if (!list) {
                s->failed = true;
                fprintf(stderr, "fe10: file dialog: %s\n", SDL_GetError());
            } else if (*list) {
                for (; *list; list++) s->path += (s->path.empty() ? "" : "\n") + std::string(*list);
            }
            s->done.store(1);
        },
        &st, p);
    while (!st.done.load()) {
        SDL_PumpEvents();
        SDL_Delay(15);
    }
    SDL_DestroyProperties(p);
    fe10_pick_result r;
    r.path = st.path;
    r.failed = st.failed;
    return r;
}
#endif
#endif
