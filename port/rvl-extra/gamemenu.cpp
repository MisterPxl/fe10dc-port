/* Game-styled mod menu (docs/port/MOD_MENU.md).

   Looks like one of the game's own menus: the map menu's window (window/always/always.cms:
   image 4 = the silver ornament on top and, mirrored, at the bottom, image 5 = the side edge,
   image 6 = the dark fill, image 35 = the highlight bar of the selected row), the gauntlet
   pointer (window/route.tpl image 19), the menu font (Fonts/system.cms, as the game loads it:
   with the sharp-font mod that is the mod's file) and the button glyphs of the help bars
   (window/icon.cms image 0, row of the sideways Wii Remote; the button-icons mod replaces them).
   Every texture is looked up as a texture-pack key first (mods.cpp, fe10_mods_find_texture), so
   the HD pack's 4x images are used when the texture switches say HD.

   Drawn with Dear ImGui's foreground draw list (Aurora uploads RGBA textures for it) on the game
   thread inside Aurora's ImGui frame; input comes from the port's logical actions (input.cpp:
   the directions, Confirm, Cancel) plus the mouse. Sounds are the game's own
   SFX_SYS_* effects (soundSfxStart, as the file menu calls them).

   Pages are lists of rows (fe10/gamemenu.h) built every frame by the code that owns the
   settings. */
#include "fe10/setup.h"
#include "fe10/gamemenu.h"
#include "fe10/gx_image.hpp"
#ifdef FE10_PRELAUNCH
#include "game_settings.hpp"
#include "fe10/cloud.h"
#include "save_manager.hpp"
#include "snd_engine.h"
#endif
#ifdef FE10_PRELAUNCH
#include "fe10/prelaunch.hpp"
#endif
#include "fe10/input.h"
#include "fe10/mods.h"
#include "fe10/rewind.h"
#include "fe10/update.h"

#include <aurora/imgui.h>
#include <imgui.h>
#include <SDL3/SDL_surface.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>
#include "fe10/names.h"

bool fe10_dvd_read_disc(const std::string& path, std::vector<uint8_t>& out);   /* dvd_rvl.cpp */
extern "C" {
void* fe10_alloc(size_t size, size_t align);   /* os_min.cpp: memory inside the game window */
void soundSfxStart(const char* name, float vol);  /* game: play a sound effect by name */
}

