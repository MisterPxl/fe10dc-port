/* Checkpoints (docs/port/CHECKPOINTS.md): save the running map at any moment of the own phase and
   load it again later, also after the game was closed.

   Core (checkpoints.cpp, fe10_host_rt): the files, saving, loading. The way back into the chapter
   is restart.cpp's. UI (checkpointmenu.cpp, fe10_gfx): the list, the mod menu page, shortcuts,
   export and import. Game thread only, except where noted. */
#ifndef FE10_CHECKPOINTS_H
#define FE10_CHECKPOINTS_H

#ifdef __cplusplus
#include <cstdint>
#include <string>
#include <vector>

struct Checkpoint {
    std::string path;
    std::string number;   /* "1-5", "Prologue" */
    std::string title;    /* the chapter's name */
    std::string action;   /* the newest action: "Edward defeated Bandit", "start" (of the turn), "" = not known */
    int chapter = 0, turn = 0;
    int64_t time = 0;     /* seconds since 1970 */
};
std::string fe10_checkpoint_dir();
const std::vector<Checkpoint>& fe10_checkpoints(bool rescan = false);   /* newest first */
std::string fe10_checkpoint_label(const Checkpoint& c);   /* "1-5, Turn 5: Edward defeated Bandit" */
std::string fe10_checkpoint_when(const Checkpoint& c);    /* "12/24/26 15:32" */
int fe10_checkpoint_save(int replace);     /* index of the new one, -1 = failed; replace: this one goes */
bool fe10_checkpoint_load(int i);          /* the game is left and the map comes back as it was then */
bool fe10_checkpoint_delete(int i);
/* the small picture of the map (PNG), added to the file a moment after saving; none: false */
bool fe10_checkpoint_picture(const std::string& path, std::vector<uint8_t>& png);
bool fe10_checkpoint_set_picture(const std::string& path, const std::vector<uint8_t>& png);
std::string fe10_checkpoint_import(const std::string& path, bool* known);   /* "" = ok; known: it was there already */
void fe10_checkpoint_on_saved(void (*fn)(const std::string& path));   /* checkpointmenu.cpp: take the picture */

/* whole files; written through a temporary name */
bool fe10_file_read(const std::string& path, std::vector<uint8_t>& out, size_t limit);
bool fe10_file_write(const std::string& path, const std::vector<uint8_t>& d);

/* restart.cpp: the image of the running map as a battle save (without the 0xFF tail), and the
   way back into it */
bool fe10_restart_image(std::vector<uint8_t>& out);
bool fe10_restart_image_ok(const std::vector<uint8_t>& v);
void fe10_restart_checkpoint(std::vector<uint8_t> v);               /* the next dispatch enters it */
void fe10_restart_checkpoint_from_cursor(std::vector<uint8_t> v);   /* and leave the map now */
void fe10_leave(std::vector<uint8_t> image);                        /* leave.cpp: from anywhere else in a chapter, or from the title */

extern "C" {
#endif
int fe10_checkpoints_enabled(void);        /* settings.ini checkpoints.enabled (default off) */
int fe10_checkpoint_ready(void);           /* 1: free map cursor of the own phase, can be saved */
int fe10_checkpoint_can_load(void);
void fe10_checkpoint_frame(void);          /* once per frame, after fe10_rewind_frame */
void fe10_checkpoint_loaded(void);         /* restart.cpp: the dispatch has read the checkpoint */
void fe10_checkpoint_failed(void);         /* leave.cpp: the place could not be left */
int fe10_leave_possible(void);             /* leave.cpp: a chapter runs, or the title waits */
int fe10_leave_skipping(void);   /* the picture is black and a battle or movie is being skipped */
int fe10_leave_active(void);
int fe10_checkpoint_loading(void);         /* 1: from the request until the map is back */

/* the newest action of the running turn (rewind.cpp), also with rewind off */
const char* fe10_last_action(void);
void fe10_last_action_set(const char* what);

/* ---- windows (checkpointmenu.cpp) ---- */
void fe10_checkpoint_request(void);        /* open the list at the next moment it can be used */
int fe10_checkpoint_overlay_open(void);    /* any thread: the game gets no port input while 1 */
void fe10_checkpoint_ui_frame(int drawUi); /* game thread, from fe10_rewind_ui_frame */
void fe10_checkpoint_key(int load);        /* any thread: a shortcut (0 save, 1 load the newest) */
void fe10_checkpoint_menu(void);           /* Advanced View section */
#ifdef __cplusplus
}
#endif
#endif
