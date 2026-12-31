// Runs in the game process on the game thread. The desktop editor cannot
// touch the VM, objects, saves or GPU resources of the user's normal session.
#include "host.hpp"
#include "pack.hpp"
#include "campaign_host.hpp"
#include "channel.hpp"
#include "document.hpp"
#include "scenery.hpp"
#include "script.hpp"
#include "fe10/endian.h"
#include "fe10/input.h"
#include "fe10/mods.h"
#include "fe10/prelaunch.hpp"
#include "fe10/scripts.h"
#include "fe10/svc_fe.h"
#include "fe10/vfs.hpp"

#include <dolphin/gx.h>
#include <dolphin/gx/GXAurora.h>
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <utility>
#include "fe10/names.h"

extern "C" uint8_t lbl_803CAB38[]; // GameData. See bot.cpp::cursorPos.
extern "C" uint8_t lbl_803EC898[]; // Map
extern "C" float mapGridCornerHeightChecked(void* map, int8_t x, int8_t y, int corner); // base layer, in tiles, down is positive
// The battle scene frees the map before a battle and loads it again after (mapBattleExitStep, mapBattleExitRestore).
extern "C" void mapViewSettingsSaveToBuffer(void);                   // keeps the state of the map's objects
extern "C" void mapViewSettingsLoadFromBuffer(void);                   // gives it back to the new scene
extern "C" void* sceneryRootReleaseOrSpawn(void* game, void* parent); // MapFree; without a parent, at once
extern "C" void mapLoadChapterData(void* game, const char* name); // MapLoad: scene, then the tactical map
extern "C" void hudPresetPlain(void* game);
extern "C" void cameraSnapFocusAndEye(void);
// What the event command UnitSetPos does (scriptUnitSetPos), as fe10.units.move but without its player-phase rule.
extern "C" void* sceneryRootGet(void);                       // the map model, null without a map
extern "C" void* unitFindAtTile(int x, int y);               // unit on a tile, sides 0..3, hidden units included
extern "C" void unitSetTilePosition(void* unit, int8_t x, int8_t y); // set x, y; no map layer
extern "C" void mapUnitsAndFogRefresh(void* map);                   // unit, fog and danger layers from all units
extern "C" void unitsRefreshMapPositionsActiveArmies(void);                        // map objects of sides 0..3 to their tiles
extern "C" int fogBufferRebuild(void);                         // fog texture
extern "C" void* cameraGetActive(void);                       // the map camera (fn_8012F800.cpp), null without one
extern "C" uint8_t lbl_804CB838;                          // its flags: 8 = the target does not follow the cursor
extern "C" void gCameraRenderCommandsClear(void* camera);                // empties its draw list, null: the current one
extern "C" void unitMoveToStateList(void* unit, uint32_t side);   // moves a unit to the list of a side
extern "C" void unitModelStop(void* unit, int reinit);      // drops its map model
extern "C" void unitModelStart(void* unit, int flags);       // makes it, with the weapon in hand
extern "C" int unitTurnByDirection(void* unit, int dir, void* a, void* b, void* c); // its facing and idle animation
namespace fe10::fe { void set_still_map(bool on); }       // fe_units.cpp