namespace {

/* ------------------------------------------------------------------ files and textures */

using namespace fe10::gx_image;

/* XXH64 (seed 0), the hash of the texture-pack keys */
uint64_t xxh64(const uint8_t* p, size_t len) {
    const uint64_t P1 = 11400714785074694791ULL, P2 = 14029467366897019727ULL, P3 = 1609587929392839161ULL,
                   P4 = 9650029242287828579ULL, P5 = 2870177450012600261ULL;
    auto rotl = [](uint64_t x, int r) { return (x << r) | (x >> (64 - r)); };
    auto rd64 = [](const uint8_t* q) { uint64_t v; memcpy(&v, q, 8); return v; };   /* little endian host */
    auto rd32 = [](const uint8_t* q) { uint32_t v; memcpy(&v, q, 4); return (uint64_t)v; };
    auto round = [&](uint64_t acc, uint64_t in) { acc += in * P2; acc = rotl(acc, 31); return acc * P1; };
    auto merge = [&](uint64_t acc, uint64_t v) { acc ^= round(0, v); return acc * P1 + P4; };
    const uint8_t* end = p + len;
    uint64_t h;
    if (len >= 32) {
        uint64_t v1 = P1 + P2, v2 = P2, v3 = 0, v4 = 0 - P1;
        for (; p + 32 <= end; p += 32) {
            v1 = round(v1, rd64(p));
            v2 = round(v2, rd64(p + 8));
            v3 = round(v3, rd64(p + 16));
            v4 = round(v4, rd64(p + 24));
        }
        h = rotl(v1, 1) + rotl(v2, 7) + rotl(v3, 12) + rotl(v4, 18);
        h = merge(merge(merge(merge(h, v1), v2), v3), v4);
    } else {
        h = P5;
    }
    h += len;
    for (; p + 8 <= end; p += 8) h = rotl(h ^ round(0, rd64(p)), 27) * P1 + P4;
    if (p + 4 <= end) h = rotl(h ^ (rd32(p) * P1), 23) * P2 + P3, p += 4;
    for (; p < end; p++) h = rotl(h ^ (*p * P5), 11) * P1;
    h ^= h >> 33;
    h *= P2;
    h ^= h >> 29;
    h *= P3;
    h ^= h >> 32;
    return h;
}

struct Tex {
    ImTextureID id = 0;
    int w = 0, h = 0;     /* size of the ORIGINAL texture (uv maths); the image may be 4x */
    bool hd = false;
    explicit operator bool() const { return id != 0; }
};

ImTextureID upload(int w, int h, const std::vector<uint8_t>& rgba) {
    if (w <= 0 || h <= 0 || rgba.size() < (size_t)w * h * 4) return 0;
    return aurora_imgui_add_texture((uint32_t)w, (uint32_t)h, rgba.data());
}
ImTextureID uploadSurface(SDL_Surface* s) {   /* and frees it */
    if (!s) return 0;
    SDL_Surface* c = SDL_ConvertSurface(s, SDL_PIXELFORMAT_RGBA32);
    SDL_DestroySurface(s);
    if (!c) return 0;
    std::vector<uint8_t> px((size_t)c->w * c->h * 4);
    for (int y = 0; y < c->h; y++) memcpy(&px[(size_t)y * c->w * 4], (uint8_t*)c->pixels + y * c->pitch, (size_t)c->w * 4);
    ImTextureID id = upload(c->w, c->h, px);
    SDL_DestroySurface(c);
    return id;
}

ImTextureID uploadPng(const std::string& path) { return uploadSurface(SDL_LoadPNG(path.c_str())); }
std::string keyName(int w, int h, uint64_t th, int fmt, bool tlut, uint64_t lh) {
    char b[96];
    if (tlut) snprintf(b, sizeof b, "tex1_%dx%d_%016llx_%016llx_%d", w, h, (unsigned long long)th, (unsigned long long)lh, fmt);
    else snprintf(b, sizeof b, "tex1_%dx%d_%016llx_%d", w, h, (unsigned long long)th, fmt);
    return b;
}

/* image i of a TPL file (disc path, LZ10 or not), HD replacement first */
Tex loadTpl(const char* path, int idx, bool white, int cat = 3) {
    Tex t;
    std::vector<uint8_t> raw;
    if (!fe10_dvd_read_disc(path, raw)) {
        fprintf(stderr, "fe10-menu: cannot read %s\n", path);
        return t;
    }
    std::vector<uint8_t> b = lz10(raw);
    if (b.size() < 12 || be32(&b[0]) != 0x0020AF30u || (int)be32(&b[4]) <= idx) return t;
    uint32_t ent = be32(&b[8]) + (uint32_t)idx * 8;
    if (ent + 8 > b.size()) return t;
    uint32_t hdr = be32(&b[ent]), ph = be32(&b[ent + 4]);
    if (hdr + 12 > b.size()) return t;
    int h = be16(&b[hdr]), w = be16(&b[hdr + 2]);
    int fmt = (int)be32(&b[hdr + 4]);
    uint32_t data = be32(&b[hdr + 8]);
    size_t n = texBytes(fmt, w, h);
    if (!n || data + n > b.size()) return t;
    const uint8_t* pal = nullptr;
    int pfmt = 2, pcount = 0;
    uint64_t lh = 0;
    bool ci = fmt == 8 || fmt == 9;
    if (ci && ph && ph + 12 <= b.size()) {
        pcount = be16(&b[ph]);
        pfmt = (int)be32(&b[ph + 4]);
        uint32_t pd = be32(&b[ph + 8]);
        if (pd + (size_t)pcount * 2 <= b.size()) pal = &b[pd];
        if (pal && fmt == 9) {   /* tlut hash: the palette entries the image uses (min..max) */
            int mn = 255, mx = 0;
            for (size_t k = 0; k < n; k++) mn = std::min(mn, (int)b[data + k]), mx = std::max(mx, (int)b[data + k]);
            if (mx < pcount) lh = xxh64(pal + mn * 2, (size_t)(mx + 1 - mn) * 2);
        }
    }
    t.w = w, t.h = h;
    std::string key = keyName(w, h, xxh64(&b[data], n), fmt, ci, lh);
    std::string png = fe10_mods_find_texture(key, cat);
    if (!png.empty() && (t.id = uploadPng(png))) {
        t.hd = true;
        return t;
    }
    t.id = upload(w, h, decodeGX(&b[data], w, h, fmt, white, pal, pfmt));
    return t;
}

/* ------------------------------------------------------------------ game font */

struct Glyph {
    uint16_t sheet = 0, x = 0, y = 0;
    uint8_t w = 0, h = 0, yo = 0, adv = 0;
    int8_t xo = 0;
};
struct Font {
    bool ok = false;
    int lineH = 20, ascent = 16, sheetW = 256, sheetH = 256;
    std::unordered_map<uint16_t, Glyph> glyphs;
    std::vector<uint8_t> data;   /* decompressed file (sheets decoded on first use) */
    uint32_t texOff = 0, sheetBytes = 0;
    std::vector<Tex> sheets;
    std::vector<bool> tried;
};
Font gFont;

void loadFont() {
    gFont = Font{};
    std::vector<uint8_t> raw;
    if (!fe10_dvd_read_disc("Fonts/system.cms", raw)) return;
    gFont.data = lz10(raw);
    const std::vector<uint8_t>& b = gFont.data;
    if (b.size() < 0x30) return;
    gFont.lineH = be16(&b[8]);
    gFont.ascent = be16(&b[0xC]);
    gFont.sheetBytes = be16(&b[0x16]);
    uint32_t count = be32(&b[0x18]);
    gFont.sheetW = (int)be32(&b[0x1C]);
    gFont.sheetH = be16(&b[0x20]);
    uint32_t go = be16(&b[0x22]);
    gFont.texOff = be32(&b[0x24]);
    if (gFont.texOff > b.size() || count > 256) return;
    for (uint32_t o = go; o + 16 <= gFont.texOff; o += 16) {
        Glyph g;
        uint16_t code = be16(&b[o]);
        g.sheet = be16(&b[o + 2]), g.x = be16(&b[o + 4]), g.y = be16(&b[o + 6]);
        g.w = b[o + 8], g.h = b[o + 9], g.xo = (int8_t)b[o + 10], g.yo = b[o + 11], g.adv = b[o + 12];
        gFont.glyphs[code] = g;
    }
    gFont.sheets.assign(count, Tex{});
    gFont.tried.assign(count, false);
    gFont.ok = !gFont.glyphs.empty();
    if (gFont.ascent <= 0 || gFont.ascent > gFont.lineH) gFont.ascent = gFont.lineH * 4 / 5;
    fprintf(stderr, "fe10-menu: font system.cms: %zu glyphs, line %d, %u sheets\n", gFont.glyphs.size(), gFont.lineH, count);
}
const Tex& sheet(int i) {
    static Tex none;
    if (i < 0 || i >= (int)gFont.sheets.size()) return none;
    if (!gFont.tried[i]) {
        gFont.tried[i] = true;
        size_t off = gFont.texOff + (size_t)i * gFont.sheetBytes;
        if (off + gFont.sheetBytes <= gFont.data.size()) {
            Tex t;
            t.w = gFont.sheetW, t.h = gFont.sheetH;
            std::string key = keyName(t.w, t.h, xxh64(&gFont.data[off], gFont.sheetBytes), 0, false, 0);
            std::string png = fe10_mods_find_texture(key, 2);
            if (!png.empty() && (t.id = uploadPng(png))) t.hd = true;
            else t.id = upload(t.w, t.h, decodeGX(&gFont.data[off], t.w, t.h, 0, true));
            gFont.sheets[i] = t;
        }
    }
    return gFont.sheets[i];
}

/* UTF-8 -> the game's single-byte codes (Windows-1252 on the US disc) */
std::string toGame(const std::string& s) {
    std::string o;
    for (size_t i = 0; i < s.size();) {
        unsigned char c = (unsigned char)s[i];
        if (c < 0x80) { o += (char)c; i++; continue; }
        uint32_t cp = 0;
        int n = c >= 0xF0 ? 4 : c >= 0xE0 ? 3 : 2;
        cp = c & (0xFF >> (n + 1));
        for (int k = 1; k < n && i + k < s.size(); k++) cp = cp << 6 | ((unsigned char)s[i + k] & 0x3F);
        i += n;
        if (cp >= 0xA0 && cp <= 0xFF) o += (char)cp;
        else if (cp == 0x2026) o += "...";
        else if (cp == 0x2013 || cp == 0x2014) o += '-';
        else if (cp == 0x2019) o += '\'';
        else if (cp == 0xD7) o += 'x';
        else o += '?';
    }
    return o;
}
const Glyph* glyph(unsigned char c) {
    auto it = gFont.glyphs.find(c);
    return it == gFont.glyphs.end() ? nullptr : &it->second;
}
float textW(const std::string& g, float sc) {
    float w = 0;
    for (unsigned char c : g) {
        const Glyph* gl = glyph(c);
        w += (gl ? gl->adv : gFont.lineH / 3) * sc;
    }
    return w;
}
/* text in game codes at top-left x,y; sc = units per font pixel */
void text(ImDrawList* dl, float x, float y, float sc, const std::string& g, ImU32 col, bool shadow = true) {
    float base = y + gFont.ascent * sc;
    for (int pass = shadow ? 0 : 1; pass < 2; pass++) {
        float px = x + (pass ? 0.f : sc * 1.2f), py = pass ? 0.f : sc * 1.2f;
        ImU32 c = pass ? col : IM_COL32(0, 0, 0, (int)(((col >> IM_COL32_A_SHIFT) & 0xFF) * 0.7f));
        for (unsigned char ch : g) {
            const Glyph* gl = glyph(ch);
            if (!gl) {
                px += gFont.lineH / 3 * sc;
                continue;
            }
            const Tex& t = sheet(gl->sheet);
            if (t && gl->w && gl->h) {
                float gx = px + gl->xo * sc, gy = base + py - gl->yo * sc;
                dl->AddImage(t.id, ImVec2(gx, gy), ImVec2(gx + gl->w * sc, gy + gl->h * sc),
                             ImVec2((float)gl->x / t.w, (float)gl->y / t.h),
                             ImVec2((float)(gl->x + gl->w) / t.w, (float)(gl->y + gl->h) / t.h), c);
            }
            px += gl->adv * sc;
        }
    }
}
/* words wrapped to width w (game codes) */
std::vector<std::string> wrapText(const std::string& g, float sc, float w) {
    std::vector<std::string> lines;
    std::string cur;
    size_t i = 0;
    while (i <= g.size()) {
        size_t j = g.find(' ', i);
        if (j == std::string::npos) j = g.size();
        std::string word = g.substr(i, j - i);
        std::string trial = cur.empty() ? word : cur + " " + word;
        if (!cur.empty() && textW(trial, sc) > w) {
            lines.push_back(cur);
            cur = word;
        } else {
            cur = trial;
        }
        i = j + 1;
    }
    if (!cur.empty()) lines.push_back(cur);
    return lines;
}
std::string ellipsize(const std::string& g, float sc, float w) {
    if (textW(g, sc) <= w) return g;
    std::string s = g;
    while (!s.empty() && textW(s + "...", sc) > w) s.pop_back();
    return s + "...";
}

/* ------------------------------------------------------------------ window pieces */

struct Art {
    bool loaded = false;
    Tex orn, side, fill, bar, hand, icons;
    std::string sig;   /* texture switches the art was loaded with */
};
Art gArt;

std::string texSignature() {
    std::string s;
    for (const char* k : {"textures.fonts", "textures.other", "textures.icons", "textures.labels", "mods.hd-textures", "mods.sharp-font", "mods.button-icons",
                          "mods.button-icons.variant"})
        s += std::string(fe10_setting(k, "")) + "|";
    return s;
}
void loadArt() {
    gArt.sig = texSignature();
    gArt.orn = loadTpl("window/always/always.cms", 4, false);
    gArt.side = loadTpl("window/always/always.cms", 5, false);
    gArt.fill = loadTpl("window/always/always.cms", 6, false);
    gArt.bar = loadTpl("window/always/always.cms", 35, true);
    gArt.hand = loadTpl("window/route.tpl", 19, false);
    gArt.icons = loadTpl("window/icon.cms", 0, false, 4);   /* texture category "icons" (mods.cpp) */
    loadFont();
    gArt.loaded = true;
    fprintf(stderr, "fe10-menu: window art %s%s%s%s, font %s, icons %s\n", gArt.orn ? (gArt.orn.hd ? "HD" : "disc") : "missing",
            gArt.side ? "" : " (no side)", gArt.fill ? "" : " (no fill)", gArt.hand ? "" : " (no hand)",
            gFont.ok ? (sheet(0).hd ? "HD" : "disc") : "missing", gArt.icons ? (gArt.icons.hd ? "HD" : "disc") : "missing");
}

void img(ImDrawList* dl, const Tex& t, float x0, float y0, float x1, float y1, float u0, float v0, float u1, float v1,
         ImU32 col = IM_COL32_WHITE) {
    if (!t) return;
    dl->AddImage(t.id, ImVec2(x0, y0), ImVec2(x1, y1), ImVec2(u0 / t.w, v0 / t.h), ImVec2(u1 / t.w, v1 / t.h), col);
}

/* the map menu window, any size: x0..x1, y0..y1 in screen points, u = points per game pixel */
void frame(ImDrawList* dl, float x0, float y0, float x1, float y1, float u) {
    const float oh = 32.f;   /* ornament texture height */
    /* fill: below the ornament's straight line (row 20) down to the mirrored one */
    /* the game draws its fill over the 3D map, which is dark already; over bright menus (file
       menu) a dark base keeps the text readable */
    dl->AddRectFilled(ImVec2(x0 + 2 * u, y0 + 19 * u), ImVec2(x1 - 2 * u, y1 - 19 * u), IM_COL32(8, 8, 8, 170));
    if (gArt.fill) img(dl, gArt.fill, x0 + 2 * u, y0 + 19 * u, x1 - 2 * u, y1 - 19 * u, 0, 0, 108, 8, IM_COL32(255, 255, 255, 235));
    /* sides */
    if (gArt.side) {
        img(dl, gArt.side, x0, y0 + oh * u, x0 + 8 * u, y1 - oh * u, 0, 0, 8, 8);
        img(dl, gArt.side, x1 - 8 * u, y0 + oh * u, x1, y1 - oh * u, 8, 0, 0, 8);
    }
    if (!gArt.orn) return;
    /* ornament, horizontally in five parts: corners, stretchable straight line (x 20..30 and
       89..99 hold only the double line), the centre piece at its own size */
    for (int bottom = 0; bottom < 2; bottom++) {
        float ya = bottom ? y1 - oh * u : y0, yb = bottom ? y1 : y0 + oh * u;
        float va = bottom ? oh : 0, vb = bottom ? 0 : oh;
        float w = x1 - x0;
        float cx = (x0 + x1) * 0.5f;
        float cw = 59 * u;   /* centre piece 30..89 */
        if (w < 117 * u) {   /* narrower than the texture: squeeze it whole */
            img(dl, gArt.orn, x0, ya, x1, yb, 0, va, 117, vb);
            continue;
        }
        img(dl, gArt.orn, x0, ya, x0 + 20 * u, yb, 0, va, 20, vb);
        img(dl, gArt.orn, x0 + 20 * u, ya, cx - cw * 0.5f, yb, 20, va, 30, vb);
        img(dl, gArt.orn, cx - cw * 0.5f, ya, cx + cw * 0.5f, yb, 30, va, 89, vb);
        img(dl, gArt.orn, cx + cw * 0.5f, ya, x1 - 18 * u, yb, 89, va, 99, vb);
        img(dl, gArt.orn, x1 - 18 * u, ya, x1, yb, 99, va, 117, vb);
    }
}
/* highlight bar of the selected row (left half of the texture, mirrored for the right) */
void bar(ImDrawList* dl, float x0, float y0, float x1, float y1, ImU32 col) {
    if (!gArt.bar) {
        dl->AddRectFilled(ImVec2(x0, y0), ImVec2(x1, y1), col, (y1 - y0) * 0.4f);
        return;
    }
    float h = y1 - y0, ew = h * 40.f / 20.f;
    if (ew * 2 > x1 - x0) ew = (x1 - x0) * 0.5f;
    img(dl, gArt.bar, x0, y0, x0 + ew, y1, 0, 0, 40, 20, col);
    img(dl, gArt.bar, x0 + ew, y0, x1 - ew, y1, 39, 0, 40, 20, col);
    img(dl, gArt.bar, x1 - ew, y0, x1, y1, 40, 0, 0, 20, col);
}
/* button glyph of the help bars: icon.cms row 3 (sideways Wii Remote), cell col */
enum { IC_WII_A = 0, IC_CANCEL = 2, IC_CONFIRM = 3, IC_PLUS = 10, IC_MINUS = 19, IC_DPAD_V = 21, IC_DPAD_H = 22, IC_DPAD = 23 };
float icon(ImDrawList* dl, int col, float x, float y, float sz) {
    if (!gArt.icons) return 0;
    img(dl, gArt.icons, x, y, x + sz, y + sz, col * 24.f, 72.f, col * 24.f + 24.f, 96.f);
    return sz;
}

/* ---- the hint line at the bottom: the keys or buttons of the device used last (input.cpp), drawn
   here, so that they are right without the button-icons mod and with changed bindings ---- */
enum { H_SELECT, H_CHANGE, H_BACK, H_CONFIRM };
struct Hint { int what; std::string text; };   /* text in game codes */

float keyW(const GKey& k, float h) {
    if (k.shape != GKey::Cap && k.shape != GKey::Pill) return h;
    return std::max(h, textW(toGame(k.text), h * 0.72f / gFont.lineH) + h * 0.55f);
}
void drawKey(ImDrawList* dl, const GKey& k, float x, float y, float h) {
    const float w = keyW(k, h), cx = x + w * 0.5f, cy = y + h * 0.5f, line = std::max(1.f, h * 0.06f);
    const ImU32 kDark = IM_COL32(38, 36, 34, 255), kLight = IM_COL32(238, 234, 224, 255), kEdge = IM_COL32(170, 164, 150, 255);
    auto label = [&](ImU32 col, float up) {
        const std::string g = toGame(k.text);
        const float sc = h * 0.72f / gFont.lineH;
        text(dl, cx - textW(g, sc) * 0.5f, cy - gFont.lineH * sc * 0.5f - up, sc, g, col, false);
    };
    switch (k.shape) {
    case GKey::Cap:
        dl->AddRectFilled(ImVec2(x, y), ImVec2(x + w, y + h), kEdge, h * 0.2f);
        dl->AddRectFilled(ImVec2(x + line, y + line), ImVec2(x + w - line, y + h - h * 0.14f), kLight, h * 0.16f);
        label(kDark, h * 0.04f);
        return;
    case GKey::Pill:
        dl->AddRectFilled(ImVec2(x, y + h * 0.08f), ImVec2(x + w, y + h * 0.92f), kDark, h * 0.3f);
        dl->AddRect(ImVec2(x, y + h * 0.08f), ImVec2(x + w, y + h * 0.92f), kEdge, h * 0.3f, 0, line);
        label(kLight, 0);
        return;
    case GKey::DpadV:
    case GKey::DpadH: {
        const float a = h * 0.17f, r = h * 0.48f, t = h * 0.13f;
        for (int pass = 0; pass < 2; pass++) {   /* the light edge, then the cross */
            const float e = pass ? 0.f : line;
            const ImU32 c = pass ? kDark : kEdge;
            dl->AddRectFilled(ImVec2(cx - a - e, cy - r - e), ImVec2(cx + a + e, cy + r + e), c, h * 0.06f);
            dl->AddRectFilled(ImVec2(cx - r - e, cy - a - e), ImVec2(cx + r + e, cy + a + e), c, h * 0.06f);
        }
        for (int s = -1; s <= 1; s += 2) {
            const float p = s * h * 0.40f, q = s * h * 0.22f;
            if (k.shape == GKey::DpadV) dl->AddTriangleFilled(ImVec2(cx, cy + p), ImVec2(cx - t, cy + q), ImVec2(cx + t, cy + q), kLight);
            else dl->AddTriangleFilled(ImVec2(cx + p, cy), ImVec2(cx + q, cy - t), ImVec2(cx + q, cy + t), kLight);
        }
        return;
    }
    default: break;
    }
    /* a round button */
    dl->AddCircleFilled(ImVec2(cx, cy), h * 0.48f, kDark);
    dl->AddCircle(ImVec2(cx, cy), h * 0.48f, kEdge, 0, line);
    const float r = h * 0.21f, th = std::max(1.f, h * 0.09f);
    if (k.shape == GKey::Cross) {
        dl->AddLine(ImVec2(cx - r, cy - r), ImVec2(cx + r, cy + r), IM_COL32(140, 180, 240, 255), th);
        dl->AddLine(ImVec2(cx - r, cy + r), ImVec2(cx + r, cy - r), IM_COL32(140, 180, 240, 255), th);
    } else if (k.shape == GKey::Circle) {
        dl->AddCircle(ImVec2(cx, cy), r * 1.15f, IM_COL32(245, 120, 110, 255), 0, th);
    } else if (k.shape == GKey::Square) {
        dl->AddRect(ImVec2(cx - r, cy - r), ImVec2(cx + r, cy + r), IM_COL32(235, 150, 205, 255), 0, 0, th);
    } else if (k.shape == GKey::Triangle) {
        dl->AddTriangle(ImVec2(cx, cy - r * 1.25f), ImVec2(cx - r * 1.2f, cy + r * 0.8f), ImVec2(cx + r * 1.2f, cy + r * 0.8f),
                        IM_COL32(110, 215, 175, 255), th);
    } else {
        static const ImU32 kCol[5] = {IM_COL32(238, 234, 224, 255), IM_COL32(130, 215, 100, 255), IM_COL32(245, 110, 95, 255),
                                      IM_COL32(110, 170, 250, 255), IM_COL32(250, 205, 80, 255)};
        label(kCol[std::clamp(k.color, 0, 4)], 0);
    }
}
/* centred on cx, h = size of the glyphs, sc = text scale, gap between the hints; smaller when
   long key names do not fit into maxW */
void drawHints(ImDrawList* dl, const std::vector<Hint>& hs, float cx, float y, float h, float sc, float gap, float maxW) {
    static const int kAct[4][2] = {{FE10_ACT_UP, FE10_ACT_DOWN}, {FE10_ACT_LEFT, FE10_ACT_RIGHT}, {FE10_ACT_CANCEL, -1}, {FE10_ACT_CONFIRM, -1}};
    static const int kWii[4] = {IC_DPAD_V, IC_DPAD_H, IC_CANCEL, IC_CONFIRM};   /* touch overlay */
    std::vector<std::vector<GKey>> keys;
    for (const Hint& x : hs) keys.push_back(fe10_input_hint(kAct[x.what & 3][0], kAct[x.what & 3][1]));
    auto width = [&] {
        float w = -gap;
        for (size_t i = 0; i < hs.size(); i++) {
            for (const GKey& k : keys[i]) w += keyW(k, h) + h * 0.12f;
            if (keys[i].empty()) w += h + h * 0.12f;
            w += h * 0.08f + textW(hs[i].text, sc) + gap;
        }
        return w;
    };
    float w = width();
    if (w > maxW && w > 0) {
        const float f = maxW / w;
        y += h * (1.f - f) * 0.5f;
        h *= f, sc *= f, gap *= f;
        w = width();
    }
    float x = cx - w * 0.5f;
    for (size_t i = 0; i < hs.size(); i++) {
        for (const GKey& k : keys[i]) {
            drawKey(dl, k, x, y, h);
            x += keyW(k, h) + h * 0.12f;
        }
        if (keys[i].empty()) icon(dl, kWii[hs[i].what & 3], x, y, h), x += h + h * 0.12f;
        x += h * 0.08f;
        text(dl, x, y + (h - gFont.lineH * sc) * 0.5f, sc, hs[i].text, IM_COL32(255, 255, 255, 255));
        x += textW(hs[i].text, sc) + gap;
    }
}

/* ------------------------------------------------------------------ sounds */

void sound(const char* name) {
    static std::map<std::string, char*> names;   /* copies in game memory, like the game's own pool */
    auto it = names.find(name);
    if (it == names.end()) {
        size_t n = strlen(name) + 1;
        char* d = (char*)fe10_alloc(n, 4);
        if (!d) return;
        memcpy(d, name, n);
        it = names.emplace(name, d).first;
    }
    soundSfxStart(it->second, 0.f);
}

/* ------------------------------------------------------------------ pages */

struct Page {
    const char* title;
    void (*build)(GRows&);
};
void rowsSpeed(GRows& r) {
    fe10_rows_turbo(r);
    fe10_rows_tempo(r);
}
void rowsMain(GRows& r);
#ifdef FE10_PRELAUNCH
void rowsAudio(GRows& r);
void rowsCloud(GRows& r);
void rowsLauncher(GRows& r);
#endif
void rowsControls(GRows& r);
const Page kPages[] = {
    {"Mod Settings", rowsMain},
    {"Graphics", fe10_rows_graphics},
    {"Textures", fe10_rows_textures},
    {"Mods", fe10_rows_mods},
    {"Speed", rowsSpeed},
    {"Rewind and Checkpoints", fe10_rows_rewind},
    {"Game Rules", fe10_rows_rules},
    {"Controls", rowsControls},
    {"Button Bindings", fe10_rows_bindings},
    {"Touch", fe10_rows_touch},
    {"Saves", fe10_rows_saves},
    {"Updates", fe10_rows_updates},
#ifdef FE10_PRELAUNCH
    {"Audio", rowsAudio},
    {"Cloud", rowsCloud},
    {"Return to launcher", rowsLauncher},
#endif
};
constexpr int kNumPages = sizeof kPages / sizeof kPages[0];
enum { P_MAIN = 0, P_BINDINGS = 8, P_TOUCH = 9, P_SAVES = 10, P_UPDATES = 11 };
#ifdef FE10_PRELAUNCH
constexpr int P_AUDIO = kNumPages - 3;
constexpr int P_CLOUD = kNumPages - 2;
#endif

int gPage;
int gSel[kNumPages];
bool gFocused;   /* a row asked for the selection (GRow::focus): scroll to it */
float gScroll[kNumPages];
std::vector<int> gStack;
bool gClassic;
bool gWasOpen;
uint32_t gPrev;
int gRepeatAct = -1, gRepeatFrames;
int gOpenHow;
float gLastMouseX = -1, gLastMouseY = -1;
int gAnim;   /* frames since open (fade/slide in) */
bool gDrawn; /* this frame's menu was drawn (FE10_TRACE_MENU reports frames without it: flicker) */

#ifdef FE10_PRELAUNCH
using fe10::ui::SaveManager;

SaveManager& rmlSaves() {
#ifdef _WIN32
    static SaveManager manager(fe10_launcher_available() ? SaveManager::AfterImport::ReturnToLauncher
                                                        : SaveManager::AfterImport::Restart);
#else
    static SaveManager manager(SaveManager::AfterImport::Restart);
#endif
    return manager;
}

bool gRmlSavesOpen;
bool gRmlSaveRowsChanged;

void resetRmlSaveSelection() {
    gSel[P_SAVES] = 0;
    gRmlSaveRowsChanged = true;
}

void rowsRmlSaves(GRows& rows) {
    auto& manager = rmlSaves();
    if (!gRmlSavesOpen) {
        if (!manager.busy()) manager.refresh();
        gRmlSavesOpen = true;
        resetRmlSaveSelection();
    }
    for (auto& row : manager.rows()) {
        if (row.id.empty()) {
            rows.push_back(grow_info(row.text, row.kind == SaveManager::Row::Error));
        } else {
            auto label = row.kind == SaveManager::Row::Slot ? "Export " + row.text : std::move(row.text);
            rows.push_back(grow_action(label, [id = std::move(row.id)] {
                if (rmlSaves().action(id)) fe10_saves_restart();
                resetRmlSaveSelection();
            }));
        }
    }
    if (manager.browsing()) fe10_rows_save_folders(rows);
}
#endif

void go(int page) {
#ifdef FE10_PRELAUNCH
    if (page == kNumPages - 1) gSel[page] = 0;
#endif
    gStack.push_back(gPage);
    gPage = page;
    sound("SFX_SYS_SELECT1");
}
#ifdef FE10_PRELAUNCH
void rowsAudio(GRows& r) {
    std::vector<std::string> values, labels;
    for (int percent = 0; percent <= 100; ++percent) {
        values.push_back(std::to_string(percent));
        labels.push_back(values.back() + "%");
    }
    auto applyLive = [&r](GRow row) {
        row.set = [set = std::move(row.set)](int value) {
            set(value);
            fe10_snd_output_apply_settings();
        };
        r.push_back(std::move(row));
    };
    auto master = grow_choice("Master volume", "audio.volume", std::move(values), std::move(labels),
                              "Adjust music, effects, and dialogue together.", "100");
    master.cur = std::clamp(fe10_setting_int("audio.volume", 100), 0, 100);
    master.slider = true;
    applyLive(std::move(master));
    applyLive(grow_toggle("Mute audio", "audio.mute", "Silence the game and keep your master volume setting."));
}

void rowsCloud(GRows& r) {
    static bool saveFailed;
    const char* unavailable = fe10_cloud_unavailable();
    auto row = grow_choice("Cloud saves", fe10::cloud::key, {"off", "icloud"}, {"Off", "On"},
                           unavailable ? unavailable : fe10::cloud::help);
    // Allow turning off a previously enabled setting even if the provider is unavailable.
    row.enabled = !unavailable || row.cur != 0;
    row.set = [](int v) {
        if (v && fe10_cloud_unavailable()) return;
        const std::string previous = fe10_setting(fe10::cloud::key, "off");
        fe10_setting_set(fe10::cloud::key, v ? "icloud" : "off");
        saveFailed = !fe10_settings_save();
        if (saveFailed) {
            fe10_setting_set(fe10::cloud::key, previous.c_str());
            fprintf(stderr, "fe10: cloud: could not save settings.ini\n");
        }
    };
    r.push_back(std::move(row));
    if (saveFailed) r.push_back(grow_info("Could not save settings.ini.", true));
    char status[128];
    fe10_cloud_status(status, sizeof status, nullptr, 0);
    r.push_back(grow_info(std::string("This session · ") + status));
}

void rowsLauncher(GRows& r) {
    r.push_back(grow_info("Unsaved progress will be lost.", true));
    r.push_back(grow_action("Keep playing", [] { fe10_mods_menu_toggle(); }));
    r.push_back(grow_action("End session and return", fe10_launcher_request));
}
#endif
void rowsMain(GRows& r) {
    auto sec = [&](int p, const char* help) {
        GRow s;
        s.kind = GRow::Section;
        s.label = kPages[p].title;
        s.help = help;
        s.act = [p] { go(p); };
        r.push_back(s);
    };
    sec(1, "Resolution, aspect ratio, anti-aliasing, texture filter, fullscreen and VSync.");
#ifdef FE10_PRELAUNCH
    sec(P_AUDIO, "Master volume and mute.");
#endif
    sec(2, "The texture categories, sharp fonts and button icons.");
    sec(3, "Hidden items, portraits, battle models, HD movies, other installed mods and the danger zone.");
    if (!fe10_modbuild_rebuild(nullptr).empty()) r.back().names = {"Rebuild"};
    sec(4, "Turbo, the speed of battles, enemy phases and level-ups, instant text and auto-advance.");
    sec(5, "Undo your last actions on the map, or save any moment of your turn and load it again later.");
    sec(7, "Change keys and buttons, arrow keys for the camera or the cursor, mouse.");
    sec(6, "How level-ups decide stat gains.");
#if !defined(FE10_IOS)
    const std::string update = fe10_update_value();
    sec(P_UPDATES, update.empty() ? "Look for a newer version of the game and install it."
                                  : "There is a newer version of the game: see what is new and install it.");
    if (!update.empty()) r.back().names = {update};
#endif
#if !defined(FE10_IOS)
    sec(P_SAVES, "Export your saves to files and import saves (also from Dolphin or a Wii).");
#endif
#if defined(FE10_IOS)
    sec(P_TOUCH, "On-screen touch controls.");
#else
    if (fe10_touch_enabled()) sec(P_TOUCH, "On-screen touch controls.");
#endif
#ifdef FE10_PRELAUNCH
    sec(P_CLOUD, "Sync saves in the next game session.");
    if (fe10_launcher_available()) sec(kNumPages - 1, "End this session and return to the launcher.");
#endif
    r.push_back(grow_action("Advanced View", [] {
        gClassic = true;
        sound("SFX_SYS_SELECT1");
    }, "Open the ImGui settings and debug tools."));
}

void rowsControls(GRows& r) {
    GRows c;
    fe10_rows_controls(c);
    /* the toggles, then the bindings page, then the notes */
    size_t k = 0;
    while (k < c.size() && c[k].kind != GRow::Info) r.push_back(c[k++]);
    GRow s;
    s.kind = GRow::Section;
    s.label = "Button Bindings";
    s.help = "Keys and controller buttons for every action, including this menu.";
    s.act = [] { go(P_BINDINGS); };
    r.push_back(s);
    for (; k < c.size(); k++) r.push_back(c[k]);
}

/* ------------------------------------------------------------------ open / close */

void closeMenu() {
    if (fe10_mods_menu_open()) fe10_mods_menu_toggle();
}

bool edge(uint32_t now, int a) { return (now & (1u << a)) && !(gPrev & (1u << a)); }

/* page FE10_MENU_PAGE=<title> at open (screenshots) */
void envPage() {
    const char* p = getenv("FE10_MENU_PAGE");
    if (!p || !*p) return;
    for (int i = 1; i < kNumPages; i++)
        if (strcasecmp(kPages[i].title, p) == 0) {
            gStack.assign(1, P_MAIN);
            gPage = i;
        }
}

bool selectable(const GRow& r) { return r.kind != GRow::Info || r.scroll; }
int firstSel(const GRows& rows) {
    for (int i = 0; i < (int)rows.size(); i++)
        if (selectable(rows[i])) return i;
    return 0;
}
int step(const GRows& rows, int sel, int d) {
    int n = (int)rows.size();
    for (int k = 1; k <= n; k++) {
        int i = ((sel + d * k) % n + n) % n;
        if (selectable(rows[i])) return i;
    }
    return sel;
}

/* change the value of a row by d (-1/+1); returns true if something happened */
bool change(GRow& r, int d) {
    if (!r.enabled) return false;
    if (r.kind == GRow::Toggle) {
        int v = d > 0 ? 1 : 0;
        if (d == 0) v = !r.cur;
        if (v == r.cur) return false;
        if (r.set) r.set(v);
        return true;
    }
    if (r.kind == GRow::Choice && !r.names.empty()) {
        int n = (int)r.names.size();
        int v = d == 0 ? (r.cur + 1) % n : std::clamp(r.cur + d, 0, n - 1);
        if (v == r.cur) return false;
        if (r.set) r.set(v);
        return true;
    }
    if (r.kind == GRow::Binding) {
        int v = std::clamp(r.cur + d, 0, 1);
        if (v == r.cur) return false;
        if (r.set) r.set(v | 0x10);   /* column change only */
        return true;
    }
    return false;
}
void activate(GRow& r) {
    if (!r.enabled) {
        sound("SFX_SYS_MISS1");
        return;
    }
    switch (r.kind) {
    case GRow::Section:
    case GRow::Action:
        if (r.act) r.act();
        break;
    case GRow::Toggle:
    case GRow::Choice:
        if (!r.slider && change(r, 0)) sound("SFX_SYS_SELECT1");
        break;
    case GRow::Binding:
        if (r.set) r.set(r.cur);
        sound("SFX_SYS_SELECT1");
        break;
    default:
        break;
    }
}
void back() {
#ifdef FE10_PRELAUNCH
    if (gRmlSavesOpen && rmlSaves().back()) {
        if (!rmlSaves().busy()) {
            resetRmlSaveSelection();
            sound("SFX_SYS_CANCEL1");
        }
        return;
    }
#endif
    sound("SFX_SYS_CANCEL1");
    if (gStack.empty()) {
        closeMenu();
        return;
    }
    gPage = gStack.back();
    gStack.pop_back();
}

/* ------------------------------------------------------------------ frame */

struct Layout {
    float u, x0, y0, x1, y1;   /* panel */
    float rowTop, rowBot;      /* scrolling area */
    float sc, rowH, helpY;
};

constexpr float kPanelW = 520.f, kTextSc = 1.05f, kValueMax = 0.45f;   /* widest panel, menu text, share of the values */
float valueW(const GRows& rows, float sc, float u, float panelW) {
    float w = 0;
    for (const GRow& r : rows)
        if (r.kind != GRow::Info && r.kind != GRow::Binding)
            for (const std::string& n : r.names) w = std::max(w, textW(toGame(n), sc));
    return std::clamp(w + 48 * u, panelW * 0.22f, panelW * kValueMax);
}
/* FE10_TRACE_MENU: names, values and help texts of every page that do not fit (the panel is 520 units
   wide in 16:9 and 4:3; the numbers are those of drawAndHandle) */
void traceCut() {
    const float W = kPanelW, sc = kTextSc;
    int n = 0;
    auto cut = [&](int p, const char* what, const std::string& t, float over) {
        fprintf(stderr, "fe10-menu: cut [%s] %s (+%.0f): %s\n", kPages[p].title, what, over, t.c_str());
        n++;
    };
    for (int p = 0; p < kNumPages; p++) {
        GRows rows;
        kPages[p].build(rows);
        const float valW = valueW(rows, sc, 1.f, W);
        for (const GRow& r : rows) {
            if (size_t k = wrapText(toGame(r.help), 0.92f, W - 70.f).size(); k > 3) cut(p, "help", r.help, k - 3.f);
            if (r.kind == GRow::Info) continue;
            const float lw = W - 84.f - (r.names.empty() ? 0.f : valW + 10.f);
            if (float w = textW(toGame(r.label), sc); w > lw) cut(p, "name", r.label, w - lw);
            for (const std::string& v : r.names)
                if (float w = textW(toGame(v), sc); w > valW - 26.f) cut(p, "value", r.label + " = " + v, w - valW + 26.f);
        }
    }
    fprintf(stderr, "fe10-menu: %d texts do not fit\n", n);
}

GRows buildRows(int& selected, void (*build)(GRows&)) {
    GRows rows;
    build(rows);
    if (rows.empty()) rows.push_back(grow_info("(nothing here)"));
    for (int i = 0; i < (int)rows.size(); i++)
        if (rows[i].focus) selected = i, gFocused = true;
    if (selected < 0 || selected >= (int)rows.size() || !selectable(rows[selected])) selected = firstSel(rows);
    return rows;
}

/* Cancel / Back: a row may claim it (a question shown in place of the page), else leave the page. */
void dismiss(GRows& rows) {
    for (GRow& r : rows)
        if (r.dismiss && r.act) return r.act();
    back();
}

/* Both renderers use the game's input actions and directional repeat. */
bool handleKeys(GRows& rows, int& sel, bool mouseClick) {
    uint32_t now = fe10_input_actions();
    if (gAnim == 0) gPrev = now;   /* whatever opened the menu is not a press inside it */
    int dir = 0;
    {
        static const int kDirs[4] = {FE10_ACT_UP, FE10_ACT_DOWN, FE10_ACT_LEFT, FE10_ACT_RIGHT};
        int held = -1;
        for (int a : kDirs)
            if (now & (1u << a)) held = a;
        for (int a : kDirs)
            if (edge(now, a)) held = a, gRepeatAct = a, gRepeatFrames = 0, dir = a + 1;
        if (!dir && held >= 0 && held == gRepeatAct) {
            gRepeatFrames++;
            if (gRepeatFrames >= 20 && (gRepeatFrames - 20) % 5 == 0) dir = held + 1;
        }
        if (held < 0) gRepeatAct = -1;
    }
    int oldSel = sel;
    if (dir == FE10_ACT_UP + 1) sel = step(rows, sel, -1);
    else if (dir == FE10_ACT_DOWN + 1) sel = step(rows, sel, 1);
    else if (dir == FE10_ACT_LEFT + 1 || dir == FE10_ACT_RIGHT + 1) {
        if (change(rows[sel], dir == FE10_ACT_LEFT + 1 ? -1 : 1)) sound("SFX_SYS_CURSOR_WINDOW_MOVE1");
    }
    if (edge(now, FE10_ACT_CANCEL)) dismiss(rows);
    else if (edge(now, FE10_ACT_CONFIRM) && !mouseClick) activate(rows[sel]);
    if (sel != oldSel) sound("SFX_SYS_CURSOR_WINDOW_MOVE1");
    gPrev = now;
    return sel != oldSel;
}

#ifdef FE10_PRELAUNCH
GRows buildRmlRows(int& selected) {
    if (gPage == P_SAVES) return buildRows(selected, rowsRmlSaves);
    gRmlSavesOpen = false;
    return buildRows(selected, kPages[gPage].build);
}

void rmlFrame() {
    namespace view = fe10::ui::game_settings;
    const int oldPage = gPage;
    int& sel = gSel[oldPage];
    auto rows = buildRmlRows(sel);
    auto pointer = view::takePointerInput();
    // A native dialog may have been dismissed with Confirm. Drop its input
    // before showing the next set of actions, especially import confirmation.
    if (gRmlSaveRowsChanged) gPrev = fe10_input_actions();
    const bool reveal = !gRmlSaveRowsChanged && handleKeys(rows, sel, pointer.primary);
    if (!gRmlSaveRowsChanged && gPage == oldPage && fe10_mods_menu_open() && !gClassic) {
        if (pointer.back) {
            dismiss(rows);
        } else if (pointer.slid >= 0 && pointer.slid < (int)rows.size() && rows[pointer.slid].slider) {
            auto& row = rows[pointer.slid];
            const int value = std::clamp(pointer.value, 0, (int)row.names.size() - 1);
            const bool moved = row.enabled && value != row.cur && row.set;
            if (moved) {
                row.set(value);
                row.cur = value; // Shown this frame; a stale value would pull the slider back mid-drag.
            }
            if (moved || pointer.slid != sel) sound("SFX_SYS_CURSOR_WINDOW_MOVE1");
            sel = pointer.slid;
        } else {
            const int hit = pointer.clicked >= 0 ? pointer.clicked : pointer.hover;
            if (hit >= 0 && hit < (int)rows.size() && selectable(rows[hit])) {
                if (hit != sel) sound("SFX_SYS_CURSOR_WINDOW_MOVE1");
                sel = hit;
                if (pointer.clicked >= 0) {
                    auto& row = rows[sel];
                    if (row.enabled && pointer.direction && row.kind == GRow::Binding) {
                        if (row.set) row.set(pointer.direction < 0 ? 0 : 1);
                        sound("SFX_SYS_SELECT1");
                    } else if (pointer.direction && (row.kind == GRow::Choice || row.kind == GRow::Toggle)) {
                        if (change(row, pointer.direction)) sound("SFX_SYS_CURSOR_WINDOW_MOVE1");
                    } else {
                        activate(row);
                    }
                }
            }
        }
    }
    if (!fe10_mods_menu_open() || gClassic) {
        view::hide();
        gRmlSavesOpen = false;
        gRmlSaveRowsChanged = false;
        return;
    }
    int& selected = gSel[gPage];
    if (gPage != oldPage || gRmlSaveRowsChanged) rows = buildRmlRows(selected);
    view::show(gPage, kPages[gPage].title, gStack.empty(), rows, selected,
               std::exchange(gFocused, false) || reveal, gRmlSaveRowsChanged);
    gRmlSaveRowsChanged = false;
}
#endif

/* input: false = draw only (the frame in which a page was opened or left: the new page is drawn
   right away, so the menu never misses a frame and does not flicker) */
void drawAndHandle(bool drawUi, bool input = true) {
    int oldPage = gPage;
    int& sel = gSel[gPage];
    auto rows = buildRows(sel, kPages[gPage].build);
    ImGuiIO& io = ImGui::GetIO();
    /* the page changed by this frame's input: draw the new one in the same frame */
    auto redraw = [&] {
        if (fe10_mods_menu_open() && !gClassic) drawAndHandle(drawUi, false);
    };
    if (input) {
        handleKeys(rows, sel, io.MouseDown[0] || io.MouseReleased[0]);
        if (gPage != oldPage) return redraw();
        if (!fe10_mods_menu_open() || gClassic) return;
    }

    /* ---- layout ---- */
    ImVec2 ds = io.DisplaySize;
    float ar = ds.x / std::max(ds.y, 1.f);
    int asp = fe10_present_aspect();
    float want = asp == FE10_ASPECT_16_9 ? 16.f / 9.f : asp == FE10_ASPECT_4_3 ? 4.f / 3.f : ar;
    float picW = std::min(ds.x, ds.y * want), picH = picW / want;
    float u = picH / 448.f;
    Layout L;
    L.u = u;
    float wU = std::min(picW / u - 56.f, kPanelW);
    float hU = std::min(picH / u - 36.f, 420.f);
    L.x0 = (ds.x - wU * u) * 0.5f;
    L.x1 = L.x0 + wU * u;
    L.y0 = (ds.y - hU * u) * 0.5f;
    L.y1 = L.y0 + hU * u;
    L.sc = u * kTextSc;                 /* menu text: system font a bit larger, like the map menu */
    L.rowH = gFont.lineH * L.sc + 6 * u;
    float titleY = L.y0 + 24 * u;
    L.rowTop = titleY + gFont.lineH * u * 1.35f + 10 * u;
    float helpSc = u * 0.92f;
    float helpLines = 3;   /* three lines: the longer help texts (danger zone button, generator) fit */
    L.helpY = L.y1 - 50 * u - helpLines * gFont.lineH * helpSc;
    L.rowBot = L.helpY - 8 * u;
    float labelX = L.x0 + 50 * u, valR = L.x1 - 34 * u;
    /* value column: as wide as the longest value of the page (plus the arrows) */
    float valW = valueW(rows, L.sc, u, L.x1 - L.x0);
    for (const GRow& r : rows)
        if (r.kind == GRow::Binding) valW = (L.x1 - L.x0) * 0.42f;

    /* row heights (wrapped notes take several lines) */
    std::vector<std::vector<std::string>> lines(rows.size());
    std::vector<float> rh(rows.size());
    for (size_t i = 0; i < rows.size(); i++) {
        const GRow& r = rows[i];
        std::string g = toGame(r.label);
        if (r.kind == GRow::Info) {
            float isc = u * 0.95f;
            lines[i] = r.wrap || textW(g, isc) > (valR - labelX) ? wrapText(g, isc, valR - labelX) : std::vector<std::string>{g};
            rh[i] = lines[i].size() * gFont.lineH * isc + 3 * u;
        } else {
            lines[i] = {g};
            rh[i] = L.rowH;
        }
    }
    /* scroll so the selection is visible */
    float area = L.rowBot - L.rowTop;
    float total = 0;
    std::vector<float> ry(rows.size());
    for (size_t i = 0; i < rows.size(); i++) ry[i] = total, total += rh[i];
    float& scroll = gScroll[gPage];
    float selTop = ry[sel], selBot = ry[sel] + rh[sel];
    /* keep the notes right below the selection in view too */
    for (int k = sel + 1; k < (int)rows.size() && !selectable(rows[k]) && selBot - selTop < area * 0.5f; k++) selBot += rh[k];
    if (sel == firstSel(rows)) selTop = 0;   /* show the notes above the first entry */
    if (selTop < scroll) scroll = selTop;
    if (selBot > scroll + area) scroll = selBot - area;
    scroll = std::clamp(scroll, 0.f, std::max(0.f, total - area));

    /* ---- mouse: hover selects, click activates, arrows step, wheel scrolls ---- */
    if (input) {
    ImVec2 mp = io.MousePos;
    if (gAnim == 0) gLastMouseX = mp.x, gLastMouseY = mp.y;   /* a resting pointer selects nothing */
    /* a pointer that only becomes known (outside the window until now) has not moved */
    bool known = mp.x > -1e6f && gLastMouseX > -1e6f;
    bool moved = known && (mp.x != gLastMouseX || mp.y != gLastMouseY);
    gLastMouseX = mp.x, gLastMouseY = mp.y;
    int hover = -1;
    if (mp.x >= L.x0 && mp.x <= L.x1 && mp.y >= L.rowTop && mp.y <= L.rowBot)
        for (size_t i = 0; i < rows.size(); i++) {
            float t = L.rowTop + ry[i] - scroll;
            if (mp.y >= t && mp.y < t + rh[i] && selectable(rows[i])) hover = (int)i;
        }
    if (hover >= 0 && moved && hover != sel) {
        sel = hover;
        sound("SFX_SYS_CURSOR_WINDOW_MOVE1");
    }
    if (io.MouseClicked[0]) {
        if (hover >= 0) {
            GRow& r = rows[hover];
            sel = hover;
            bool onLeft = mp.x >= valR - valW - 20 * u && mp.x < valR - valW * 0.5f;
            bool onRight = mp.x >= valR - valW * 0.5f && mp.x <= valR + 20 * u;
            if ((r.kind == GRow::Choice || r.kind == GRow::Toggle) && (onLeft || onRight)) {
                if (change(r, onLeft ? -1 : 1)) sound("SFX_SYS_CURSOR_WINDOW_MOVE1");
            } else if (r.kind == GRow::Binding && (onLeft || onRight)) {
                if (r.set) r.set(onLeft ? 0 : 1);
                sound("SFX_SYS_SELECT1");
            } else {
                activate(r);
            }
        } else if (mp.y > L.y1 || mp.y < L.y0 || mp.x < L.x0 || mp.x > L.x1) {
            /* click outside the window: nothing (Cancel / right click goes back) */
        }
    }
    if (io.MouseWheel != 0.f && mp.x >= L.x0 && mp.x <= L.x1) {
        int d = io.MouseWheel > 0 ? -1 : 1;
        int ns = step(rows, sel, d);
        if (ns != sel) sel = ns, sound("SFX_SYS_CURSOR_WINDOW_MOVE1");
    }
    if (gPage != oldPage) return redraw();
    }
    if (!drawUi || !fe10_mods_menu_open() || gClassic) return;

    /* ---- draw ---- */
    gDrawn = true;
    static bool sCut = getenv("FE10_TRACE_MENU") != nullptr;
    if (sCut) sCut = false, traceCut();
    ImDrawList* dl = ImGui::GetForegroundDrawList();
    float fade = std::min(1.f, (gAnim + 1) / 8.f);
    dl->AddRectFilled(ImVec2(0, 0), ds, IM_COL32(0, 0, 0, (int)(110 * fade)));
    float slide = (1.f - fade) * 12 * u;
    L.y0 += slide, L.y1 += slide, L.rowTop += slide, L.rowBot += slide, L.helpY += slide, titleY += slide;
    frame(dl, L.x0, L.y0, L.x1, L.y1, u);

    const ImU32 kWhite = IM_COL32(255, 255, 255, 255), kGrey = IM_COL32(150, 146, 138, 255),
                kGold = IM_COL32(246, 226, 160, 255), kWarn = IM_COL32(255, 196, 110, 255), kDim = IM_COL32(200, 196, 188, 255);
    /* title */
    {
        std::string t = toGame(kPages[gPage].title);
        float tsc = u * 1.35f;
        text(dl, (L.x0 + L.x1) * 0.5f - textW(t, tsc) * 0.5f, titleY, tsc, t, kGold);
        float ly = L.rowTop - 5 * u;
        dl->AddLine(ImVec2(L.x0 + 30 * u, ly), ImVec2(L.x1 - 30 * u, ly), IM_COL32(200, 190, 170, 90), std::max(1.f, u * 0.8f));
    }
    dl->PushClipRect(ImVec2(L.x0, L.rowTop - 2 * u), ImVec2(L.x1, L.rowBot + 2 * u), true);
    for (size_t i = 0; i < rows.size(); i++) {
        const GRow& r = rows[i];
        float top = L.rowTop + ry[i] - scroll;
        if (top < L.rowTop - 1 * u || top + rh[i] > L.rowBot + 1 * u) continue;   /* whole rows only */
        bool on = (int)i == sel;
        if (r.kind == GRow::Info) {
            float isc = u * 0.95f;
            for (size_t k = 0; k < lines[i].size(); k++)
                text(dl, labelX, top + k * gFont.lineH * isc, isc, lines[i][k], r.warn ? kWarn : on ? kWhite : kGrey);
            continue;
        }
        if (on) bar(dl, L.x0 + 30 * u, top, L.x1 - 16 * u, top + L.rowH, IM_COL32(255, 255, 255, 70));
        float ty = top + (L.rowH - gFont.lineH * L.sc) * 0.5f;
        ImU32 lc = !r.enabled ? kGrey : kWhite;
        float lw = r.names.empty() ? valR - labelX
                   : valR - labelX - valW - (r.kind == GRow::Binding ? 64 : 10) * u;
        text(dl, labelX, ty, L.sc, ellipsize(lines[i][0], L.sc, lw), lc);
        /* value */
        if (r.kind == GRow::Toggle || r.kind == GRow::Choice) {
            std::string v = toGame(r.cur >= 0 && r.cur < (int)r.names.size() ? r.names[r.cur] : "");
            v = ellipsize(v, L.sc, valW - 26 * u);
            float vw = textW(v, L.sc);
            float cx = valR - valW * 0.5f;
            text(dl, cx - vw * 0.5f, ty, L.sc, v, !r.enabled ? kGrey : on ? kGold : kDim);
            if (on && r.enabled) {   /* arrows like the game's option screen */
                float ay = top + L.rowH * 0.5f, as = 5 * u;
                int n = (int)r.names.size();
                bool canL = r.kind == GRow::Toggle ? r.cur > 0 : r.cur > 0;
                bool canR = r.kind == GRow::Toggle ? r.cur < 1 : r.cur < n - 1;
                ImU32 ac = IM_COL32(246, 226, 160, 255), off = IM_COL32(246, 226, 160, 60);
                float lx = valR - valW + 4 * u, rx = valR - 4 * u;
                dl->AddTriangleFilled(ImVec2(lx, ay), ImVec2(lx + as * 1.4f, ay - as), ImVec2(lx + as * 1.4f, ay + as), canL ? ac : off);
                dl->AddTriangleFilled(ImVec2(rx, ay), ImVec2(rx - as * 1.4f, ay - as), ImVec2(rx - as * 1.4f, ay + as), canR ? ac : off);
            }
        } else if (r.kind == GRow::Binding) {
            float cw = (valW + 60 * u) * 0.5f;
            for (int c = 0; c < 2; c++) {
                float cx0 = valR - (2 - c) * cw;
                std::string v = ellipsize(toGame(c < (int)r.names.size() ? r.names[c] : ""), u * 0.95f, cw - 8 * u);
                bool cs = on && r.cur == c;
                if (cs) dl->AddRect(ImVec2(cx0 + 1 * u, top + 2 * u), ImVec2(cx0 + cw - 2 * u, top + L.rowH - 2 * u),
                                    IM_COL32(246, 226, 160, 160), 3 * u, 0, std::max(1.f, u));
                text(dl, cx0 + (cw - textW(v, u * 0.95f)) * 0.5f, ty + 1.5f * u, u * 0.95f, v, cs ? kGold : kDim);
            }
        } else if (!r.names.empty()) {   /* Section / Action with a value: right-aligned */
            const float right = valR - (r.kind == GRow::Section ? 16 : 4) * u;
            const std::string v = ellipsize(toGame(r.names[0]), L.sc, valW - 26 * u);
            text(dl, right - textW(v, L.sc), ty, L.sc, v, !r.enabled ? kGrey : on ? kGold : kDim);
        }
        if (r.kind == GRow::Section) {
            float ay = top + L.rowH * 0.5f, as = 4.5f * u, rx = valR - 4 * u;
            dl->AddTriangleFilled(ImVec2(rx, ay), ImVec2(rx - as * 1.3f, ay - as), ImVec2(rx - as * 1.3f, ay + as),
                                  on ? kGold : IM_COL32(200, 190, 170, 120));
        }
        /* the gauntlet, bobbing like the game's */
        if (on && gArt.hand) {
            float hs = 40 * u;   /* the texture at the game's own size (40x40) */
            float bob = std::sin(gAnim * 0.16f) * 2.5f * u;
            float hx = L.x0 + 2 * u + bob, hy = top + L.rowH * 0.5f - hs * 0.42f;
            img(dl, gArt.hand, hx, hy, hx + hs, hy + hs, 0, 0, 40, 40);
        }
    }
    dl->PopClipRect();
    /* scroll marks */
    if (scroll > 0.5f) {
        float cx = (L.x0 + L.x1) * 0.5f, y = L.rowTop - 2 * u;
        dl->AddTriangleFilled(ImVec2(cx, y - 5 * u), ImVec2(cx - 6 * u, y + 1 * u), ImVec2(cx + 6 * u, y + 1 * u), kGold);
    }
    if (scroll < total - area - 0.5f) {
        float cx = (L.x0 + L.x1) * 0.5f, y = L.rowBot + 2 * u;
        dl->AddTriangleFilled(ImVec2(cx, y + 5 * u), ImVec2(cx - 6 * u, y - 1 * u), ImVec2(cx + 6 * u, y - 1 * u), kGold);
    }
    /* help text of the selection */
    {
        float ly = L.helpY - 4 * u;
        dl->AddLine(ImVec2(L.x0 + 30 * u, ly), ImVec2(L.x1 - 30 * u, ly), IM_COL32(200, 190, 170, 90), std::max(1.f, u * 0.8f));
        const GRow& r = rows[sel];
        std::vector<std::string> hl = wrapText(toGame(r.help), helpSc, L.x1 - L.x0 - 70 * u);
        for (size_t k = 0; k < hl.size() && k < (size_t)helpLines; k++)
            text(dl, L.x0 + 35 * u, L.helpY + k * gFont.lineH * helpSc, helpSc, hl[k], kDim);
    }
    /* button hints, as in the game's help bars */
    {
        const GRow& r = rows[sel];
        std::vector<Hint> hs;
        hs.push_back({H_SELECT, "Select"});
        if (r.kind == GRow::Choice || r.kind == GRow::Toggle) hs.push_back({H_CHANGE, "Change"});
        if (r.kind == GRow::Binding) hs.push_back({H_CHANGE, "Keys/Pad"});
        hs.push_back({H_BACK, gStack.empty() ? "Close" : "Back"});
        if (r.kind != GRow::Info) hs.push_back({H_CONFIRM, r.kind == GRow::Binding ? "Change" : "Confirm"});
        drawHints(dl, hs, (L.x0 + L.x1) * 0.5f, L.y1 - 44 * u, 20 * u, u * 0.9f, 12 * u, L.x1 - L.x0 - 60 * u);
    }
}

} // namespace

