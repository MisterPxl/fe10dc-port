/* fe10/calm.h: decorative animations keep their normal tempo while the game is sped up (turbo and
   the scene tempos; port/rvl-extra/gameplay.cpp, docs/port/MODS.md "Turbo"). At normal speed and in
   FE10_FAST runs every function here gives exactly what the original gives. */
#ifndef FE10_CALM_H
#define FE10_CALM_H
#if TARGET_PC
#ifdef __cplusplus
extern "C" {
#endif
long long fe10_calm_time(void);        /* OSGetTime() for pulses and blinking */
int fe10_calm_frames(void);            /* gameTimeCounterGet(), the frame counter, for the same */
int fe10_calm_tick(void);              /* frames a counter that is raised once a frame moves on: 1 or 0 */
void fe10_calm_step(void* actor);      /* gAnimClockAdvance for a decorative model */
float fe10_calm_rate(void);            /* share of a frame inside fe10_calm_step, else 1: free-running particles */
#ifdef __cplusplus
}
#endif
#endif
#endif
