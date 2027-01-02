/* unitsprites.cpp: 2.5D sprites instead of the 3D map units (docs/port/UNIT_SPRITES.md).
 *
 * A mod folder may hold sprites/<name>/sprite.json and sheets
 * sprites/<name>/[<side or texture>/]<motion>.png (columns = frames, rows = directions). The name is
 * a person (PID_*), a class (JID_*) or a map model. The map
 * keeps its 3D unit: position, facing, motion and its events (hits, steps) stay as they are,
 * only the drawing changes. rE fe10_sprite_unit (fn_800F7890.cpp) asks here for the picture of
 * the current motion and draws it as an upright panel that faces the camera. A unit without a
 * sheet keeps its model.
 */
#include <SDL3/SDL.h>
#include <dolphin/gx.h>

#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <map>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

#include "fe10/json.hpp"
#include "fe10/mod_catalog.hpp"
#include "fe10/mods.h"
#include "fe10/unitsprites.h"

extern "C" void fe10_GXInitTexObj(void* o, const void* data, u16 w, u16 h, GXTexFmt fmt, GXTexWrapMode ws,
                                  GXTexWrapMode wt, GXBool mip);
extern "C" void fe10_GXInitTexObjFilter(void* o, GXTexFilter minf, GXTexFilter magf);
std::string fe10_dvd_host_name(const std::string& sjis);   /* dvd_rvl.cpp */