/* ------------------------------------------------------------------ row helpers */

void fe10_gamemenu_bindings() { go(P_BINDINGS); }
bool fe10_gamemenu_value_fits(const std::string& text) {
    return textW(toGame(text), kTextSc) <= kPanelW * kValueMax - 26.f;
}

GRow grow_info(const std::string& t, bool warn) {
    GRow r;
    r.kind = GRow::Info;
    r.label = t;
    r.warn = warn;
    r.wrap = true;
    return r;
}
GRow grow_toggle(const std::string& label, const char* key, const std::string& help, int def) {
    GRow r;
    r.kind = GRow::Toggle;
    r.label = label;
    r.names = {"Off", "On"};
    r.cur = fe10_setting_bool(key, def) ? 1 : 0;
    std::string k = key;
    r.set = [k](int v) {
        fe10_setting_set(k.c_str(), v ? "on" : "off");
        fe10_settings_save();
        fe10_mods_settings_changed();
    };
    r.help = help;
    return r;
}
GRow grow_choice(const std::string& label, const char* key, std::vector<std::string> vals, std::vector<std::string> names,
                 const std::string& help, const char* def) {
    GRow r;
    r.kind = GRow::Choice;
    r.label = label;
    std::string cur = fe10_setting(key, def ? def : vals.empty() ? "" : vals[0].c_str());
    r.cur = 0;
    for (size_t i = 0; i < vals.size(); i++)
        if (vals[i] == cur) r.cur = (int)i;
    r.names = std::move(names);
    std::string k = key;
    r.set = [k, vals](int i) {
        if (i < 0 || i >= (int)vals.size()) return;
        fe10_setting_set(k.c_str(), vals[i].c_str());
        fe10_settings_save();
        fe10_mods_settings_changed();
    };
    r.help = help;
    return r;
}
GRow grow_action(const std::string& label, std::function<void()> act, const std::string& help) {
    GRow r;
    r.kind = GRow::Action;
    r.label = label;
    r.act = std::move(act);
    r.help = help;
    return r;
}


