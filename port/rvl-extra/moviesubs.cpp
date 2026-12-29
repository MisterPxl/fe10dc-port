/* Subtitles of the movies (docs/port/HD_MOVIES.md).

   The disc has English subtitles for seven movies: pictures of the lines (Movie/Caption/e_*.cms,
   white letters with a black edge, IA4) and their times (Movie/caption_data.bin). The game's own
   process (rK movieCaptionFadeOutUpdate ff.) steps through them; its draw function asks here whether a line is to
   be drawn. Over a replacement movie the line is redrawn at four times the size with sharp edges. */
#include "fe10/hdmovie.h"
#include "fe10/mods.h"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <vector>

extern "C" {
/* GXInitTexObj, GXInitTexObjLOD */
void fn_80305A40(void* obj, void* image, unsigned short w, unsigned short h, int fmt, int wrap_s, int wrap_t, unsigned char mipmap);
void fn_80305C94(void* obj, int min_filt, int mag_filt, float min_lod, float max_lod, float lod_bias, unsigned char bias_clamp, unsigned char do_edge_lod, int max_aniso);
}

namespace {
constexpr int kScale = 4;
constexpr int kIA4 = 2, kIA8 = 3;          /* GXTexFmt */
constexpr int kMaxW = 1024, kMaxH = 256;   /* of a line on the disc */

struct Line {
    std::vector<uint8_t> src;   /* the IA4 texels it was made from */
    std::vector<uint8_t> tex;   /* IA8, kScale times the size */
    int w = 0, h = 0;
};
/* The GX layer may still read the last lines when the next one is made */
auto& gLines = *new std::vector<Line>(4);
size_t gNext = 0;

using Plane = std::vector<float>;

/* Catmull-Rom, kScale times wider; called twice with a transposed result it scales both ways */
Plane widen(const Plane& in, int w, int h) {
    const int W = w * kScale;
    Plane out((size_t)W * h);
    for (int X = 0; X < W; X++) {
        const float c = (X + 0.5f) / kScale - 0.5f;
        const int x0 = (int)(c + 1.0f) - 1;   /* floor, c > -1 */
        const float t = c - x0;
        const float k[4] = {t * (-0.5f + t * (1.0f - 0.5f * t)), 1.0f + t * t * (-2.5f + 1.5f * t),
                            t * (0.5f + t * (2.0f - 1.5f * t)), t * t * (-0.5f + 0.5f * t)};
        for (int y = 0; y < h; y++) {
            float v = 0;
            for (int i = 0; i < 4; i++) v += k[i] * in[(size_t)y * w + std::clamp(x0 - 1 + i, 0, w - 1)];
            out[(size_t)X * h + y] = v;
        }
    }
    return out;   /* transposed: h wide, W high */
}
/* the soft edge of the small picture becomes a narrow one at half height */
uint8_t edge(float v) {
    return (uint8_t)(std::clamp((v - 0.45f) / 0.35f + 0.5f, 0.0f, 1.0f) * 255.0f + 0.5f);
}

void make(Line& l, const uint8_t* src, size_t n, int w, int h) {
    l.src.assign(src, src + n);
    l.w = w;
    l.h = h;
    Plane white((size_t)w * h), alpha((size_t)w * h);
    const int tilesX = (w + 7) / 8;
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++) {   /* IA4: tiles of 8x4, alpha in the high four bits */
            const uint8_t b = src[((size_t)(y / 4) * tilesX + x / 8) * 32 + (y % 4) * 8 + x % 8];
            const float a = (b >> 4) / 15.0f;
            alpha[(size_t)y * w + x] = a;
            white[(size_t)y * w + x] = (b & 15) / 15.0f * a;
        }
    white = widen(widen(white, w, h), h, w * kScale);
    alpha = widen(widen(alpha, w, h), h, w * kScale);
    const int W = w * kScale, H = h * kScale, tx = (W + 3) / 4;
    l.tex.assign((size_t)tx * ((H + 3) / 4) * 32, 0);
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++) {   /* IA8: tiles of 4x4, alpha first */
            uint8_t* t = &l.tex[((size_t)(y / 4) * tx + x / 4) * 32 + (y % 4) * 8 + (x % 4) * 2];
            const uint8_t i = edge(white[(size_t)y * W + x]);
            t[0] = std::max(i, edge(alpha[(size_t)y * W + x]));
            t[1] = i;
        }
}
}  // namespace

extern "C" int fe10_movie_subtitle(void* obj, const void* texels, int w, int h, int fmt) {
    if (strcmp(fe10_setting("textures.movie_subtitles", "on"), "off") == 0) return 0;
    if (!fe10_hdmovie_active() || fmt != kIA4 || !texels || w < 1 || h < 1 || w > kMaxW || h > kMaxH) return 1;
    const size_t n = (size_t)((w + 7) / 8) * ((h + 3) / 4) * 32;
    Line* l = nullptr;
    for (Line& c : gLines)
        if (c.w == w && c.h == h && c.src.size() == n && memcmp(c.src.data(), texels, n) == 0) l = &c;
    if (!l) {
        l = &gLines[gNext++ % gLines.size()];
        make(*l, (const uint8_t*)texels, n, w, h);
    }
    fn_80305A40(obj, l->tex.data(), (unsigned short)(w * kScale), (unsigned short)(h * kScale), kIA8, 0, 0, 0);
    fn_80305C94(obj, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    return 1;
}

/* The Wii counts game frames and spends at least one on every phase, also on those of length 0, so
   the lines slip behind the voices by about a frame each, up to 0.7 s in s1. Here the clock is the
   picture of the movie, and each line gives that one frame back; the starts then stay with the
   voices of the disc's sound to the end of all seven movies. */
static int gPicture = 0, gHalf = 0, gBase = 0;

extern "C" void fe10_movie_subtitle_picture(int frame) {
    gHalf = frame == gPicture;   /* a picture lasts two game frames */
    gPicture = frame;
}
extern "C" unsigned fe10_movie_subtitle_tick(int first) {
    if (first) gPicture = gHalf = gBase = 0;
    return (unsigned)std::max(1, gPicture * 2 + gHalf - gBase + 1);
}
extern "C" void fe10_movie_subtitle_next(float frames, int line_end) {
    gBase += std::max(1, (int)std::ceil(frames)) - (line_end ? 1 : 0);
}
