/* Rewind (docs/port/REWIND.md): step back through the player's own actions of
   the current chapter, like Divine Pulse / the Turnwheel of later Fire Emblem games.

   Core (rewind.cpp, fe10_host_rt): snapshots in the game's own in-memory state stream (the one
   the tutorial demo uses, rS gameSnapshotWrite / gameSnapshotRead), the per-chapter use counter and the
   settings. UI (rewind_ui.cpp, fe10_gfx): the overlay and the mod menu section. */
#ifndef FE10_REWIND_H
#define FE10_REWIND_H

#ifdef __cplusplus
extern "C" {
#endif

/* ---- game hooks (TARGET_PC blocks) ---- */
void fe10_rewind_map_start(int resume); /* rT mapMainResumeFromSuspend: the map was resumed from a suspend
                                           save (a map that appears otherwise counts as fresh) */

int fe10_rewind_gameover(void);         /* rT-side hook (rD gameEndFlagsDispatch): "gf_gameover" is set. 1 = caught:
                                           the caller clears the flag; the port rewinds to the newest
                                           step once the free cursor is back. 0 = real Game Over */
void fe10_rewind_set_notify(void (*fn)(const char* text, int warn));   /* message sink (rewind_ui.cpp) */

/* ---- settings.ini [rewind] ---- */
int fe10_rewind_enabled(void);          /* enabled = on|off (default off) */
int fe10_rewind_limit(void);            /* per_chapter = 1..10, 0 = unlimited (default 3) */
int fe10_rewind_same_rng(void);         /* rng = same|new (default same: keep) */

/* ---- state (game thread unless noted) ---- */
void fe10_rewind_frame(void);           /* once per frame: snapshots at the free map cursor */
int fe10_map_free_cursor(void);         /* 1: as above, also with rewind off (restart.cpp) */
int fe10_rewind_ready(void);            /* 1: the player phase waits on the free cursor now */
int fe10_rewind_count(void);            /* snapshots in the ring (the newest = current state) */
const char* fe10_rewind_label(int i);   /* "Turn 2 · Edward attacked Bandit" (0 = oldest) */
const char* fe10_rewind_what(int i);    /* "Edward attacked Bandit": the step that led to snapshot i */
int fe10_rewind_turn(int i);
int fe10_rewind_uses(void);             /* rewinds used in this chapter */
int fe10_rewind_restore(int i);         /* go back to snapshot i (drops the newer ones, counts one
                                           use); 0 = refused */

/* ---- the rewind window: the map shows the chosen moment (game thread) ----
   Points: 0 = oldest snapshot ... the last one = the present ("Now"; after a caught Game Over the
   defeat, and the newest snapshot stands before it). */
int fe10_rewind_view_begin(void);       /* 1 = open; until it is left no steps are taken */
int fe10_rewind_viewing(void);
int fe10_rewind_view_gameover(void);    /* 1: opened for a caught Game Over */
int fe10_rewind_points(void);
const char* fe10_rewind_point_step(int p);   /* what was done from there: "Edward attacked Bandit"; last: "Now" */
int fe10_rewind_point_turn(int p);
void fe10_rewind_view(int p);           /* show point p on the map, the cursor on the unit that acts next */
int fe10_rewind_view_commit(void);      /* the shown point becomes the present, one use; 0 = refused */
void fe10_rewind_view_cancel(void);     /* back to the present, costs nothing */
void fe10_rewind_accept_gameover(void); /* leave the window, the Game Over happens */
void fe10_rewind_set_ask(int (*fn)(void));   /* opens the window for a caught Game Over; without one, or
                                                when it returns 0, the newest snapshot comes back at once */

/* ---- overlay (rewind_ui.cpp) ---- */
void fe10_rewind_request(void);         /* any thread: the rewind button / menu entry */
int fe10_rewind_overlay_open(void);     /* any thread: the game gets no port input while 1 */
void fe10_rewind_ui_frame(int drawUi);  /* game thread, from fe10_mods_frame */
void fe10_rewind_menu(void);            /* mod menu section "Rewind" */

/* ---- extra snapshot state (lot F: fe10.rng mod streams) ----
   A host module keeps state of its own with every snapshot. `save` is called on the game thread
   when a snapshot is taken and gives its bytes through `put` (any number of calls, appended);
   `restore` gets them back, on the game thread, when the game returns to that snapshot (after
   the game state was read, whatever [rewind] rng says). At most 8 pairs; 1 = registered. */
typedef void (*Fe10RewindPut)(void* ctx, const void* data, unsigned long size);
int fe10_rewind_add_state(void (*save)(Fe10RewindPut put, void* ctx),
                          void (*restore)(const void* data, unsigned long size));

#ifdef __cplusplus
}
#endif

#endif