namespace fe10::editor::host {
using namespace rd;
namespace {
namespace fs = std::filesystem;
using Clock = std::chrono::steady_clock;
Channel channel;
Mailbox* mailbox = nullptr;
fs::path session;
Plan script;
const Fe10UnitsService* units;
const Fe10DataService* data;
const Fe10GameService* game;
const Fe10MapService* map;
int slots[32];
bool editing = false; // edit mode: the opening never ends
bool story = false;   // a chapter of a format 2 campaign, played from the files that its package would give
bool deployed = false;
int opened = 0; // the last frame before there was a map
int started = -1;
int complete = 0; // the first frame whose picture shows everything again

// The frame ends between the update, which lists what to draw, and the drawing. A map or a model freed
// here is still in that list. The next picture is drawn without it, and the editor does not get to see it.
void forget_drawing(int number) {
    gCameraRenderCommandsClear(nullptr);
    complete = number + 2;
}

[[noreturn]] void fail(const string& why) {
    std::fprintf(stderr, "fe10-editor: %s\n", why.c_str());
    if (mailbox) {
        std::snprintf(mailbox->problem, sizeof(mailbox->problem), "%s", why.c_str());
        mailbox->failed.store(1);
    }
    std::_Exit(2);
}

void table(Files& files, const char* name, const Messages& edits, bool add) {
    if (edits.empty()) return;
    auto& bytes = files[name];
    if (!vfs::read_original(name, bytes) || !messages(bytes, edits, add))
        fail(string("Cannot bind RD messages in ") + name);
}

// The game turns a terrain name into an index and answers 0 for an unknown one.
void check_terrain() {
    int w = 0, h = 0;
    map->size(&w, &h);
    if (w != script.width || h != script.height) fail("The scene loaded with another size.");
    for (auto& cell : script.terrain) {
        int id = -1;
        for (int i = 1; i <= data->count(FE10_DATA_TERRAIN) && id < 0; ++i) {
            const char* name = nullptr;
            if (data->string(FE10_DATA_TERRAIN, i, "name_jp", &name) == FE10_OK && cell.rules() == name) id = i - 1;
        }
        const int live = map->terrain(cell.tile.x, cell.tile.y);
        if (id < 0 || live != id)
            fail("Terrain at " + std::to_string(cell.tile.x) + "," + std::to_string(cell.tile.y) +
                 " is " + std::to_string(live) + " in the game instead of " + std::to_string(id) + ".");
    }
    if (script.flat)
        for (int y = 0; y < h; ++y)
            for (int x = 0; x < w; ++x)
                for (int i = 0; i < 4; ++i) {
                    const float live = mapGridCornerHeightChecked(lbl_803EC898, int8_t(x), int8_t(y), i);
                    if (std::fabs(live*100 + float(script.stand_at(x, y, i%2, i/2))) > .1f)
                        fail("The ground at " + std::to_string(x) + "," + std::to_string(y) + " has another height in the game.");
                }
    std::fprintf(stderr, "fe10-editor: map %dx%d, %zu terrain tiles set\n", w, h, script.terrain.size());
}

// A preset must take its values exactly. A record of the disc is shown as the game makes it when it refuses one.
void refuse(const Deployment& d, const char* what) {
    if (!d.disc) fail(d.id + ": " + what);
    std::fprintf(stderr, "fe10-editor: %s: %s\n", d.id.c_str(), what);
}

// A unit on another side, drawn again in its colours.
void join_side(const Deployment& d, int n) {
    double now = -1;
    if (units->number(n, "side", &now) == FE10_OK && int(now) == d.side) return;
    void* unit = unitFindAtTile(d.tile.x, d.tile.y);
    if (!unit) fail("Cannot find " + d.id + " on the map.");
    unitMoveToStateList(unit, uint32_t(d.side));
    unitModelStop(unit, 0);
    unitModelStart(unit, 0);
    unitTurnByDirection(unit, 0x40, nullptr, nullptr, nullptr);
    unitsRefreshMapPositionsActiveArmies();
    if (units->number(n, "side", &now) != FE10_OK || int(now) != d.side) fail(d.id + " did not change side.");
}

// The authored values of a unit, through the same game services as mods.
void equip(const Deployment& d, int n) {
    int stats[FE10_UNIT_STAT_COUNT]{};
    double gain = 0;
    int job = data->find(FE10_DATA_JOB, d.jid.c_str());
    if (!job || data->set(FE10_DATA_JOB, job, "move", d.move) != FE10_OK ||
        units->stats(n, stats) != FE10_OK || units->number(n, "gain_hp", &gain) != FE10_OK ||
        units->set(n, "gain_hp", gain + d.hp - stats[FE10_UNIT_STAT_HP_MAX]) != FE10_OK ||
        units->set(n, "hp", d.hp) != FE10_OK || units->stats(n, stats) != FE10_OK ||
        stats[FE10_UNIT_STAT_HP_MAX] != d.hp || stats[FE10_UNIT_STAT_MOV] != d.move)
        refuse(d, "the game does not take this HP or movement.");
    // The uses belong to the last items of the inventory: a preset's own weapon comes first, without.
    bool taken[8]{};
    const size_t first = d.inventory.size() - d.uses.size();
    for (size_t j = 0; j < d.uses.size(); ++j) {
        const string& id = d.inventory[first+j];
        const int item = data->find(FE10_DATA_ITEM, id.c_str());
        int slot = 0;
        for (int k = int(first)+1; k <= 7 && !slot; ++k) {
            Fe10UnitItem held{};
            if (!taken[k] && units->item(n, k, &held) == FE10_OK && id == held.iid) slot = k;
        }
        if (!item || !slot || data->set(FE10_DATA_ITEM, item, "uses", d.uses[j]) != FE10_OK ||
            units->set_item_uses(n, slot, d.uses[j]) != FE10_OK) {
            refuse(d, "could not set the inventory.");
            continue;
        }
        taken[slot] = true;
    }
}

// A chapter of a format 2 campaign: its records hold the values of the unit.
void check_story(const Deployment& d, int slot) {
    int stats[FE10_UNIT_STAT_COUNT]{};
    if (units->stats(slot, stats) != FE10_OK || stats[FE10_UNIT_STAT_HP_MAX] != d.hp || stats[FE10_UNIT_STAT_MOV] != d.move)
        fail(d.id + ": the game has " + std::to_string(stats[FE10_UNIT_STAT_HP_MAX]) + " HP and " +
             std::to_string(stats[FE10_UNIT_STAT_MOV]) + " movement.");
}

// The same chapter, once it runs: units arrive, on another tile when theirs is taken, and the game gives them
// the slots of the dead.
void follow(int turn) {
    auto alive = [](int n, const string& who) {
        const char* pid = nullptr;
        double hp = 0;
        return units->string(n, "pid", &pid) == FE10_OK && who == pid && units->number(n, "hp", &hp) == FE10_OK && hp > 0;
    };
    const size_t count = script.units.size();
    for (size_t i = 0; i < count; ++i)
        if (slots[i] > 0 && !alive(slots[i], script.units[i].pid)) slots[i] = -1; // gone for good
    for (size_t i = 0; i < count; ++i) {
        const auto& d = script.units[i];
        if (slots[i] || turn < d.turn) continue;
        auto fresh = [&](int n) {
            double x = 0;
            return n > 0 && std::find(slots, slots + count, n) == slots + count && alive(n, d.pid) &&
                   units->number(n, "x", &x) == FE10_OK && x > 0;
        };
        int found = units->at(d.tile.x, d.tile.y);
        if (!fresh(found)) {
            found = 1;
            while (found <= units->count() && !fresh(found)) ++found;
            if (found > units->count()) continue;
        }
        slots[i] = found;
        check_story(d, found);
        std::fprintf(stderr, "fe10-editor: %s arrived, slot=%d turn=%d\n", d.id.c_str(), found, turn);
    }
}

// Once all placements resolve to the requested native actors, apply the
// authored values. Never overwrite them again after play begins. In edit mode, `late` leaves out a unit of
// the disc that the game could not place.
bool deploy(bool late) {
    for (size_t i = 0; i < script.units.size(); ++i) {
        auto& d = script.units[i];
        slots[i] = 0;
        if (d.turn) continue; // not there yet
        int n = units->at(d.tile.x, d.tile.y);
        const char* pid = nullptr;
        const char* jid = nullptr;
        if (!n || units->string(n, "pid", &pid) != FE10_OK || units->string(n, "jid", &jid) != FE10_OK ||
            d.pid != pid || d.jid != jid) {
            if (!late || !d.disc) return false;
            n = 0;
        }
        slots[i] = n;
    }
    check_terrain();
    for (size_t i = 0; i < script.units.size(); ++i) {
        const auto& d = script.units[i];
        if (!slots[i]) continue;
        if (story) check_story(d, slots[i]);
        else equip(d, slots[i]);
        if (d.guest) join_side(d, slots[i]);
        std::fprintf(stderr, "fe10-editor: %s slot=%d tile=%d,%d hp=%d mov=%d\n", d.id.c_str(),
                     slots[i], d.tile.x, d.tile.y, d.hp, d.move);
    }
    return true;
}

bool original(const string& path, Bytes& out) { return vfs::read_original(path, out); }

// The disc's archive of the plan's slot, rebuilt with the plan's scene.
Bytes rebuild(const Plan& plan) {
    const string place = "zmap/" + plan.map + "/map.cmp";
    Bytes archive;
    if (!vfs::read_original(place, archive)) fail("Cannot read " + place);
    if (auto why = scene(archive, plan, original); !why.empty()) fail(why);
    return archive;
}

bool same_person(const Deployment& a, const Deployment& b) {
    return a.id == b.id && a.pid == b.pid && a.jid == b.jid && a.side == b.side;
}

// Edit mode: the units of the plan take the place of those of `before`. One that keeps its ID, person,
// job, side, HP, movement and items goes to its tile. Any other leaves the map, and a new one comes in as
// reinforcements do.
void recast(const std::vector<Deployment>& before) {
    int now[32]{}; // the slot of each unit of the plan, 0: to come in
    bool stays[32]{};
    void* moving[32]{};
    for (size_t i = 0; i < script.units.size(); ++i)
        for (size_t j = 0; j < before.size(); ++j) {
            const auto &d = script.units[i], &was = before[j];
            if (!slots[j] || !same_person(d, was) || d.hp != was.hp || d.move != was.move || d.inventory != was.inventory ||
                d.uses != was.uses) continue;
            now[i] = slots[j];
            stays[j] = true;
            // Every unit is taken before any moves: two of them may swap tiles.
            if ((d.tile.x != was.tile.x || d.tile.y != was.tile.y) && !(moving[i] = unitFindAtTile(was.tile.x, was.tile.y)))
                fail("Cannot find " + d.id + " on the map.");
        }
    fe10::fe::set_still_map(true);
    for (size_t j = 0; j < before.size(); ++j) {
        if (stays[j] || !slots[j]) continue;
        void* unit = unitFindAtTile(before[j].tile.x, before[j].tile.y);
        if (!unit) fail("Cannot find " + before[j].id + " on the map.");
        // A player unit that leaves escapes: it stays in the army, and its person could not come in
        // again. As an enemy it goes back to the free units.
        if (before[j].player) unitMoveToStateList(unit, 1);
        if (units->remove(slots[j]) != FE10_OK) fail("Cannot remove " + before[j].id);
    }
    for (size_t i = 0; i < script.units.size(); ++i)
        if (moving[i]) unitSetTilePosition(moving[i], int8_t(script.units[i].tile.x), int8_t(script.units[i].tile.y));
    mapUnitsAndFogRefresh(lbl_803EC898);
    unitsRefreshMapPositionsActiveArmies();
    fogBufferRebuild();
    for (size_t i = 0; i < script.units.size(); ++i) {
        if (now[i]) continue;
        const auto& d = script.units[i];
        int reason = 0;
        if (units->spawn(d.pid.c_str(), d.jid.c_str(), d.guest ? 1 : d.side, d.tile.x, d.tile.y, 0, &now[i], &reason) != FE10_OK) {
            refuse(d, ("the game cannot put it there (reason " + std::to_string(reason) + ").").c_str());
            now[i] = 0;
            continue;
        }
        for (const auto& item : d.inventory)
            if (units->give_item(now[i], item.c_str(), -1, nullptr) != FE10_OK) refuse(d, "could not give an item.");
        equip(d, now[i]);
        // The model was made before the items: it has nothing in hand.
        void* unit = unitFindAtTile(d.tile.x, d.tile.y);
        if (!unit) fail("Cannot find " + d.id + " on the map.");
        unitModelStop(unit, 0);
        unitModelStart(unit, 0);
        unitTurnByDirection(unit, 0x40, nullptr, nullptr, nullptr);
        unitsRefreshMapPositionsActiveArmies();
        if (d.guest) join_side(d, now[i]);
        std::fprintf(stderr, "fe10-editor: %s added, slot=%d tile=%d,%d\n", d.id.c_str(), now[i], d.tile.x, d.tile.y);
    }
    fe10::fe::set_still_map(false);
    std::memcpy(slots, now, sizeof slots);
    for (size_t i = 0; i < script.units.size(); ++i)
        if (slots[i] && units->at(script.units[i].tile.x, script.units[i].tile.y) != slots[i])
            fail(script.units[i].id + " did not reach its tile.");
}

// The map of the snapshot in `next` replaces the one in the game, as after a battle scene; then the
// units follow. In play they only move, which needs the free map cursor of the player phase; in edit
// mode see recast(). The script and the goal stay those of the first snapshot.
void reload(uint32_t request, int number) {
    const auto begin = Clock::now();
    forget_drawing(number);
    string error;
    auto source = campaign::load(session / "next", error);
    if (!source) fail(error);
    Plan next;
    if (auto reason = learn(original, *source); !reason.empty()) fail(reason);
    if (auto reason = plan(*source, 0, next, editing); !reason.empty()) fail(reason);
    if (next.map != script.map) fail("A reload keeps the map slot.");
    if (!editing && !std::equal(next.units.begin(), next.units.end(), script.units.begin(), script.units.end(), same_person))
        fail("A reload in play keeps the units.");
    if (!vfs::add_buffer("zmap/" + next.map + "/map.cmp", rebuild(next))) fail("Cannot mount the new scene.");
    const auto built = Clock::now();
    char name[0x20];
    std::memcpy(name, lbl_803CAB38 + 0x914, sizeof name);
    name[sizeof name - 1] = 0;
    mapViewSettingsSaveToBuffer();
    sceneryRootReleaseOrSpawn(lbl_803CAB38, nullptr);
    mapLoadChapterData(lbl_803CAB38, name);
    mapViewSettingsLoadFromBuffer();
    hudPresetPlain(lbl_803CAB38);
    cameraSnapFocusAndEye();
    const auto loaded = Clock::now();
    const auto before = std::exchange(script, std::move(next)).units;
    check_terrain();
    if (editing) recast(before);
    else
        for (size_t i = 0; i < script.units.size(); ++i) {
            const auto& d = script.units[i];
            double x = -1, y = -1;
            int reason = 0;
            if (units->number(slots[i], "x", &x) != FE10_OK || units->number(slots[i], "y", &y) != FE10_OK)
                fail("Cannot read the tile of " + d.id);
            if (int(x) != d.tile.x || int(y) != d.tile.y)
                if (units->move(slots[i], d.tile.x, d.tile.y, &reason) != FE10_OK)
                    fail("Cannot move " + d.id + " (reason " + std::to_string(reason) + ").");
        }
    const auto us = [](auto d) { return uint32_t(std::chrono::duration_cast<std::chrono::microseconds>(d).count()); };
    mailbox->build_us = us(built - begin);
    mailbox->load_us = us(loaded - built);
    std::fprintf(stderr, "fe10-editor: reload %u: build %u us, free and load %u us, all %u us\n", request,
                 mailbox->build_us, mailbox->load_us, us(Clock::now() - begin));
    mailbox->reloaded.store(request, std::memory_order_release);
}

// The map camera (fn_8012F800.cpp): GCamera pointer, wanted and shown yaw, pitch and distance, shown
// and wanted target. Its GCamera (fn_8000F48C.cpp): viewport, projection and view matrices.
namespace cam { constexpr size_t gcamera = 0x00, aim = 0x04, angles = 0x10, shown = 0x38, wanted = 0x44; }
namespace gcam { constexpr size_t viewport = 0x04, projection = 0x24, view = 0xA4; }

void read_camera(Frame& f) {
    auto* c = static_cast<const uint8_t*>(cameraGetActive());
    if (!c) return;
    float angles[3];
    std::memcpy(angles, c + cam::angles, sizeof angles);
    std::memcpy(f.camera.target, c + cam::shown, sizeof f.camera.target);
    f.camera.yaw = angles[0];
    f.camera.pitch = angles[1];
    f.camera.distance = angles[2];
    uint32_t window;
    std::memcpy(&window, c + cam::gcamera, sizeof window);
    auto* g = static_cast<const uint8_t*>(fe10_p32(window));
    if (!g) return;
    std::memcpy(f.viewport, g + gcam::viewport, sizeof f.viewport);
    std::memcpy(f.projection, g + gcam::projection, sizeof f.projection);
    std::memcpy(f.view, g + gcam::view, sizeof f.view);
}

// Edit mode: once the editor has asked for a camera, the map camera shows it at once, with no
// easing, and stops following the cursor. Written after the game's frame, read by its next one.
void aim() {
    static Camera wanted{};
    static bool asked = false;
    if (const uint32_t serial = mailbox->look.load(std::memory_order_acquire); serial && serial % 2 == 0) {
        Camera copy;
        std::memcpy(&copy, &mailbox->camera, sizeof copy);
        std::atomic_thread_fence(std::memory_order_acquire);
        if (mailbox->look.load(std::memory_order_relaxed) == serial) {
            wanted = copy;
            asked = true;
        }
    }
    auto* c = static_cast<uint8_t*>(cameraGetActive());
    if (!asked || !c) return;
    lbl_804CB838 |= 8;
    const float angles[3] = {wanted.yaw, wanted.pitch, wanted.distance};
    std::memcpy(c + cam::aim, angles, sizeof angles);
    std::memcpy(c + cam::angles, angles, sizeof angles);
    std::memcpy(c + cam::shown, wanted.target, sizeof wanted.target);
    std::memcpy(c + cam::wanted, wanted.target, sizeof wanted.target);
}

// The depth of the picture being captured, copied as the console would: 4 x 4 tiles, each one 16 pairs of
// (unused, bits 16-23), then 16 pairs of (bits 8-15, bits 0-7).
constexpr size_t depth_bytes = size_t(depth_width) * depth_height * 4;
alignas(32) uint8_t depth_copy[depth_bytes];

bool copy_depth(AuroraReadbackStream stream, uint64_t key) {
    GXSetTexCopySrc(0, 0, depth_width, depth_height);
    GXSetTexCopyDst(depth_width, depth_height, GX_TF_Z24X8, GX_FALSE);
    GXCopyTex(depth_copy, GX_FALSE);
    const AuroraReadbackCopySrc source{key, depth_copy};
    return AuroraReadbackCaptureCopies(stream, &source, 1);
}

void untile_depth(uint32_t* out) {
    const uint8_t* tile = depth_copy;
    for (uint32_t top = 0; top < depth_height; top += 4)
        for (uint32_t left = 0; left < depth_width; left += 4, tile += 64)
            for (uint32_t i = 0; i < 16; ++i)
                out[(top + i/4)*depth_width + left + i%4] =
                    uint32_t(tile[2*i + 1]) << 16 | uint32_t(tile[32 + 2*i]) << 8 | tile[33 + 2*i];
}

int cursor(int offset) {
    float x;
    std::memcpy(&x, lbl_803CAB38 + offset, sizeof x);
    return x >= 0 && x < 64 ? int(x) : -1;
}

void capture(int number, const Fe10GameState& state) {
    static AuroraReadbackStream stream = AuroraReadbackCreateStream();
    static AuroraReadbackStream depths = editing ? AuroraReadbackCreateStream() : 0;
    static bool with_depth = false;
    static u32 w, h; // Aurora's u32 is unsigned long on the Windows target.
    static uint32_t pending = 0;
    static Frame seen{}; // the camera of the pending picture
    if (mailbox->ready.load(std::memory_order_acquire)) return;
    if (pending) {
        // Aurora reports the active picture (e.g. 1280 x 733), which
        // can be smaller than the headless surface. It requires exact bytes.
        AuroraReadbackDest dst{pending, mailbox->rgba, w * h * 4, GX_FALSE};
        AuroraReadbackDest deep{pending, depth_copy, depth_bytes, GX_FALSE};
        if (with_depth && (!AuroraReadbackGet(depths, &deep, 1) || !deep.found)) return;
        if (!AuroraReadbackGet(stream, &dst, 1) || !dst.found) return;
        if (with_depth) untile_depth(mailbox->depth);
        // The EFB's alpha channel is game state. Console scanout and the
        // port's screenshots use RGB only. ImGui expects opaque content.
        for (size_t i = 3; i < dst.size; i += 4) mailbox->rgba[i] = 255;
        auto& frame = mailbox->frame;
        frame = Frame{w, h, pending, state.turn, state.phase, cursor(0x934), cursor(0x938), {}, 0, 0, {}};
        frame.has_depth = with_depth;
        frame.camera = seen.camera;
        std::memcpy(frame.view, seen.view, sizeof frame.view);
        std::memcpy(frame.projection, seen.projection, sizeof frame.projection);
        std::memcpy(frame.viewport, seen.viewport, sizeof frame.viewport);
        map->size(&frame.map_width, &frame.map_height);
        for (int y = 0; y < frame.map_height; ++y)
            for (int x = 0; x < frame.map_width; ++x) {
                frame.terrain[x + 64*y] = uint8_t(map->terrain(x, y));
                for (int i = 0; i < 4; ++i) frame.ground[x + 64*y][i] = mapGridCornerHeightChecked(lbl_803EC898, int8_t(x), int8_t(y), i);
            }
        for (size_t i = 0; i < script.units.size(); ++i) {
            int n = slots[i];
            auto& u = frame.units[i];
            auto number_at = [n](const char* key) {
                double v = 0;
                return units->number(n, key, &v) == FE10_OK ? int(v) : -1;
            };
            u.x = number_at("x");
            u.y = number_at("y");
            u.hp = number_at("hp");
            u.maximum = script.units[i].hp;
            u.move = script.units[i].move;
            Fe10UnitItem item{};
            if (units->item(n, 2, &item) == FE10_OK) u.uses = item.uses;
        }
        mailbox->ready.store(1, std::memory_order_release);
        pending = 0;
    }
    if (AuroraReadbackCaptureColor(stream, uint64_t(number), &w, &h)) {
        if (!w || !h || w > max_width || h > max_height) fail("RD returned an unsupported image size.");
        pending = number;
        with_depth = depths && copy_depth(depths, uint64_t(number));
        read_camera(seen);
    }
}
// The files of a format 1 chapter, or of any chapter in edit mode.
Files show(const campaign::Project& source) {
    if (auto reason = learn(original, source); !reason.empty()) fail(reason);
    if (auto reason = plan(source, 0, script, editing); !reason.empty()) fail(reason);
    auto files = compile(script, editing);
    table(files, "Mess/e_common.m", script.common, false);
    table(files, "Mess/e_c0101.m", script.dialogue, true);
    files["zmap/" + script.map + "/map.cmp"] = rebuild(script);
    return files;
}

// The files of a format 2 chapter, as in a package. The game places its units itself.
Files tell(const campaign::Project& source) {
    const auto& c = source.chapters[0];
    if (auto reason = learn(original, source); !reason.empty()) fail(reason);
    if (auto reason = lay(source, c, script); !reason.empty()) fail(reason);
    Built built;
    if (auto reason = build(source, original, disc_folder(session / "source/art"), built, int(mailbox->chapter)); !reason.empty()) fail(reason);
    for (auto& u : c.units) {
        if (script.units.size() == std::size(slots)) break; // the editor follows these
        const auto& who = source.characters[size_t(find_id(source.characters, u.character))];
        const auto& role = source.classes[size_t(find_id(source.classes, who.class_id))];
        const Tile origin = c.radiant->origin;
        script.units.push_back({u.id, pid(who.id), jid(role.id), {origin.x + u.position.x, origin.y + u.position.y},
                                u.side == "player", who.hp, role.move, {}, {}});
        script.units.back().turn = u.turn;
    }
    campaign::host::share_effects(built.effects);
    campaign::host::share_looks(built.looks);
    campaign::host::share_promotion(built.promotion);
    campaign::host::share_weapons(built.weapons);
    campaign::host::share_people(built.people);
    campaign::host::share_models(built.models);
    campaign::host::share_members(built.members);
    campaign::host::share_arenas(built.arenas);
    for (auto& note : built.notes) std::fprintf(stderr, "fe10: campaign: %s\n", note.c_str());
    return std::move(built.files);
}
} // namespace

void mount(const char* files) {
    const char* folder = std::getenv("FE10_EDITOR_SESSION");
    if (!folder || !*folder) return;
    fs::path dir(reinterpret_cast<const char8_t*>(folder));
    session = dir;
    if (!channel.open(dir, false)) fail("Rebuild fe10_host and the editor together.");
    mailbox = channel.get();
    auto matches = [&](const char* key, const char* folder) {
        auto value = std::getenv(key);
        return value && fs::path(reinterpret_cast<const char8_t*>(value)) == dir / folder;
    };
    if (!matches("FE10_NAND_DIR", "nand") || !matches("FE10_USER_DIR", "profile") ||
        !matches("FE10_MODS_DIR", "mods") || std::getenv("FE10_NAND_TEMPLATE"))
        fail("The RD test profile is not isolated.");
    const int rev = disc::revision(string(files) + "/..");
    if (rev < 0 || (disc::buildRevision() >= 0 && rev != disc::buildRevision()))
        fail("Select a verified RFEE01 extraction matching this build of fe10_host.");
    string error;
    auto source = campaign::load(dir / "source", error);
    if (!source) fail(error);
    editing = mailbox->edit != 0;
    if (source->chapters.size() != 1 || !source->overlays.empty() || (editing && !source->modules.empty()))
        fail("The editor expects a single chapter and no external resources.");
    if (fe10_session_mods_disabled() != int(source->modules.empty())) fail("The RD test profile is not isolated.");
    if (!source->modules.empty() && !fe10_scripts_failure() && !fe10_scripts_running())
        fail("This build of fe10_host cannot run the rules of the project.");
    story = source->format == 2;
    auto overlay = story ? tell(*source) : show(*source);
    for (auto& f : overlay)
        if (!vfs::add_buffer(f.first, std::move(f.second))) fail("Cannot mount " + f.first);
    // The only script mod is the project's rules, if any. Register the native service providers for the editor too.
    fe10_services_init();
    fe10_fe_services_init();
    game = reinterpret_cast<const Fe10GameService*>(fe10_service_find(FE10_GAME_SERVICE, 1, 0));
    data = reinterpret_cast<const Fe10DataService*>(fe10_service_find(FE10_DATA_SERVICE, 1, 1));
    units = reinterpret_cast<const Fe10UnitsService*>(fe10_service_find(FE10_UNITS_SERVICE, 1, 5));
    map = reinterpret_cast<const Fe10MapService*>(fe10_service_find(FE10_MAP_SERVICE, 1, 0));
    if (!game || !units || !data || !map) fail("This host lacks RD editing services.");
    std::fprintf(stderr, "fe10-editor: mounted %s on %s, RFEE01 rev %d%s\n",
                 source->chapters[0].id.c_str(), script.map.c_str(), rev, editing ? ", edit mode" : "");
    fe10_os_set_fast(1);
}

bool active() { return mailbox != nullptr; }
bool booting() { return active() && started < 0; }

void event_end(const void* header, int result) {
    if (!mailbox || !deployed || editing || mailbox->outcome.load()) return;
    Fe10EventInfo info{};
    if (!fe10_fe_event_info(header, &info) || std::strcmp(info.script, "C0101.cmb") != 0) return;
    if (story) result = info.kind == FlagSet ? 1 : fe10_fe_flag("gf_gameover") == 1 ? 2 : 0; // see chapter_script() in build.cpp
    else if (info.kind != AfterAction || info.index != 2) return;
    if (result != 1 && result != 2) return;
    std::fprintf(stderr, "fe10-editor: result=%d\n", result);
    mailbox->outcome.store(result);
}

void frame(int number, bool drawn) {
    if (!mailbox) return;
    static auto last = Clock::now();
    static uint32_t pulse;
    uint32_t next = mailbox->heartbeat.load();
    if (pulse != next) {
        pulse = next;
        last = Clock::now();
    }
    if (mailbox->close.load() || Clock::now() - last > std::chrono::seconds(30)) std::_Exit(0);
    Fe10GameState state{};
    game->state(&state);
    mailbox->boot.store(number);
    if (const char* why = fe10_scripts_failure()) fail(string("The rules of the project stopped. ") + why);
    if (started < 0) {
        if (number > 8000) fail("RD did not enter the chapter. Check the game extract and host build.");
        // In edit mode the opening never ends: the chapter starts with its map, before any turn.
        if (state.chapter != 1 || (editing ? !sceneryRootGet() : state.turn < 1)) return;
        std::fprintf(stderr, "fe10-editor: chapter started at frame %d, turn %d, phase %d\n", number, state.turn, state.phase);
        started = number;
        fe10_os_set_fast(0);
    }
    if (!deployed) {
        deployed = deploy(editing && number - started > 300);
        if (deployed && editing) forget_drawing(number); // units that change side get another model
        if (!sceneryRootGet()) opened = number; // a scene before the map: its lines wait for the player
        if (number - std::max(started, opened) > 600 && !deployed) fail("RD could not place the units. Check their scene tiles.");
    }
    if (const uint32_t request = mailbox->reload.load(); deployed && (editing || state.phase == 0) &&
        request != mailbox->reloaded.load(std::memory_order_relaxed)) reload(request, number);
    if (editing && deployed) aim();
    if (story && !editing && deployed) follow(state.turn);
    const bool scene = story && !editing && !deployed && !sceneryRootGet();
    if (drawn && (deployed || scene) && number - started >= 24 && number >= complete) capture(number, state);
}

uint32_t buttons(int number) {
    if (!mailbox) return 0;
    if (started < 0) {
        // Fresh, disposable NAND. Acknowledge the boot screens, never a
        // campaign prompt. Stop at turn one before the first TalkEvent.
        if (number >= 451 && number < 455) return Plus;
        if (number >= 546 && (number - 546) % 77 < 4) return Confirm;
        return 0;
    }
    if (editing) return 0;
    static int until;
    static uint32_t tapped;
    if (auto m = mailbox->taps.exchange(0)) {
        tapped = m;
        until = number + 3;
    }
    return mailbox->buttons.load() | (number < until ? tapped : 0);
}
} // namespace fe10::editor::host