namespace {
namespace fs = std::filesystem;
constexpr int kMaxSide = 4096;

struct Cell {
    int w = 0, h = 0, ox = 0, oy = 0;                /* size of a frame, position of the feet in it */
    std::vector<int> ticks;                          /* how long each frame shows; empty: spread over the motion */
    bool restart = false;                            /* the ticks begin when the unit takes the sheet or turns */
};
struct Look {                                        /* one sprite.json */
    fs::path dir;
    float ppt = 32, brightness = 1;
    int directions = 8;
    bool mirror = false;
    std::string texture;                             /* folder used for a texture without its own */
    Cell cell;
    std::map<std::string, Cell> motions;
};
struct Sheet {
    alignas(8) uint32_t obj[8] = {};                 /* the game's GXTexObj (0x20 bytes) */
    std::vector<uint8_t> px;
    int w = 0, h = 0;
};
struct Shown {                                       /* what a unit did in its last frame */
    unsigned last = 0, cursor = 0, start = 0;        /* clock: of that frame, since the cursor is on it, since this row */
    const Sheet* sheet = nullptr;
    int row = 0;
    bool under = false, moved = false;
};
constexpr unsigned kRest = 5;                        /* frames the cursor stays on a unit before its sheet shows */
struct Picture { const Look* look = nullptr; Sheet* sheet = nullptr; Cell cell; int frames = 1, rows = 1; };

std::atomic<bool> gStale{true};
std::vector<fs::path> gRoots;                        /* sprites/ of the active mods, first wins */
std::map<std::string, std::unique_ptr<Look>> gLooks; /* by folder; null: no mod has it */
std::map<std::string, Picture> gPictures;            /* by "folder/side/texture/motion" */
std::map<const void*, Shown> gShown;
/* Decoded sheets stay for the session: the draw queue and Aurora may still read one that a
   switch just turned off. The key holds the file time, so an edited sheet is read again. */
std::map<std::string, std::unique_ptr<Sheet>> gSheets;

/* names of the disc (fe10_dvd_host_name) and of a sprite.json are UTF-8, not the code page of host_path */
fs::path utf8(const std::string& s) { return fs::path(std::u8string(s.begin(), s.end())); }

bool cellOf(const fe10::json::Value& v, Cell& c) {
    auto pair = [&](const char* key, int& a, int& b) {
        const auto* p = v.find(key);
        if (!p) return true;
        if (!p->is_array() || p->array.size() != 2 || !p->array[0].is_number() || !p->array[1].is_number()) return false;
        const double x = p->array[0].number, y = p->array[1].number;
        if (!(std::fabs(x) <= kMaxSide && std::fabs(y) <= kMaxSide)) return false;
        a = (int)x, b = (int)y;
        return true;
    };
    if (const auto* ticks = v.find("ticks")) {
        if (!ticks->is_array() || ticks->array.size() > 256) return false;
        c.ticks.clear();
        for (const auto& t : ticks->array) {
            if (!t.is_number() || !(t.number >= 1 && t.number <= 3600)) return false;
            c.ticks.push_back((int)t.number);
        }
    }
    if (const auto* restart = v.find("restart")) {
        if (!restart->is_bool()) return false;
        c.restart = restart->boolean;
    }
    return pair("frame", c.w, c.h) && pair("origin", c.ox, c.oy);
}

std::unique_ptr<Look> readLook(const fs::path& dir) {
    std::ifstream in(dir / "sprite.json", std::ios::binary);
    if (!in) return nullptr;
    std::stringstream text;
    text << in.rdbuf();
    std::string why;
    const auto parsed = fe10::json::parse(text.str(), &why);
    auto look = std::make_unique<Look>();
    look->dir = dir;
    if (parsed && (!parsed->is_object() || !cellOf(*parsed, look->cell))) {
        why = "wrong \"frame\", \"origin\", \"ticks\" or \"restart\"";
    } else if (parsed) {
        const auto& v = *parsed;
        look->ppt = (float)v.number_or("pixels_per_tile", 32);
        look->brightness = (float)v.number_or("brightness", 1);
        const double n = v.number_or("directions", 8);
        look->directions = n >= 1 && n <= 64 ? (int)n : 0;
        look->mirror = v.bool_or("mirror", false);
        look->texture = v.string_or("texture");
        if (!(look->ppt >= 1 && look->ppt <= 1024)) why = "wrong \"pixels_per_tile\"";
        if (!(look->brightness >= 0 && look->brightness <= 4)) why = "wrong \"brightness\"";
        if (!look->directions || (look->mirror && look->directions < 2)) why = "wrong \"directions\"";
        if (const auto* m = v.find("motions"); m && m->is_object())
            for (const auto& [name, item] : m->object) {
                Cell c = look->cell;
                if (cellOf(item, c)) look->motions[name] = c;
                else why = "wrong motion \"" + name + "\"";
            }
    }
    if (why.empty()) return look;
    fprintf(stderr, "fe10: sprites: %s: %s\n", fe10::mods::path_text(dir / "sprite.json").c_str(), why.c_str());
    return nullptr;
}

Sheet* readSheet(const fs::path& path) {
    std::error_code ec;
    const auto time = fs::last_write_time(path, ec);
    if (ec) return nullptr;
    const std::string name = fe10::mods::path_text(path);
    const std::string key = name + "|" + std::to_string((long long)time.time_since_epoch().count());
    const auto known = gSheets.find(key);
    if (known != gSheets.end()) return known->second.get();
    auto& slot = gSheets[key];                       /* stays null for a file that cannot be read */
    SDL_Surface* raw = SDL_LoadPNG(name.c_str());
    SDL_Surface* s = raw ? SDL_ConvertSurface(raw, SDL_PIXELFORMAT_RGBA32) : nullptr;
    SDL_DestroySurface(raw);
    if (!s || s->w > kMaxSide || s->h > kMaxSide) {
        fprintf(stderr, "fe10: sprites: cannot use %s: %s\n", name.c_str(), s ? "larger than 4096 pixels" : SDL_GetError());
        SDL_DestroySurface(s);
        return nullptr;
    }
    auto sheet = std::make_unique<Sheet>();
    sheet->w = s->w, sheet->h = s->h;
    sheet->px.resize((size_t)s->w * s->h * 4);
    for (int y = 0; y < s->h; y++)
        memcpy(&sheet->px[(size_t)y * s->w * 4], (const uint8_t*)s->pixels + (size_t)y * s->pitch, (size_t)s->w * 4);
    SDL_DestroySurface(s);
    fe10_GXInitTexObj(sheet->obj, sheet->px.data(), (u16)sheet->w, (u16)sheet->h, (GXTexFmt)GX_TF_RGBA8_PC, GX_CLAMP,
                      GX_CLAMP, GX_FALSE);
    fe10_GXInitTexObjFilter(sheet->obj, GX_NEAR, GX_NEAR);
    slot = std::move(sheet);
    return slot.get();
}

void refresh() {
    gRoots.clear();
    gPictures.clear();
    gLooks.clear();
    if (fe10_session_mods_disabled()) return;
    const std::string directory = fe10_mods_dir();
    auto mods = fe10::mods::discover(directory);
    fe10::mods::order_by_priority(mods, fe10::mods::read_order(), true);
    for (const auto& mod : mods) {
        if (!fe10::mods::enabled(mod)) continue;
        const auto dir = fe10::mods::host_path(
            fe10::mods::active_root(directory, mod, fe10::mods::selected_variant(mod))) / "sprites";
        std::error_code ec;
        if (!fs::is_directory(dir, ec)) continue;
        gRoots.push_back(dir);
        fprintf(stderr, "fe10: sprites: %s\n", fe10::mods::path_text(dir).c_str());
    }
}

const Look* lookOf(const std::string& model) {
    const auto it = gLooks.find(model);
    if (it != gLooks.end()) return it->second.get();
    auto& slot = gLooks[model];
    for (const auto& root : gRoots)
        if ((slot = readLook(root / utf8(model)))) break;
    return slot.get();
}

bool open(const Look& look, const std::string& side, const std::string& texture, const std::string& motion, Picture& out) {
    const std::string file = motion + ".png";
    Sheet* sheet = side.empty() ? nullptr : readSheet(look.dir / side / file);
    if (!sheet && !texture.empty()) sheet = readSheet(look.dir / utf8(texture) / file);
    if (!sheet && !look.texture.empty()) sheet = readSheet(look.dir / utf8(look.texture) / file);
    if (!sheet) sheet = readSheet(look.dir / file);
    if (!sheet) return false;
    const auto it = look.motions.find(motion);
    Cell c = it == look.motions.end() ? look.cell : it->second;
    if (c.w <= 0 || c.h <= 0 || c.w > sheet->w || c.h > sheet->h) {
        fprintf(stderr, "fe10: sprites: %s: \"frame\" does not fit %s\n", fe10::mods::path_text(look.dir).c_str(), file.c_str());
        return false;
    }
    out = {&look, sheet, c, sheet->w / c.w, std::min(sheet->h / c.h, look.directions)};
    return true;
}

/* The sheet for what the player does with a unit that stands; none: its motion as always. */
const Picture* pictureOfState(const std::string& name, const std::string& side, const std::string& texture, int state) {
    static const char* const files[] = {"", "cursor", "selected", "moved"};
    for (; state > 0; state--) {                     /* moved, else selected, else cursor */
        const auto [it, fresh] = gPictures.try_emplace(name + "/" + side + "/" + texture + "/" + files[state]);
        if (fresh)
            if (const Look* look = lookOf(name)) open(*look, side, texture, files[state], it->second);
        if (it->second.sheet) return &it->second;
    }
    return nullptr;
}

/* The sheet of a motion, else the closest one the mod has. */
const Picture& pictureOf(const std::string& name, const std::string& side, const std::string& texture, const std::string& motion) {
    const auto [it, fresh] = gPictures.try_emplace(name + "/" + side + "/" + texture + "/" + motion);
    if (!fresh) return it->second;
    const Look* look = lookOf(name);
    if (!look) return it->second;
    const std::string stem = motion.substr(0, motion.rfind('_'));
    std::vector<std::string> names{motion, stem + "_1"};
    if (stem == "walk") names.push_back("move_1");
    if (stem == "move") names.push_back("walk_1");
    for (const char* attack : {"atk", "tack", "mag", "arc", "rod"})   /* atk2, atku, mag2... */
        if (!stem.compare(0, strlen(attack), attack)) names.push_back("atk_1");
    names.push_back("wait_1");
    for (const auto& file : names)
        if (open(*look, side, texture, file, it->second)) break;
    return it->second;
}

/* "ymu/<model>/<file>.<ext>" -> model and file; the "~" of battle-model folders is dropped */
bool split(const char* path, std::string& model, std::string& file) {
    if (!path || strncmp(path, "ymu/", 4)) return false;
    std::string s = path + 4;
    for (unsigned char c : s)
        if (c >= 0x80) { s = fe10_dvd_host_name(s); break; }
    const size_t slash = s.find('/'), dot = s.rfind('.');
    if (slash == std::string::npos || dot == std::string::npos || dot < slash) return false;
    model = s.substr(0, slash);
    if (!model.empty() && model.back() == '~') model.pop_back();
    file = s.substr(slash + 1, dot - slash - 1);
    return !model.empty() && !file.empty();
}
} // namespace