/* ------------------------------------------------------------------ small list window / message */

namespace {
bool popupArt() {
    if (!ImGui::GetCurrentContext()) return false;
    if (!gArt.loaded || gArt.sig != texSignature()) loadArt();
    return gArt.loaded && gFont.ok;
}
struct PicBox { float u, w, h, ox, oy; };
PicBox picBox() {
    ImVec2 ds = ImGui::GetIO().DisplaySize;
    float ar = ds.x / std::max(ds.y, 1.f);
    int asp = fe10_present_aspect();
    float want = asp == FE10_ASPECT_16_9 ? 16.f / 9.f : asp == FE10_ASPECT_4_3 ? 4.f / 3.f : ar;
    float picW = std::min(ds.x, ds.y * want), picH = picW / want;
    return {picH / 448.f, picW, picH, (ds.x - picW) * 0.5f, (ds.y - picH) * 0.5f};
}
/* pictures of list entries; without one the entry stays empty until fe10_gamemenu_picture_changed */
std::map<std::string, Tex> gPictures;
const Tex* popupPicture(const GPopup& p, const std::string& key) {
    if (key.empty() || !p.load) return nullptr;
    auto it = gPictures.find(key);
    if (it == gPictures.end()) {
        Tex t;
        std::vector<uint8_t> png;
        if (p.load(key, png))
            if (SDL_Surface* s = SDL_LoadPNG_IO(SDL_IOFromConstMem(png.data(), png.size()), true)) {
                t.w = s->w, t.h = s->h;
                t.id = uploadSurface(s);
            }
        it = gPictures.emplace(key, t).first;
    }
    return it->second ? &it->second : nullptr;
}
} // namespace

