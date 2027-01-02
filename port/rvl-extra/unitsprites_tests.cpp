// Which picture does a unit get? (unitsprites.cpp, docs/port/UNIT_SPRITES.md) No game, GPU or window.
#include "fe10/mod_catalog.hpp"
#include "fe10/mods.h"
#include "fe10/unitsprites.h"

#include <SDL3/SDL.h>
#include <dolphin/gx.h>

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <string>

namespace fs = std::filesystem;
static int failures = 0;
#define CHECK(condition) do { if (!(condition)) { \
    std::fprintf(stderr, "sprite test failed on line %d: %s\n", __LINE__, #condition); \
    ++failures; \
} } while (false)

// what the graphics side and the disc reader give the module in the game
static int textures = 0;
extern "C" void fe10_GXInitTexObj(void* o, const void*, u16 w, u16 h, GXTexFmt, GXTexWrapMode, GXTexWrapMode, GXBool) {
    ++textures;
    static_cast<uint32_t*>(o)[0] = w, static_cast<uint32_t*>(o)[1] = h;
}
extern "C" void fe10_GXInitTexObjFilter(void*, GXTexFilter, GXTexFilter) {}
std::string fe10_dvd_host_name(const std::string&) { return "knight1_sp_\xEF\xBD\x86/wait_1.ga"; }

static fs::path root;
static void text(const fs::path& path, const std::string& value) {
    fs::create_directories(path.parent_path());
    std::ofstream(path, std::ios::binary) << value;
}
static void sheet(const fs::path& path, int w, int h) {
    fs::create_directories(path.parent_path());
    SDL_Surface* s = SDL_CreateSurface(w, h, SDL_PIXELFORMAT_RGBA32);
    CHECK(SDL_SavePNG(s, fe10::mods::path_text(path).c_str()));
    SDL_DestroySurface(s);
}
// SDL_setenv_unsafe does not reach getenv on Windows
static void environment(const char* name, const fs::path& value) {
#ifdef _WIN32
    CHECK(_putenv_s(name, value.string().c_str()) == 0);
#else
    CHECK(setenv(name, value.c_str(), 1) == 0);
#endif
}
static bool close(float a, float b) { return std::fabs(a - b) < 1e-4f; }
static bool raw(const char* motion, const char* texture, Fe10Sprite& s) {
    const Fe10SpriteUnit u{nullptr, nullptr, 0, motion, texture, 0, 0, 0};
    return fe10_sprite_get(&u, &s) != 0;
}
static bool who(const char* person, const char* job, int side, const char* motion, float yaw, unsigned clock, Fe10Sprite& s) {
    const std::string a = std::string("ymu/archer1/") + motion + ".ga";
    const Fe10SpriteUnit u{person, job, side, a.c_str(), "ymu/archer1/archer1.tpl", yaw, 0, clock};
    return fe10_sprite_get(&u, &s) != 0;
}
// one unit, frame after frame: what the player does with it
static bool order(const void* unit, const char* job, const char* motion, int state, float yaw, unsigned clock, Fe10Sprite& s) {
    const std::string a = std::string("ymu/archer1/") + motion + ".ga";
    const Fe10SpriteUnit u{nullptr, job, 0, a.c_str(), "ymu/archer1/archer1.tpl", yaw, 0, clock, unit, state};
    return fe10_sprite_get(&u, &s) != 0;
}
static uint32_t width(const Fe10Sprite& s) { return static_cast<const uint32_t*>(s.tex)[0]; }
static bool get(const char* model, const char* motion, const char* texture, float yaw, float phase, Fe10Sprite& s) {
    const std::string a = std::string("ymu/") + model + "/" + motion + ".ga", t = std::string("ymu/") + model + "/" + texture + ".tpl";
    const Fe10SpriteUnit u{nullptr, nullptr, 0, a.c_str(), t.c_str(), yaw, phase, 0};
    return fe10_sprite_get(&u, &s) != 0;
}