extern "C" void fe10_sprites_reload(void) { gStale = true; }

extern "C" int fe10_sprites_active(void) {
    if (gStale.exchange(false)) refresh();
    return !gRoots.empty();
}

/* The folder of a person or a class: a few class names of the disc hold a "/" */
static std::string folderOf(const char* id) {
    std::string s = id ? id : "";
    for (char& c : s)
        if (c == '/') c = '-';
    return s;
}

extern "C" int fe10_sprite_get(const Fe10SpriteUnit* unit, Fe10Sprite* out) {
    if (!fe10_sprites_active()) return 0;
    std::string model, motion, other, texture;
    if (!split(unit->motionPath, model, motion)) return 0;
    if (!split(unit->texturePath, other, texture)) texture.clear();
    static const char* const sides[] = {"player", "enemy", "ally", "other"};
    const std::string side = unit->side >= 0 && unit->side < 4 ? sides[unit->side] : "";
    const std::string stem = motion.substr(0, motion.rfind('_'));
    Shown none, *shown = &none;
    int state = 0;                                   /* 1 cursor, 2 selected, 3 selected and moved */
    if (unit->unit) {
        shown = &gShown[unit->unit];
        const bool gap = unit->clock - shown->last > 2;    /* it was not on the screen, or another map */
        if (gap) shown->under = false, shown->sheet = nullptr;
        shown->last = unit->clock;
        const bool under = unit->state == FE10_SPRITE_CURSOR;
        if (under && !shown->under) shown->cursor = unit->clock;
        shown->under = under;
        if (unit->state != FE10_SPRITE_ORDER) shown->moved = false;
        else if (stem == "move" || stem == "walk") shown->moved = true;
        if (stem == "wait" || stem == "twait")       /* twait: badly hurt */
            state = under ? unit->clock - shown->cursor >= kRest : unit->state == FE10_SPRITE_SELECTED ? 2
                  : unit->state == FE10_SPRITE_ORDER ? 2 + shown->moved : 0;
    }
    const Picture* found = nullptr;
    for (const std::string& name : {folderOf(unit->person), folderOf(unit->job), model}) {
        if (name.empty()) continue;
        found = pictureOfState(name, side, texture, state);
        if (!found) found = &pictureOf(name, side, texture, motion);
        if (found->sheet) break;
    }
    if (!found || !found->sheet) return 0;
    const Picture& p = *found;
    const float yaw = unit->yaw, phase = unit->phase;
    /* row: the side the camera sees. With "mirror" the rows go from the front to the back and
       the other half of the circle shows them flipped, but not the front and the back themselves:
       a weapon would change hands with each small turn. */
    float turn = yaw - 360.0f * std::floor(yaw / 360.0f);
    bool flip = false;
    int row;
    if (p.look->mirror) {
        const bool other = turn > 180.0f;
        if (other) turn = 360.0f - turn;
        row = (int)std::lround(turn / (180.0f / (float)(p.look->directions - 1)));
        flip = other && p.rows > 1 && row > 0 && row < p.look->directions - 1;   /* a single row is the same from every side */
    } else {
        row = (int)std::lround(turn / (360.0f / (float)p.look->directions)) % p.look->directions;
    }
    row = std::min(row, p.rows - 1);
    const int way = flip ? -1 - row : row;
    if (shown->sheet != p.sheet || shown->row != way) shown->sheet = p.sheet, shown->row = way, shown->start = unit->clock;
    int frame = std::min(std::max((int)(phase * (float)p.frames), 0), p.frames - 1);
    if (!p.cell.ticks.empty()) {
        int all = 0;
        for (int t : p.cell.ticks) all += t;
        int at = (int)((p.cell.restart ? unit->clock - shown->start : unit->clock) % (unsigned)all);
        frame = 0;
        while (at >= p.cell.ticks[frame]) at -= p.cell.ticks[frame++];
        frame = std::min(frame, p.frames - 1);
    }
    /* FE10_TRACE_SPRITES=2: each new picture of each unit, to compare the order and the timing with the source */
    static const bool trace = [] { const char* e = getenv("FE10_TRACE_SPRITES"); return e && atoi(e) >= 2; }();
    if (trace && unit->unit) {
        static std::map<const void*, std::string> last;
        const char* const as = state == 0 ? motion.c_str() : state == 1 ? "cursor" : state == 2 ? "selected" : "moved";
        const std::string now = std::string(as) + " row " + std::to_string(row) + (flip ? " flipped" : "") + " frame " + std::to_string(frame);
        if (auto& before = last[unit->unit]; before != now)
            fprintf(stderr, "fe10: sprite %s %s clock %u: %s\n", unit->job ? unit->job : "-", side.c_str(), unit->clock, (before = now).c_str());
    }
    const float w = (float)p.sheet->w, h = (float)p.sheet->h;
    out->tex = p.sheet->obj;
    out->brightness = p.look->brightness;
    out->u0 = (float)(frame * p.cell.w) / w, out->u1 = (float)((frame + 1) * p.cell.w) / w;
    out->v0 = (float)(row * p.cell.h) / h, out->v1 = (float)((row + 1) * p.cell.h) / h;
    out->left = -(float)p.cell.ox / p.look->ppt, out->right = (float)(p.cell.w - p.cell.ox) / p.look->ppt;
    out->top = (float)p.cell.oy / p.look->ppt, out->bottom = -(float)(p.cell.h - p.cell.oy) / p.look->ppt;
    if (flip) {
        std::swap(out->u0, out->u1);
        const float l = out->left;
        out->left = -out->right, out->right = -l;
    }
    return 1;
}