void fe10_gamemenu_picture_changed(const std::string& key) { gPictures.erase(key); }

std::vector<uint8_t> fe10_small_png(const uint8_t* rgba, unsigned sw, unsigned sh, unsigned w, unsigned h) {
    std::vector<uint8_t> out;
    if (!sw || !sh) return out;
    const float k = std::min(1.f, std::min((float)w / sw, (float)h / sh));
    w = std::max(1u, (unsigned)(sw * k + 0.5f)), h = std::max(1u, (unsigned)(sh * k + 0.5f));
    std::vector<uint8_t> px((size_t)w * h * 3);
    for (unsigned y = 0; y < h; y++)
        for (unsigned x = 0; x < w; x++) {
            const unsigned x0 = x * sw / w, x1 = std::max(x0 + 1, (x + 1) * sw / w), y0 = y * sh / h, y1 = std::max(y0 + 1, (y + 1) * sh / h);
            uint64_t sum[3] = {};
            for (unsigned yy = y0; yy < y1; yy++)
                for (unsigned xx = x0; xx < x1; xx++)
                    for (int c = 0; c < 3; c++) sum[c] += rgba[((size_t)yy * sw + xx) * 4 + c];
            for (int c = 0; c < 3; c++) px[((size_t)y * w + x) * 3 + c] = (uint8_t)(sum[c] / ((uint64_t)(x1 - x0) * (y1 - y0)));
        }
    SDL_Surface* s = SDL_CreateSurfaceFrom((int)w, (int)h, SDL_PIXELFORMAT_RGB24, px.data(), (int)w * 3);
    SDL_IOStream* io = SDL_IOFromDynamicMem();
    if (s && io && SDL_SavePNG_IO(s, io, false)) {
        const Sint64 n = SDL_TellIO(io);
        const void* d = SDL_GetPointerProperty(SDL_GetIOProperties(io), SDL_PROP_IOSTREAM_DYNAMIC_MEMORY_POINTER, nullptr);
        if (d && n > 0) out.assign((const uint8_t*)d, (const uint8_t*)d + n);
    }
    if (io) SDL_CloseIO(io);
    if (s) SDL_DestroySurface(s);
    return out;
}

