/* Mouse pointer: the gauntlet the game points at menu entries with (window/route.tpl image 19,
   40x40 CMPR), mirrored so it points to the upper left like a normal pointer, as the system
   cursor of the game window (docs/port/INPUT.md "Mouse").

   Source: the replacement PNG of an installed texture mod (the HD pack has it at 160x160:
   mods/<id>/textures/.../tex1_40x40_475f6c20a69d2292_14.png), else the disc texture decoded
   here. settings.ini [input] pointer = gauntlet | system. Main thread only (SDL events). */
#include "fe10/disc_image.h"
#include "fe10/input.h"
#include "fe10/mods.h"

#include <SDL3/SDL_mouse.h>
#include <SDL3/SDL_surface.h>

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <dirent.h>
#include <string>
#include <vector>

extern "C" const char* fe10_files_root(void);   /* dvd_folder.cpp */

namespace {

const char* kKey = "tex1_40x40_475f6c20a69d2292_14.png";
SDL_Cursor* gCursor;
bool gTried, gOn = true, gLoaded;

/* look for the replacement PNG in an enabled mod (textures/<sub>/ or textures/) */
std::string findPng() {
    if (fe10_session_mods_disabled()) return {};
    std::string mods = fe10_mods_dir();
    DIR* d = opendir(mods.c_str());
    if (!d) return {};
    std::string hit;
    while (dirent* e = readdir(d)) {
        if (e->d_name[0] == '.') continue;
        if (!fe10_mod_enabled(mods.c_str(), e->d_name)) continue;
        std::string t = mods + "/" + e->d_name + "/textures";
        const char* subs[] = {"other", "", "portraits", "illustrations", "fonts"};
        for (const char* s : subs) {
            std::string p = t + (*s ? "/" : "") + s + "/" + kKey;
            if (FILE* f = fopen(p.c_str(), "rb")) {
                fclose(f);
                hit = p;
                break;
            }
        }
        if (!hit.empty()) break;
    }
    closedir(d);
    return hit;
}

uint32_t be32(const uint8_t* p) { return (uint32_t)p[0] << 24 | p[1] << 16 | p[2] << 8 | p[3]; }
uint16_t be16(const uint8_t* p) { return (uint16_t)(p[0] << 8 | p[1]); }

/* window/route.tpl image 19 (CMPR = GX DXT1 in 8x8 tiles of four 4x4 blocks) -> RGBA */
SDL_Surface* decodeDisc() {
    std::string path = std::string(fe10_files_root()) + "/window/route.tpl";
    std::vector<uint8_t> b;
    size_t n = 0;
    if (uint32_t entry, len; fe10_disc_find(path, &entry, &len)) {   /* playing from the disc image */
        b.resize(len);
        n = (size_t)fe10_disc_read(entry, b.data(), len, 0);
    } else {
        FILE* f = fopen(path.c_str(), "rb");
        if (!f) return nullptr;
        fseek(f, 0, SEEK_END);
        b.resize((size_t)ftell(f));
        fseek(f, 0, SEEK_SET);
        n = fread(b.data(), 1, b.size(), f);
        fclose(f);
    }
    if (n != b.size() || b.size() < 12 || be32(&b[0]) != 0x0020AF30u || be32(&b[4]) <= 19) return nullptr;
    uint32_t ent = be32(&b[8]) + 19 * 8;
    if (ent + 8 > b.size()) return nullptr;
    uint32_t hdr = be32(&b[ent]);
    if (hdr + 12 > b.size()) return nullptr;
    int h = be16(&b[hdr]), w = be16(&b[hdr + 2]);
    uint32_t fmt = be32(&b[hdr + 4]), data = be32(&b[hdr + 8]);
    if (fmt != 14 || w != 40 || h != 40) return nullptr;
    int tw = (w + 7) / 8, th = (h + 7) / 8;
    if (data + (size_t)tw * th * 32 > b.size()) return nullptr;
    SDL_Surface* s = SDL_CreateSurface(w, h, SDL_PIXELFORMAT_RGBA32);
    if (!s) return nullptr;
    const uint8_t* p = &b[data];
    for (int ty = 0; ty < th; ty++)
        for (int tx = 0; tx < tw; tx++)
            for (int sb = 0; sb < 4; sb++, p += 8) {
                uint16_t c0 = be16(p), c1 = be16(p + 2);
                uint8_t pal[4][4];
                auto rgb = [](uint16_t c, uint8_t* o) {
                    o[0] = (uint8_t)((c >> 11 & 31) * 255 / 31);
                    o[1] = (uint8_t)((c >> 5 & 63) * 255 / 63);
                    o[2] = (uint8_t)((c & 31) * 255 / 31);
                    o[3] = 255;
                };
                rgb(c0, pal[0]);
                rgb(c1, pal[1]);
                for (int k = 0; k < 3; k++) {
                    if (c0 > c1) {
                        pal[2][k] = (uint8_t)((2 * pal[0][k] + pal[1][k]) / 3);
                        pal[3][k] = (uint8_t)((pal[0][k] + 2 * pal[1][k]) / 3);
                    } else {
                        pal[2][k] = (uint8_t)((pal[0][k] + pal[1][k]) / 2);
                        pal[3][k] = 0;
                    }
                }
                pal[2][3] = 255;
                pal[3][3] = c0 > c1 ? 255 : 0;
                for (int y = 0; y < 4; y++)
                    for (int x = 0; x < 4; x++) {
                        int idx = p[4 + y] >> (6 - 2 * x) & 3;
                        int px = tx * 8 + (sb & 1) * 4 + x, py = ty * 8 + (sb >> 1) * 4 + y;
                        if (px < w && py < h) memcpy((uint8_t*)s->pixels + py * s->pitch + px * 4, pal[idx], 4);
                    }
            }
    return s;
}

SDL_Cursor* make() {
    std::string png = findPng();
    SDL_Surface* src = png.empty() ? nullptr : SDL_LoadPNG(png.c_str());
    const char* from = src ? png.c_str() : "disc window/route.tpl";
    if (!src) src = decodeDisc();
    if (!src) {
        fprintf(stderr, "fe10: pointer: no gauntlet texture, system pointer\n");
        return nullptr;
    }
    SDL_FlipSurface(src, SDL_FLIP_HORIZONTAL);
    /* 32 points; the 2x image for Retina screens */
    SDL_Surface* base = SDL_ScaleSurface(src, 32, 32, SDL_SCALEMODE_LINEAR);
    SDL_Surface* big = SDL_ScaleSurface(src, 64, 64, SDL_SCALEMODE_LINEAR);
    SDL_Cursor* c = nullptr;
    if (const char* d = getenv("FE10_POINTER_DUMP"); d && big) SDL_SavePNG(big, d);   /* test: the 2x image */
    if (base) {
        if (big) SDL_AddSurfaceAlternateImage(base, big);
        c = SDL_CreateColorCursor(base, 1, 1);   /* fingertip */
    }
    fprintf(stderr, "fe10: pointer: gauntlet from %s%s\n", from, c ? "" : " failed");
    if (big) SDL_DestroySurface(big);
    if (base) SDL_DestroySurface(base);
    SDL_DestroySurface(src);
    return c;
}

} // namespace

extern "C" {

/* main thread, every mouse motion: the gauntlet over the game, the system arrow over the mod menu */
void fe10_pointer_update(int modMenuOpen) {
    if (!gLoaded) {
        gLoaded = true;
        gOn = strcmp(fe10_setting("input.pointer", "gauntlet"), "system") != 0;
    }
    if (gOn && !gTried) {
        gTried = true;
        gCursor = make();
    }
    SDL_Cursor* want = gOn && gCursor && !modMenuOpen ? gCursor : SDL_GetDefaultCursor();
    if (want && SDL_GetCursor() != want) SDL_SetCursor(want);
}

int fe10_pointer_gauntlet(void) { return gOn ? 1 : 0; }
void fe10_pointer_set(int gauntlet) {
    gLoaded = true;
    gOn = gauntlet != 0;
    fe10_setting_set("input.pointer", gOn ? "gauntlet" : "system");
    fe10_settings_save();
}

} // extern "C"
