/* Chapter restart (docs/port/RESTART.md): from the map menu back to the preparations, the base
   or the start of the running chapter.

   Core (restart.cpp, fe10_host_rt): checkpoints in the game's own save-slot format, kept in memory
   and beside the save files; the restart itself. UI (restart_ui.cpp, fe10_gfx): the window. */
#ifndef FE10_RESTART_H
#define FE10_RESTART_H

#ifdef __cplusplus
extern "C" {
#endif

enum { FE10_RESTART_PREP, FE10_RESTART_BASE, FE10_RESTART_START, FE10_RESTART_COUNT };

/* ---- game hooks (TARGET_PC blocks) ---- */
void fe10_restart_chapter_start(void);      /* rK gameDataChapterHasBonusFlag: a chapter is about to begin */
void fe10_restart_dispatch(void);           /* rK gameControllerModeSwitch, first: a loaded game is about to be entered */
void fe10_restart_saved(int slot, int battle);  /* rS saveJobWriteSlotA / saveJobWriteSuspend: a save was written */
void fe10_restart_copied(int from, int to); /* rS saveJobCopySlotA: a save slot was copied */

/* ---- game thread ---- */
void fe10_restart_frame(void);              /* once per frame: checkpoints in the base and the preparations */
int fe10_restart_have(int point);           /* 1: this chapter can be restarted from there */
int fe10_restart_ready(void);               /* 1: free map cursor, a restart may begin now */
int fe10_restart_go(int point);             /* leave the map and restart; 0 = refused */
int fe10_restart_leaving(void);             /* the old map is being taken down: keep the last picture */

/* ---- window (restart_ui.cpp) ---- */
void fe10_restart_request(void);            /* open it at the next free map cursor */
int fe10_restart_overlay_open(void);        /* any thread: the game gets no port input while 1 */
void fe10_restart_ui_frame(int drawUi);     /* game thread, from fe10_rewind_ui_frame */

#ifdef __cplusplus
}
#endif
#endif