GPopupResult fe10_gamemenu_popup(const GPopup& p) {
    GPopupResult res;
    if (!popupArt()) return res;
    ImGuiIO& io = ImGui::GetIO();
    ImVec2 ds = io.DisplaySize;
    PicBox pb = picBox();
    float u = pb.u;
    const ImU32 kWhite = IM_COL32(255, 255, 255, 255), kGrey = IM_COL32(150, 146, 138, 255),
                kGold = IM_COL32(246, 226, 160, 255), kWarn = IM_COL32(255, 196, 110, 255), kDim = IM_COL32(200, 196, 188, 255);
    float sc = u * 1.0f;
    bool tall = false;
    for (const GPopupItem& it : p.items) tall |= !it.sub.empty();
    const float shotW = 80 * u, shotH = 45 * u, subSc = sc * 0.85f, textX = tall ? shotW + 12 * u : 0;
    float rowH = tall ? shotH + 5 * u : gFont.lineH * sc + 6 * u;
    float noteSc = u * 0.9f, noteH = gFont.lineH * noteSc + 2 * u;
    int n = (int)p.items.size();
    int vis = std::max(1, std::min(p.rows, n));
    float wU = (float)p.width;
    if (p.fit)
        for (const GPopupItem& it : p.items)
            wU = std::max(wU, (std::max(textW(toGame(it.label), sc), textW(toGame(it.sub), subSc)) + textX) / u + 84);
    const std::string title = toGame(p.title);
    float titleSc = u * 1.25f;
    if (p.fit) wU = std::min(std::max(wU, textW(title, titleSc) / u + 76), 600.f);
    wU = std::min(wU, pb.w / u - 40.f);
    if (const float tw = textW(title, titleSc), room = (wU - 60) * u; tw > room) titleSc *= room / tw;
    std::vector<std::string> help = p.help.empty() ? std::vector<std::string>{} : wrapText(toGame(p.help), noteSc, (wU - 70) * u);
    if (help.size() > 3) help.resize(3);
    const Tex* big = popupPicture(p, p.big);
    const float bigW = 208 * u, bigH = big ? 117 * u : 0, bigGap = big ? bigH + 8 * u : 0;
    float titleH = gFont.lineH * u * 1.25f + 14 * u;
    float hU = 24 + titleH / u + (bigGap + vis * rowH) / u + 8 + (p.notes.size() + help.size()) * noteH / u + 6 + 22 + 30;
    hU = std::min(hU, pb.h / u - 30.f);
    float x0 = pb.ox + (pb.w - wU * u) * 0.5f, y0 = pb.oy + (pb.h - hU * u) * 0.5f;
    float x1 = x0 + wU * u, y1 = y0 + hU * u;
    float fade = std::min(1.f, (p.anim + 1) / 6.f);
    y0 += (1.f - fade) * 10 * u, y1 += (1.f - fade) * 10 * u;
    ImDrawList* dl = ImGui::GetForegroundDrawList();
    dl->AddRectFilled(ImVec2(0, 0), ds, IM_COL32(0, 0, 0, (int)(70 * fade)));
    frame(dl, x0, y0, x1, y1, u);
    float titleY = y0 + 22 * u;
    text(dl, (x0 + x1) * 0.5f - textW(title, titleSc) * 0.5f, titleY, titleSc, title, kGold);
    float rowTop = titleY + titleH - 8 * u;
    dl->AddLine(ImVec2(x0 + 30 * u, rowTop - 4 * u), ImVec2(x1 - 30 * u, rowTop - 4 * u), IM_COL32(200, 190, 170, 90), std::max(1.f, u * 0.8f));
    auto shot = [&](const Tex* t, float px, float py, float w, float h) {
        dl->AddRectFilled(ImVec2(px - u, py - u), ImVec2(px + w + u, py + h + u), IM_COL32(200, 190, 170, 90));
        dl->AddRectFilled(ImVec2(px, py), ImVec2(px + w, py + h), IM_COL32(12, 8, 14, 255));
        if (!t) return;
        const float k = std::min(w / t->w, h / t->h), tw = t->w * k, th = t->h * k;
        img(dl, *t, px + (w - tw) * 0.5f, py + (h - th) * 0.5f, px + (w + tw) * 0.5f, py + (h + th) * 0.5f, 0, 0, (float)t->w, (float)t->h);
    };
    if (big) shot(big, (x0 + x1 - bigW) * 0.5f, rowTop + u, bigW, bigH), rowTop += bigGap;
    int first = std::clamp(p.sel - vis / 2, 0, std::max(0, n - vis));
    float labelX = x0 + 46 * u, tagR = x1 - 34 * u;
    ImVec2 mp = io.MousePos;
    dl->PushClipRect(ImVec2(x0, rowTop - 2 * u), ImVec2(x1, rowTop + vis * rowH + 2 * u), true);
    for (int k = 0; k < vis; k++) {
        int i = first + k;
        if (i >= n) break;
        const GPopupItem& it = p.items[i];
        float top = rowTop + k * rowH;
        bool on = i == p.sel;
        if (io.MouseClicked[0] && mp.x >= x0 && mp.x <= x1 && mp.y >= top && mp.y < top + rowH) res.clicked = i;
        if (on) bar(dl, x0 + 28 * u, top, x1 - 14 * u, top + rowH, IM_COL32(255, 255, 255, 70));
        float ty = top + (rowH - gFont.lineH * sc) * 0.5f;
        std::string tag = toGame(it.tag);
        float tw = tag.empty() ? 0.f : textW(tag, sc * 0.9f) + 10 * u;
        float lx = labelX;
        if (!it.sub.empty()) {
            shot(popupPicture(p, it.picture), labelX, top + (rowH - shotH) * 0.5f, shotW, shotH);
            lx += textX;
            ty = top + (rowH - gFont.lineH * (sc + subSc) - 2 * u) * 0.5f;
            text(dl, lx, ty + gFont.lineH * sc + 2 * u, subSc, ellipsize(toGame(it.sub), subSc, tagR - lx), on ? kDim : kGrey);
        }
        text(dl, lx, ty, sc, ellipsize(toGame(it.label), sc, tagR - lx - tw), it.dim ? kGrey : kWhite);
        if (!tag.empty()) text(dl, tagR - textW(tag, sc * 0.9f), ty + 1 * u, sc * 0.9f, tag, on ? kGold : kDim);
        if (on && gArt.hand) {
            float hs = 40 * u, bob = std::sin(p.anim * 0.16f) * 2.5f * u;
            float hx = x0 + 0 * u + bob, hy = top + rowH * 0.5f - hs * 0.42f;
            img(dl, gArt.hand, hx, hy, hx + hs, hy + hs, 0, 0, 40, 40);
        }
    }
    dl->PopClipRect();
    if (first > 0) {
        float cx = (x0 + x1) * 0.5f, y = rowTop - 1 * u;
        dl->AddTriangleFilled(ImVec2(cx, y - 5 * u), ImVec2(cx - 6 * u, y + 1 * u), ImVec2(cx + 6 * u, y + 1 * u), kGold);
    }
    if (first + vis < n) {
        float cx = (x0 + x1) * 0.5f, y = rowTop + vis * rowH + 1 * u;
        dl->AddTriangleFilled(ImVec2(cx, y + 5 * u), ImVec2(cx - 6 * u, y - 1 * u), ImVec2(cx + 6 * u, y - 1 * u), kGold);
    }
    float ny = rowTop + vis * rowH + 8 * u;
    if (!p.notes.empty() || !help.empty()) dl->AddLine(ImVec2(x0 + 30 * u, ny - 3 * u), ImVec2(x1 - 30 * u, ny - 3 * u), IM_COL32(200, 190, 170, 90), std::max(1.f, u * 0.8f));
    for (size_t k = 0; k < p.notes.size(); k++) {
        std::string g = ellipsize(toGame(p.notes[k]), noteSc, x1 - x0 - 70 * u);
        text(dl, labelX - 6 * u, ny + k * noteH, noteSc, g, (int)k == p.warnNote ? kWarn : kDim);
    }
    for (size_t k = 0; k < help.size(); k++) text(dl, labelX - 6 * u, ny + (p.notes.size() + k) * noteH, noteSc, help[k], kDim);
    {   /* button hints */
        std::vector<Hint> hs;
        for (auto& h : p.hints) hs.push_back({std::clamp(h.glyph, 0, 3), toGame(h.text)});
        drawHints(dl, hs, (x0 + x1) * 0.5f, y1 - 42 * u, 18 * u, u * 0.85f, 10 * u, x1 - x0 - 50 * u);
    }
    if (io.MouseWheel != 0.f && mp.x >= x0 && mp.x <= x1 && mp.y >= y0 && mp.y <= y1) res.wheel = io.MouseWheel > 0 ? -1 : 1;
    return res;
}

