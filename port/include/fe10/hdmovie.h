/* Replacement movies: <mods>/<mod>/videos/<name>.webm instead of Movie/<name>.thp.
   docs/port/HD_MOVIES.md. Implementation: port/rvl-extra/hdmovie.cpp. */
#ifndef FE10_HDMOVIE_H
#define FE10_HDMOVIE_H

#ifdef __cplusplus
extern "C" {
#endif

/* THPPlayerOpen / THPPlayerClose: name = path of the .thp, fps = its frame rate */
void fe10_hdmovie_open(const char* name, const float* fps);
void fe10_hdmovie_close(void);
/* THPPlayerDrawCurrentFrame: the picture that belongs to THP frame `frame`, as GX-tiled I8
   planes (Y: w x h, U/V: half size, full-range BT.601 like the THP decoder's). Returns 0 and
   leaves everything alone when the original picture is to be drawn. */
int fe10_hdmovie_planes(int frame, void** y, void** u, void** v, int* w, int* h);
/* THP audio decode of frame `frame`: replaces the n decoded samples (s16 pairs, right first, rate
   in Hz) by the file's sound for that time. Leaves them alone when the original is to be heard. */
void fe10_hdmovie_audio(int frame, void* pairs, unsigned n, unsigned rate);
/* 1 while the running movie is shown from a replacement file */
int fe10_hdmovie_active(void);
/* The mod menu switched a mod with movies: takes effect in the running movie too */
void fe10_hdmovie_switch(const char* mod, int on);
/* A subtitle line of the disc is about to be drawn (moviesubs.cpp): obj = its GXTexObj, which may be
   exchanged for a sharper picture of the same line; texels, w, h, fmt describe the one in it.
   Returns 0 when subtitles are off. */
int fe10_movie_subtitle(void* obj, const void* texels, int w, int h, int fmt);
/* Clock of the subtitles: the movie player reports the THP frame it draws; the subtitle process asks
   for its frame (1/59.94 s) in the running phase (wait, fade in, hold, fade out), counted from 1, and
   says when a phase of that many frames is over (line_end = the last one of a line). */
void fe10_movie_subtitle_picture(int frame);
unsigned fe10_movie_subtitle_tick(int first);
void fe10_movie_subtitle_next(float frames, int line_end);

#ifdef __cplusplus
}
#endif

#endif