int main() {
    root = fs::temp_directory_path() / ("fe10-sprites-" + std::to_string(SDL_GetPerformanceCounter()));
    const fs::path mods = root / "mods", a = mods / "pack" / "sprites";
    text(mods / "pack" / "mod.json", R"({"id": "test.pack", "name": "Pack"})");
    // baked form: eight rows, a folder for each texture, sizes for each motion
    text(a / "archer1" / "sprite.json", R"({"pixels_per_tile": 16, "directions": 8, "texture": "archer1",
        "motions": {"wait_1": {"frame": [10, 20], "origin": [4, 15]}, "move_1": {"frame": [20, 20], "origin": [10, 15]}}})");
    sheet(a / "archer1" / "archer1" / "wait_1.png", 40, 160);
    sheet(a / "archer1" / "archer1_r" / "wait_1.png", 30, 160);
    sheet(a / "archer1" / "archer1" / "move_1.png", 40, 160);
    // drawn by hand: front, side, back, the other side is flipped; one sheet for every texture
    text(a / "lord" / "sprite.json", R"({"frame": [16, 16], "origin": [6, 14], "directions": 3, "mirror": true})");
    sheet(a / "lord" / "wait_1.png", 32, 48);
    text(a / "broken" / "sprite.json", R"({"frame": [16, )");
    text(a / "large" / "sprite.json", R"({"frame": [64, 64]})");
    sheet(a / "large" / "wait_1.png", 32, 32);
    text(a / u8"knight1_sp_\uFF46" / "sprite.json", R"({"frame": [8, 8], "directions": 1})");
    sheet(a / u8"knight1_sp_\uFF46" / "wait_1.png", 8, 8);
    // by class and side, with its own timing; one person of that class looks different
    text(a / "JID_lord" / "sprite.json", R"({"pixels_per_tile": 16, "directions": 3, "mirror": true, "texture": "player", "brightness": 1.5,
        "frame": [16, 16], "origin": [8, 14], "motions": {"wait_1": {"ticks": [30, 5, 30]}}})");
    sheet(a / "JID_lord" / "player" / "wait_1.png", 48, 16);
    sheet(a / "JID_lord" / "enemy" / "wait_1.png", 64, 16);
    sheet(a / "JID_lord" / "player" / "atk_1.png", 32, 48);
    text(a / "PID_lyn" / "sprite.json", R"({"frame": [16, 16]})");
    sheet(a / "PID_lyn" / "wait_1.png", 80, 16);
    text(a / "JID_BIRD-F" / "sprite.json", R"({"frame": [16, 16]})");
    sheet(a / "JID_BIRD-F" / "wait_1.png", 96, 16);
    text(a / "JID_slow" / "sprite.json", R"({"frame": [16, 16], "ticks": [0]})");
    sheet(a / "JID_slow" / "wait_1.png", 16, 16);
    // sheets for the cursor and for a chosen unit; their ticks begin with the sheet
    text(a / "JID_rider" / "sprite.json", R"({"frame": [16, 16], "directions": 3, "mirror": true, "ticks": [13, 6], "restart": true,
        "motions": {"wait_1": {"ticks": [30, 5], "restart": false}}})");
    sheet(a / "JID_rider" / "wait_1.png", 32, 16);
    sheet(a / "JID_rider" / "cursor.png", 48, 16);
    sheet(a / "JID_rider" / "selected.png", 64, 16);
    sheet(a / "JID_rider" / "moved.png", 80, 48);
    sheet(a / "JID_rider" / "move_1.png", 96, 48);
    text(a / "JID_pose" / "sprite.json", R"({"frame": [16, 16]})");
    sheet(a / "JID_pose" / "wait_1.png", 32, 16);
    sheet(a / "JID_pose" / "cursor.png", 48, 16);
    text(a / "JID_word" / "sprite.json", R"({"frame": [16, 16], "restart": 1})");
    sheet(a / "JID_word" / "wait_1.png", 16, 16);
    environment("FE10_USER_DIR", root / "user");
    environment("FE10_MODS_DIR", mods);

    Fe10Sprite s{};
    CHECK(fe10_sprites_active());
    CHECK(get("archer1", "wait_1", "archer1", 0, 0, s));
    CHECK(close(s.u0, 0) && close(s.u1, 0.25f) && close(s.v0, 0) && close(s.v1, 0.125f));
    CHECK(close(s.left, -0.25f) && close(s.right, 0.375f) && close(s.top, 0.9375f) && close(s.bottom, -0.3125f));
    // the row nearest to the side the camera sees, all around
    CHECK(get("archer1", "wait_1", "archer1", 91, 0, s) && close(s.v0, 0.25f));
    CHECK(get("archer1", "wait_1", "archer1", -45, 0, s) && close(s.v0, 0.875f));
    CHECK(get("archer1", "wait_1", "archer1", -20, 0, s) && close(s.v0, 0));
    CHECK(get("archer1", "wait_1", "archer1", 725, 0, s) && close(s.v0, 0));
    // the frame of the motion; its end is the last frame
    CHECK(get("archer1", "wait_1", "archer1", 0, 0.5f, s) && close(s.u0, 0.5f));
    CHECK(get("archer1", "wait_1", "archer1", 0, 1.0f, s) && close(s.u0, 0.75f));
    CHECK(get("archer1", "wait_1", "archer1", 0, -3.0f, s) && close(s.u0, 0));
    // the texture of the army, else the named one
    CHECK(get("archer1", "wait_1", "archer1_r", 0, 0, s) && static_cast<const uint32_t*>(s.tex)[0] == 30);
    CHECK(get("archer1", "wait_1", "archer1_c", 0, 0, s) && static_cast<const uint32_t*>(s.tex)[0] == 40);
    // a motion without a sheet takes the nearest one
    CHECK(get("archer1", "walk_1", "archer1", 0, 0, s) && close(s.right - s.left, 20 / 16.0f));
    CHECK(get("archer1", "wait_2", "archer1", 0, 0, s) && close(s.right - s.left, 10 / 16.0f));
    CHECK(get("archer1", "atk_1", "archer1", 0, 0, s) && close(s.right - s.left, 10 / 16.0f));
    // the folder of a battle model on the map is the same unit
    CHECK(raw("ymu/archer1~/wait_1.ga", "ymu/archer1~/archer1.tpl", s));
    CHECK(get("lord", "wait_1", "any", 90, 0, s) && close(s.v0, 1 / 3.0f) && s.u0 < s.u1 && close(s.left, -6 / 32.0f));
    CHECK(get("lord", "wait_1", "any", 270, 0, s) && close(s.v0, 1 / 3.0f) && s.u0 > s.u1 && close(s.left, -10 / 32.0f));
    CHECK(get("lord", "wait_1", "any", 180, 0, s) && close(s.v0, 2 / 3.0f));
    CHECK(raw("ymu/knight1_sp_\x82\x86/wait_1.ga", "", s));
    // person before class before model, and the side of the unit
    CHECK(who("PID_lyn", "JID_lord", 0, "wait_1", 0, 0, s) && width(s) == 80 && close(s.brightness, 1));
    CHECK(who("PID_kent", "JID_lord", 0, "wait_1", 0, 0, s) && width(s) == 48 && close(s.brightness, 1.5f));
    CHECK(who("PID_kent", "JID_lord", 1, "wait_1", 0, 0, s) && width(s) == 64);
    CHECK(who("PID_kent", "JID_lord", 2, "wait_1", 0, 0, s) && width(s) == 48);
    CHECK(who("PID_kent", "JID_other", 0, "wait_1", 0, 0, s) && width(s) == 40);
    CHECK(who(nullptr, "JID_BIRD/F", 7, "wait_1", 0, 0, s) && width(s) == 96);
    CHECK(who(nullptr, "JID_slow", 0, "wait_1", 0, 0, s) && width(s) == 40);
    // every kind of attack takes the sheet of an attack
    CHECK(who(nullptr, "JID_lord", 0, "mag2_1", 0, 0, s) && width(s) == 32);
    CHECK(who(nullptr, "JID_lord", 0, "poise_1", 0, 0, s) && width(s) == 48);
    // its own timing, whatever the motion does, again and again
    CHECK(who(nullptr, "JID_lord", 0, "wait_1", 0, 29, s) && close(s.u0, 0));
    CHECK(who(nullptr, "JID_lord", 0, "wait_1", 0, 30, s) && close(s.u0, 1 / 3.0f));
    CHECK(who(nullptr, "JID_lord", 0, "wait_1", 0, 64, s) && close(s.u0, 2 / 3.0f));
    CHECK(who(nullptr, "JID_lord", 0, "wait_1", 0, 65, s) && close(s.u0, 0));
    // a single row looks the same from every side, it is not flipped
    CHECK(who(nullptr, "JID_lord", 0, "wait_1", 270, 0, s) && s.u0 < s.u1 && close(s.v0, 0) && close(s.v1, 1));
    CHECK(who(nullptr, "JID_lord", 0, "atk_1", 270, 0, s) && s.u0 > s.u1);
    // front and back are never flipped, whatever small angle the unit stands at
    CHECK(get("lord", "wait_1", "any", 350, 0, s) && close(s.v0, 0) && s.u0 < s.u1);
    CHECK(get("lord", "wait_1", "any", 190, 0, s) && close(s.v0, 2 / 3.0f) && s.u0 < s.u1);
    // the cursor on a unit: its sheet after 5 frames, from its first picture
    const int one = 0, two = 0;
    unsigned t = 1000;
    for (; t < 1005; t++) CHECK(order(&one, "JID_rider", "wait_1", FE10_SPRITE_CURSOR, 0, t, s) && width(s) == 32);
    CHECK(order(&one, "JID_rider", "wait_1", FE10_SPRITE_CURSOR, 0, t, s) && width(s) == 48 && close(s.u0, 0));
    for (; t < 1005 + 13; t++) CHECK(order(&one, "JID_rider", "wait_1", FE10_SPRITE_CURSOR, 0, t, s) && close(s.u0, 0));
    CHECK(order(&one, "JID_rider", "wait_1", FE10_SPRITE_CURSOR, 0, t, s) && close(s.u0, 1 / 3.0f));
    CHECK(order(&one, "JID_rider", "wait_1", FE10_SPRITE_CURSOR, 0, t, s) && close(s.u0, 1 / 3.0f));   // drawn twice in a frame
    CHECK(order(&two, "JID_rider", "wait_1", FE10_SPRITE_IDLE, 0, t, s) && width(s) == 32);            // not the others
    // gone and back: it waits again
    CHECK(order(&one, "JID_rider", "wait_1", FE10_SPRITE_IDLE, 0, ++t, s) && width(s) == 32);
    CHECK(order(&one, "JID_rider", "wait_1", FE10_SPRITE_CURSOR, 0, ++t, s) && width(s) == 32);
    // chosen, on its way, in the menu after it, badly hurt too; taken back
    CHECK(order(&one, "JID_rider", "twait_1", FE10_SPRITE_SELECTED, 90, ++t, s) && width(s) == 64 && close(s.v1, 1));
    CHECK(order(&one, "JID_rider", "wait_1", FE10_SPRITE_ORDER, 90, ++t, s) && width(s) == 64);
    CHECK(order(&one, "JID_rider", "move_2", FE10_SPRITE_ORDER, 90, ++t, s) && width(s) == 96 && close(s.u0, 0));
    for (int i = 0; i < 13; i++) CHECK(order(&one, "JID_rider", "move_2", FE10_SPRITE_ORDER, 90, ++t, s));
    CHECK(close(s.u0, 1 / 6.0f) && close(s.v0, 1 / 3.0f));
    CHECK(order(&one, "JID_rider", "move_2", FE10_SPRITE_ORDER, 180, ++t, s) && close(s.u0, 0) && close(s.v0, 2 / 3.0f));   // turned
    CHECK(order(&one, "JID_rider", "wait_1", FE10_SPRITE_ORDER, 180, ++t, s) && width(s) == 80 && close(s.v0, 2 / 3.0f));
    CHECK(order(&one, "JID_rider", "atk_1", FE10_SPRITE_ORDER, 180, ++t, s) && width(s) == 32);
    CHECK(order(&one, "JID_rider", "wait_1", FE10_SPRITE_ORDER, 180, ++t, s) && width(s) == 80);
    CHECK(order(&one, "JID_rider", "wait_1", FE10_SPRITE_SELECTED, 180, ++t, s) && width(s) == 64);
    CHECK(order(&one, "JID_rider", "wait_1", FE10_SPRITE_ORDER, 180, ++t, s) && width(s) == 64);
    CHECK(order(&one, "JID_rider", "wait_1", FE10_SPRITE_IDLE, 180, ++t, s) && width(s) == 32);
    // one sheet serves all three; without any, the motion as always
    CHECK(order(&two, "JID_pose", "wait_1", FE10_SPRITE_SELECTED, 0, t, s) && width(s) == 48);
    CHECK(order(&two, "JID_lord", "wait_1", FE10_SPRITE_SELECTED, 0, t, s) && width(s) == 48 && close(s.brightness, 1.5f));
    CHECK(who(nullptr, "JID_word", 0, "wait_1", 0, 0, s) && width(s) == 40);
    // these keep their 3D model
    CHECK(!get("broken", "wait_1", "any", 0, 0, s));
    CHECK(!get("large", "wait_1", "any", 0, 0, s));
    CHECK(!get("mage1", "wait_1", "mage1", 0, 0, s));
    CHECK(!raw("zmap/common.ga", "", s) && !raw(nullptr, nullptr, s));
    const int read = textures;
    CHECK(get("archer1", "wait_1", "archer1", 0, 0, s) && textures == read);

    // switched off and on in the menu: the sheets that were read are used again
    fe10_setting_set("mods.pack", "off");
    fe10_sprites_reload();
    CHECK(!fe10_sprites_active() && !get("archer1", "wait_1", "archer1", 0, 0, s));
    fe10_setting_set("mods.pack", "on");
    fe10_sprites_reload();
    CHECK(get("archer1", "wait_1", "archer1", 0, 0, s) && textures == read);

    std::error_code ec;
    fs::remove_all(root, ec);
    if (failures) return 1;
    std::printf("sprite tests passed\n");
    return 0;
}