GPopupResult fe10_gamemenu_timeline(const GTimeline& t) {
    GPopupResult res;
    if (!popupArt() || t.rows.empty()) return res;
    ImGuiIO& io = ImGui::GetIO();
    const PicBox pb = picBox();
    const float u = pb.u, fade = std::min(1.f, (t.anim + 1) / 8.f);
    const ImU32 kWhite = IM_COL32(255, 255, 255, 255), kGrey = IM_COL32(176, 172, 186, 255), kGold = IM_COL32(246, 226, 160, 255),
                kWarn = IM_COL32(255, 196, 110, 255), kDim = IM_COL32(206, 202, 214, 255), kGlow = IM_COL32(150, 205, 255, 255);
    ImDrawList* dl = ImGui::GetForegroundDrawList();
    /* time stands still: a cold tint over the map, darker at the edges */
    const float X0 = pb.ox, Y0 = pb.oy, X1 = pb.ox + pb.w, Y1 = pb.oy + pb.h;
    const bool now = t.sel == (int)t.rows.size() - 1;
    const int k = (int)((now ? 24 : 58) * fade);
    dl->AddRectFilled(ImVec2(X0, Y0), ImVec2(X1, Y1), IM_COL32(58, 44, 150, k));
    const ImU32 edge = IM_COL32(16, 8, 56, (int)((now ? 90 : 170) * fade)), none = IM_COL32(16, 8, 56, 0);
    const float ev = 70 * u, eh = 90 * u;
    dl->AddRectFilledMultiColor(ImVec2(X0, Y0), ImVec2(X1, Y0 + ev), edge, edge, none, none);
    dl->AddRectFilledMultiColor(ImVec2(X0, Y1 - ev), ImVec2(X1, Y1), none, none, edge, edge);
    dl->AddRectFilledMultiColor(ImVec2(X1 - eh, Y0), ImVec2(X1, Y1), none, edge, edge, none);

    /* lines: a heading per turn, then its moments */
    struct Line { int row, turn; };
    std::vector<Line> lines;
    int selLine = 0;
    for (int i = 0; i < (int)t.rows.size(); i++) {
        if (!i || t.rows[i].turn != t.rows[i - 1].turn) lines.push_back({-1, t.rows[i].turn});
        if (i == t.sel) selLine = (int)lines.size();
        lines.push_back({i, t.rows[i].turn});
    }
    const float sc = u, noteSc = u * 0.88f, titleSc = u * 1.25f;
    const float rowH = gFont.lineH * sc + 6 * u, noteH = gFont.lineH * noteSc + 2 * u;
    const float wU = std::min(290.f, pb.w / u * 0.46f);
    const float x0 = X0 + 12 * u - (1.f - fade) * 30 * u, x1 = x0 + wU * u;
    const float headH = 22 * u + gFont.lineH * titleSc + 29 * u;
    const float footH = noteH + 34 * u;
    const float maxH = pb.h - 64 * u;
    const int vis = std::max(3, std::min((int)lines.size(), (int)((maxH - headH - footH) / rowH)));
    const float hPx = headH + vis * rowH + footH, y0 = Y0 + 16 * u, y1 = y0 + hPx;
    frame(dl, x0, y0, x1, y1, u);
    text(dl, x0 + 26 * u, y0 + 20 * u, titleSc, "Rewind", kGold);
    /* uses: a crystal for each, spent ones hollow */
    const float cy = y0 + 20 * u + gFont.lineH * titleSc + 9 * u;
    if (t.limit > 0 && t.limit <= 10) {
        for (int i = 0; i < t.limit; i++) {
            const float cx = x0 + (33 + i * 14) * u, r = 5 * u;
            const ImVec2 q[4] = {{cx, cy - r * 1.3f}, {cx + r * 0.8f, cy}, {cx, cy + r * 1.3f}, {cx - r * 0.8f, cy}};
            if (i < t.left) {
                dl->AddQuadFilled(q[0], q[1], q[2], q[3], kGlow);
                dl->AddTriangleFilled(q[0], ImVec2(cx, cy), q[3], IM_COL32(235, 248, 255, 255));
            }
            dl->AddQuad(q[0], q[1], q[2], q[3], i < t.left ? IM_COL32(235, 248, 255, 255) : IM_COL32(150, 146, 170, 200), std::max(1.f, u * 0.9f));
        }
    } else {
        text(dl, x0 + 27 * u, cy - gFont.lineH * noteSc * 0.5f, noteSc, t.limit ? toGame(std::to_string(std::max(0, t.left)) + " uses left") : toGame("Unlimited uses"), kDim);
    }
    const float top = y0 + headH - 6 * u;
    dl->AddLine(ImVec2(x0 + 22 * u, top - 4 * u), ImVec2(x1 - 22 * u, top - 4 * u), IM_COL32(200, 190, 170, 90), std::max(1.f, u * 0.8f));
    const int first = std::clamp(selLine - vis / 2, 0, std::max(0, (int)lines.size() - vis));
    const float dotX = x0 + 32 * u, labelX = x0 + 46 * u, right = x1 - 20 * u;
    const ImVec2 mp = io.MousePos;
    for (int j = 0; j < vis; j++) {
        const Line& l = lines[(size_t)(first + j)];
        const float ly = top + j * rowH, mid = ly + rowH * 0.5f, ty = ly + (rowH - gFont.lineH * sc) * 0.5f;
        if (l.row < 0) {
            const std::string h = toGame("Turn " + std::to_string(l.turn));
            text(dl, x0 + 26 * u, ly + (rowH - gFont.lineH * noteSc) * 0.5f, noteSc, h, kGold);
            const float lx = x0 + 34 * u + textW(h, noteSc);
            dl->AddLine(ImVec2(lx, mid), ImVec2(right, mid), IM_COL32(246, 226, 160, 70), std::max(1.f, u * 0.8f));
            continue;
        }
        const bool on = l.row == t.sel, last = l.row == (int)t.rows.size() - 1;
        if (io.MouseClicked[0] && mp.x >= x0 && mp.x <= x1 && mp.y >= ly && mp.y < ly + rowH) res.clicked = l.row;
        if (on) bar(dl, x0 + 20 * u, ly, x1 - 12 * u, ly + rowH, IM_COL32(170, 190, 255, 100));
        /* the thread of time: the part after the selected moment is what gets undone */
        const ImU32 thread = l.row < t.sel ? IM_COL32(150, 205, 255, 150) : IM_COL32(150, 146, 170, 90);
        if (j > 0 && lines[(size_t)(first + j - 1)].row >= 0) dl->AddLine(ImVec2(dotX, ly - rowH * 0.5f + 4 * u), ImVec2(dotX, mid - 4 * u), thread, std::max(1.f, 1.2f * u));
        if (on) dl->AddCircleFilled(ImVec2(dotX, mid), (4.6f + 0.7f * std::sin(t.anim * 0.12f)) * u, kGlow);
        else if (l.row < t.sel) dl->AddCircleFilled(ImVec2(dotX, mid), 2.8f * u, IM_COL32(150, 205, 255, 190));
        else dl->AddCircle(ImVec2(dotX, mid), 2.8f * u, IM_COL32(176, 172, 186, 200), 0, std::max(1.f, u));
        /* long names: smaller before they are cut */
        const std::string label = toGame(t.rows[(size_t)l.row].label);
        const float tw = textW(label, sc), ls = tw > right - labelX ? sc * std::max(0.75f, (right - labelX) / tw * 0.99f) : sc;
        text(dl, labelX, ty + gFont.lineH * (sc - ls) * 0.5f, ls, ellipsize(label, ls, right - labelX), on ? kWhite : last ? kGold : l.row > t.sel ? kGrey : kDim);
    }
    const float ax = (x0 + x1) * 0.5f;
    if (first > 0) dl->AddTriangleFilled(ImVec2(ax, top - 9 * u), ImVec2(ax - 6 * u, top - 3 * u), ImVec2(ax + 6 * u, top - 3 * u), kGold);
    const float ny = top + vis * rowH + 8 * u;
    if (first + vis < (int)lines.size()) dl->AddTriangleFilled(ImVec2(ax, ny - 1 * u), ImVec2(ax - 6 * u, ny - 7 * u), ImVec2(ax + 6 * u, ny - 7 * u), kGold);
    dl->AddLine(ImVec2(x0 + 22 * u, ny), ImVec2(x1 - 22 * u, ny), IM_COL32(200, 190, 170, 90), std::max(1.f, u * 0.8f));
    text(dl, x0 + 26 * u, ny + 4 * u, noteSc, ellipsize(toGame(t.note), noteSc, right - x0 - 26 * u), t.warn ? kWarn : kDim);
    std::vector<Hint> hs;
    for (auto& h : t.hints) hs.push_back({std::clamp(h.glyph, 0, 3), toGame(h.text)});
    /* the game's own help line stands there: cover it */
    const float by0 = Y1 - 46 * u, by1 = Y1 - 8 * u;
    const ImU32 band = IM_COL32(14, 10, 34, (int)(250 * fade)), clear = IM_COL32(14, 10, 34, 0);
    dl->AddRectFilled(ImVec2(X0 + pb.w * 0.12f, by0), ImVec2(X1 - pb.w * 0.12f, by1), band);
    dl->AddRectFilledMultiColor(ImVec2(X0, by0), ImVec2(X0 + pb.w * 0.12f, by1), clear, band, band, clear);
    dl->AddRectFilledMultiColor(ImVec2(X1 - pb.w * 0.12f, by0), ImVec2(X1, by1), band, clear, clear, band);
    drawHints(dl, hs, (X0 + X1) * 0.5f, (by0 + by1) * 0.5f - 9 * u, 18 * u, u * 0.9f, 14 * u, pb.w - 40 * u);
    if (io.MouseWheel != 0.f) res.wheel = io.MouseWheel > 0 ? -1 : 1;
    return res;
}

void fe10_gamemenu_message(const std::string& text_, int frames, bool warn) {
    if (fe10_mods_menu_open() || !popupArt()) return;   /* never over the mod menu */
    PicBox pb = picBox();
    float u = pb.u;
    float sc = u * 0.95f;
    std::string g = toGame(text_);
    float tw = textW(g, sc);
    if (const float room = pb.w - 101 * u; tw > room) sc *= std::max(0.7f, room / tw * 0.99f), tw = textW(g, sc);   /* smaller before it is cut */
    float wU = std::min(tw / u + 90.f, pb.w / u - 30.f), hU = 22 + 24 + gFont.lineH * 0.95f + 14;
    float x0 = pb.ox + (pb.w - wU * u) * 0.5f, y0 = pb.oy + 40 * u;
    float a = std::min(1.f, std::min((frames + 1) / 6.f, 1.f));
    ImDrawList* dl = ImGui::GetForegroundDrawList();
    frame(dl, x0, y0, x0 + wU * u, y0 + hU * u, u);
    float avail = wU * u - 70 * u;
    text(dl, x0 + (wU * u - std::min(tw, avail)) * 0.5f, y0 + (hU * u - gFont.lineH * sc) * 0.5f, sc,
         ellipsize(g, sc, avail), warn ? IM_COL32(255, 196, 110, (int)(255 * a)) : IM_COL32(255, 255, 255, (int)(255 * a)));
}

extern "C" {

/* ---- title / file menu: "(-) Mod Settings" in the help bar, Wii Minus (pad Select / key M) opens
   the menu. Hook in rF fileMenuSetHelpText (help text) and fe10_filemenu_active (rF fn_801945C0.cpp). */
int fe10_filemenu_active(void);
void fe10_filemenu_help(char* text, int size, const char* confirm) {
    /* the help bar glyphs are "#Pxxx" cells of window/icon.cms; 0x60.. = Wii Remote row, Minus = 0x73
       (the other controller types have no Minus button) */
    if (!confirm || strncmp(confirm, "#P06", 4) != 0) return;
    const char* add = "  #P073Mod Settings";
    size_t len = strlen(text);
    if (len + strlen(add) + 1 <= (size_t)size) memcpy(text + len, add, strlen(add) + 1);
}

void fe10_menu_sound(const char* name) { sound(name); }

int fe10_gamemenu_classic(void) { return gClassic ? 1 : 0; }
void fe10_gamemenu_set_classic(int on) { gClassic = on != 0; }
void fe10_gamemenu_opened(int how) { gOpenHow = how; }

void fe10_gamemenu_frame(int drawUi) {
    bool open = fe10_mods_menu_open() != 0;
    static bool sInit;
    if (!sInit) {
        sInit = true;
        const char* st = fe10_setting("menu.style", "game");
        if (strcmp(st, "classic") == 0 || (getenv("FE10_MENU_ONLY") && *getenv("FE10_MENU_ONLY"))) gClassic = true;
    }
    if (open && !gWasOpen) {   /* opened */
        gStack.clear();
        gPage = P_MAIN;
        gAnim = 0;
        envPage();
        if (gOpenHow != 1) sound("SFX_SYS_WINDOW_OPEN1");
        gOpenHow = 0;
        fprintf(stderr, "fe10-menu: open%s\n", gClassic ? " (classic window)" : "");
        if (getenv("FE10_TRACE_MENU"))   /* every page's rows (offscreen runs cannot screenshot the overlay) */
            for (int i = 0; i < kNumPages; i++) {
                GRows rows;
                kPages[i].build(rows);
                for (const GRow& r : rows)
                    fprintf(stderr, "fe10-menu: [%s] %s%s\n", kPages[i].title, r.label.c_str(),
                            r.kind == GRow::Toggle || r.kind == GRow::Choice
                                ? (" = " + (r.cur >= 0 && r.cur < (int)r.names.size() ? r.names[r.cur] : std::string("?"))).c_str()
                                : r.names.empty() ? "" : (" = " + r.names[0]).c_str());
            }
    } else if (!open && gWasOpen) {
        if (!gClassic) sound("SFX_SYS_WINDOW_CLOSE1");
        fe10_input_cancel_rebind();
        fprintf(stderr, "fe10-menu: closed\n");
        const char* st = fe10_setting("menu.style", "game");
        gClassic = strcmp(st, "classic") == 0 || (getenv("FE10_MENU_ONLY") && *getenv("FE10_MENU_ONLY"));
    }
    gWasOpen = open;
    {   /* file menu: Minus opens the menu */
        /* Minus is also the first half of Select+Start: open only when no chord follows (released
           again, or held 10 frames alone) */
        static uint32_t sPrevMinus;
        static int sPending = -1;
        uint32_t m = fe10_input_actions() & (1u << FE10_ACT_MINUS);
        static const char* sOpenAt = getenv("FE10_MENU_OPEN_AT");   /* tests: open the menu at this call */
        static int sCalls;
        if (sOpenAt && *sOpenAt && ++sCalls == atoi(sOpenAt) && !open) {
            fprintf(stderr, "fe10-menu: FE10_MENU_OPEN_AT\n");
            fe10_mods_menu_toggle();
        }
        if (m && !sPrevMinus) sPending = 0;
        if (sPending >= 0) {
            if (open || !fe10_filemenu_active() || fe10_input_chord_active()) sPending = -1;
            else if (!m || ++sPending >= 10) {
                sPending = -1;
                fprintf(stderr, "fe10-menu: Minus in the file menu\n");
                fe10_mods_menu_toggle();
            }
        }
        sPrevMinus = m;
    }
#ifdef FE10_PRELAUNCH
    namespace view = fe10::ui::game_settings;
    auto& saves = rmlSaves();
    saves.poll();
    if (saves.dirty() && gRmlSavesOpen) resetRmlSaveSelection();
    /* the mod builder's window (ImGui) covers the menu */
    if (!open || gClassic || fe10_modbuild_open()) {
        view::hide();
        gRmlSavesOpen = false;
        gRmlSaveRowsChanged = false;
    }
#endif
    if (!open && drawUi && fe10_filemenu_active()) {   /* file menu: there is a newer version of the game */
        static std::string note;
        static int calls, shown;
        if (calls++ % 60 == 0) note = fe10_update_note();
        if (note.empty()) shown = 0;
        else if (shown < 300) fe10_gamemenu_message(note, shown++);   /* 5 s: it covers an entry */
    }
    if (!open || gClassic) return;
    if (fe10_modbuild_open()) return;   /* its window covers the menu and has the input */
#ifdef FE10_PRELAUNCH
    if (view::open()) {
        rmlFrame();
    } else
#endif
    {
        if (drawUi && (!gArt.loaded || gArt.sig != texSignature())) loadArt();
        if (!gArt.loaded) return;   /* no ImGui frame yet */
        gDrawn = false;
        drawAndHandle(drawUi != 0);
        if (getenv("FE10_TRACE_MENU") && drawUi && !gDrawn && fe10_mods_menu_open() && !gClassic)
            fprintf(stderr, "fe10-menu: frame %d without the menu (flicker)\n", gAnim);
    }
    if (getenv("FE10_TRACE_MENU")) {
        static int lastPage = -1, lastSel = -1;
        if (gPage != lastPage || gSel[gPage] != lastSel) {
            fprintf(stderr, "fe10-menu: page %s row %d\n", kPages[gPage].title, gSel[gPage]);
            lastPage = gPage, lastSel = gSel[gPage];
        }
    }
    gAnim++;
}

} // extern "C"
