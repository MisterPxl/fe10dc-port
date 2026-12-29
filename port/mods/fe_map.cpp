// fe10.map: the battle map (fe10/svc_fe.h). Shared helpers: fe_common.hpp; pure logic:
// fe_map_logic.hpp. Version 1.1 (lot C of docs/port/DOMAIN_SERVICES_PLAN.md) adds terrain
// overrides, the game's range computation, fog, doors and chests, and dispos groups; the
// evidence for every offset and function is in docs/port/SCRIPTING.md (fe10.map).
#include "fe_common.hpp"
#include "fe_map_logic.hpp"
#include "fe10/names.h"

extern "C" {
extern uint8_t lbl_803CB770[]; // map object list ("traps"): +0 entries (Wii address), +4 count
extern uint8_t lbl_804CB830[]; // fog-of-war mode (sceneryPickSightAndWeather), one byte
void* sceneryRootGet(void);       // the map model, NULL without a map
void sceneryRefreshTerrainAfterChange(void* model, int redraw); // rebuild the tactical grid from the model and the overrides
uint8_t* mapObjFindAt(void* list, int8_t x, int8_t y, uint32_t type); // find an object (type 0 = any)
uint8_t* mapObjFindOrInsert(void* list, int8_t x, int8_t y, uint32_t type, int8_t ext); // find or add
void mapObjRemoveAt(void* list, int8_t x, int8_t y, uint32_t type); // remove
void unitMoveRangeComputeWithExtras(void* unit);  // move and attack range display of a unit (layers 6 and 9)
int scriptSetSight(int mode);     // script SetSight
int scriptInstantDoorOpen(int x, int y); // script InstantDoorOpen
int scriptInstantDoorClose(int x, int y); // script InstantDoorClose
int scriptTBoxOpen(int x, int y); // script TBoxOpen
void* sceneryFindEntryByFlags(void* model, int x, int y, uint32_t need, uint32_t reject); // model object at a tile
void sceneryEntryApplyAction(void* obj, void* parent, int k); // object animation: 3 start (closed), 4 end (open)
void* residentDataFindByName(const char* name); // the game's name registry: data of a loaded label
}

namespace fe10::fe {
namespace {
using namespace maplogic;

bool map_ok() {
    int w, h;
    map_size(&w, &h);
    return w > 0;
}
bool tile_ok(int x, int y) { return map_cell(0, x, y) >= 0; }

// The object list, or false while it is not allocated or its count is not plausible.
bool objects(const uint8_t*& entries, int& n) {
    const uint32_t list = u32at(lbl_803CB770);
    int32_t count;
    memcpy(&count, lbl_803CB770 + 4, 4);
    if (!object_count_ok(count) || room_at(list) < uint32_t(objectCapacity * objectSize)) return false;
    entries = reinterpret_cast<const uint8_t*>(fe10_win + list);
    n = count;
    return true;
}
bool has_object(int x, int y, int type) {
    const uint8_t* e;
    int n;
    if (!objects(e, n)) return false;
    for (int i = 0; i < n; ++i, e += objectSize)
        if (static_cast<int8_t>(e[0]) == x && static_cast<int8_t>(e[1]) == y && e[2] == type) return true;
    return false;
}

// Map bytes the range display writes (rH map.h): padC, layers 6 to 9 with their borders, the
// current-layer pointer, the cost table, and the flood fill's queues, head, tail, count, limit,
// team table and skill flags. Saved before and put back after each call of the game's range code.
constexpr int kPadC = 0x0C, kLayers = 0x0708E, kLayersEnd = 0x0F18E, kCur = 0x15190, kCostTbl = 0x15294,
              kCostTblSize = 0xC7 * 2, kQueue = 0x2562C, kQueueEnd = 0x2623F;
constexpr int kMoveLayer = 0x0710E, kAttackLayer = 0x0D18E;
struct MapScratch {
    uint8_t padC;
    uint8_t layers[kLayersEnd - kLayers];
    uint8_t cur[4];
    uint8_t costs[kCostTblSize];
    uint8_t queue[kQueueEnd - kQueue];
};
MapScratch gScratch; // game thread only

void save_scratch() {
    gScratch.padC = lbl_803EC898[kPadC];
    memcpy(gScratch.layers, lbl_803EC898 + kLayers, sizeof gScratch.layers);
    memcpy(gScratch.cur, lbl_803EC898 + kCur, 4);
    memcpy(gScratch.costs, lbl_803EC898 + kCostTbl, sizeof gScratch.costs);
    memcpy(gScratch.queue, lbl_803EC898 + kQueue, sizeof gScratch.queue);
}
void restore_scratch() {
    lbl_803EC898[kPadC] = gScratch.padC;
    memcpy(lbl_803EC898 + kLayers, gScratch.layers, sizeof gScratch.layers);
    memcpy(lbl_803EC898 + kCur, gScratch.cur, 4);
    memcpy(lbl_803EC898 + kCostTbl, gScratch.costs, sizeof gScratch.costs);
    memcpy(lbl_803EC898 + kQueue, gScratch.queue, sizeof gScratch.queue);
}

int unit_side(const uint8_t* u) {
    const uint32_t team = u32at(u + 0xF4);
    return room_at(team) >= 9 ? static_cast<int8_t>(*(reinterpret_cast<const uint8_t*>(fe10_win + team) + 8)) : -1;
}

// A unit the range code can take: an occupied slot whose person and job are table records and
// that stands on the map's unit layer (mapUnitsAndFogRefresh puts every unit shown on the map there).
uint8_t* placed_unit(int n) {
    const uint8_t* u = unit_rec(n);
    if (!u || !id_of(FE10_DATA_PERSON, u32at(u + 0xEC)) || !id_of(FE10_DATA_JOB, u32at(u + 0xF0))) return nullptr;
    const int x = static_cast<int8_t>(u[0x102]), y = static_cast<int8_t>(u[0x103]);
    if (map_cell(0, x, y) != n) return nullptr;
    return const_cast<uint8_t*>(u);
}

// Runs the range display for one unit (scratch already saved) and ORs its bits into out.
void add_range(uint8_t* unit, uint8_t* out) {
    unitMoveRangeComputeWithExtras(unit);
    for (int i = 0; i < gridCells; ++i) {
        uint16_t cost, attack;
        memcpy(&cost, lbl_803EC898 + kMoveLayer + 2 * i, 2);
        memcpy(&attack, lbl_803EC898 + kAttackLayer + 2 * i, 2);
        out[i] |= range_bits(cost, attack);
    }
}

Fe10Result map_set_terrain(int x, int y, int id) {
    if (!terrain_ok(id)) return FE10_INVALID_ARGUMENT;
    if (!map_ok()) return FE10_UNAVAILABLE;
    if (!tile_ok(x, y)) return FE10_INVALID_ARGUMENT;
    void* model = sceneryRootGet();
    const uint8_t* e;
    int n;
    if (!model || !objects(e, n)) return FE10_UNAVAILABLE;
    if (id < 0) {
        mapObjRemoveAt(lbl_803CB770, static_cast<int8_t>(x), static_cast<int8_t>(y), objTerrain);
    } else {
        if (!has_object(x, y, objTerrain) && n >= objectLimit) return FE10_ERROR;
        uint8_t* q = mapObjFindOrInsert(lbl_803CB770, static_cast<int8_t>(x), static_cast<int8_t>(y), objTerrain, 0);
        if (!q) return FE10_ERROR;
        q[4] = static_cast<uint8_t>(id);
    }
    sceneryRefreshTerrainAfterChange(model, 0); // what SetTerrData (rK scriptSetTerrData) does after its change
    return FE10_OK;
}

Fe10Result map_range(int n, uint8_t out[4096]) {
    if (!out) return FE10_INVALID_ARGUMENT;
    memset(out, 0, gridCells);
    if (!map_ok()) return FE10_UNAVAILABLE;
    uint8_t* u = placed_unit(n);
    if (!u) return FE10_NOT_FOUND;
    save_scratch();
    add_range(u, out);
    restore_scratch();
    return FE10_OK;
}

Fe10Result map_danger(int side, uint8_t out[4096]) {
    if (!out || !side_ok(side)) return FE10_INVALID_ARGUMENT;
    memset(out, 0, gridCells);
    if (!map_ok()) return FE10_UNAVAILABLE;
    bool saved = false;
    for (int n = 1; n <= unitCount; ++n) {
        uint8_t* u = placed_unit(n);
        if (!u || unit_side(u) != side) continue;
        if (!saved) save_scratch(), saved = true;
        add_range(u, out);
    }
    if (saved) restore_scratch();
    return FE10_OK;
}

int map_fog(void) { return map_ok() ? lbl_804CB830[0] : -1; }

int map_visible(int x, int y) { // layer 2 (Map +0x200D), filled by mapUnitsAndFogRefresh
    const int v = map_cell(2, x, y);
    return v < 0 ? -1 : v != 0;
}

Fe10Result map_set_fog(int mode) {
    if (!fog_ok(mode)) return FE10_INVALID_ARGUMENT;
    if (!map_ok() || !sceneryRootGet()) return FE10_UNAVAILABLE;
    return scriptSetSight(mode) ? FE10_OK : FE10_ERROR;
}

int map_object_count(void) {
    const uint8_t* e;
    int n;
    return objects(e, n) ? n : 0;
}

Fe10Result map_object(int index, Fe10MapObject* out) {
    const uint8_t* e;
    int n;
    if (!out) return FE10_INVALID_ARGUMENT;
    if (!objects(e, n) || index < 0 || index >= n) return FE10_NOT_FOUND;
    e += index * objectSize;
    out->x = static_cast<int8_t>(e[0]);
    out->y = static_cast<int8_t>(e[1]);
    out->type = e[2];
    out->ext = static_cast<int8_t>(e[3]);
    for (int i = 0; i < 4; ++i) out->data[i] = e[4 + i];
    return FE10_OK;
}

// The model objects the game's own door and chest commands look up (rK fn_800D7D74.cpp).
void* door_object(int x, int y) {
    void* model = map_ok() && tile_ok(x, y) ? sceneryRootGet() : nullptr;
    return model ? sceneryFindEntryByFlags(model, x, y, 0x1000, 0x10) : nullptr;
}
void* chest_object(int x, int y) {
    void* model = map_ok() && tile_ok(x, y) ? sceneryRootGet() : nullptr;
    return model ? sceneryFindEntryByFlags(model, x, y, 0x200, 0x410) : nullptr;
}

int map_door(int x, int y) { return door_object(x, y) ? has_object(x, y, objDoorOpen) : -1; }

Fe10Result map_set_door(int x, int y, int open) {
    if (!map_ok()) return FE10_UNAVAILABLE;
    if (!door_object(x, y)) return FE10_NOT_FOUND;
    if (has_object(x, y, objDoorOpen) == (open != 0)) return FE10_OK;
    const uint8_t* e;
    int n;
    if (open && (!objects(e, n) || n >= objectLimit)) return FE10_ERROR;
    return (open ? scriptInstantDoorOpen(x, y) : scriptInstantDoorClose(x, y)) ? FE10_OK : FE10_ERROR;
}

int map_chest(int x, int y) { return chest_object(x, y) ? has_object(x, y, objChestOpen) : -1; }

Fe10Result map_set_chest(int x, int y, int open) {
    if (!map_ok()) return FE10_UNAVAILABLE;
    void* obj = chest_object(x, y);
    if (!obj) return FE10_NOT_FOUND;
    if (has_object(x, y, objChestOpen) == (open != 0)) return FE10_OK;
    if (open) {
        const uint8_t* e;
        int n;
        if (!objects(e, n) || n >= objectLimit) return FE10_ERROR;
        return scriptTBoxOpen(x, y) ? FE10_OK : FE10_ERROR;
    }
    // No game command closes a chest: remove the opened mark and put the lid animation back to
    // its start, as the rewind does (port/rvl-extra/rewind.cpp syncScenery).
    mapObjRemoveAt(lbl_803CB770, static_cast<int8_t>(x), static_cast<int8_t>(y), objChestOpen);
    sceneryEntryApplyAction(obj, nullptr, 3);
    return FE10_OK;
}

const char* text_or_null(uint32_t wii) { return wii ? text_at(wii) : nullptr; }

char gGroupName[groupNameMax + 1]; // host copy for the registry lookup (game thread only)

int map_dispos(const char* group, int index, Fe10DisposUnit* out) {
    if (!group_name_ok(group)) return -1;
    strcpy(gGroupName, group);
    const uint8_t* g = static_cast<const uint8_t*>(residentDataFindByName(gGroupName));
    if (!g) return -1;
    const uintptr_t a = reinterpret_cast<uintptr_t>(g);
    if (a < fe10_win || a - fe10_win >= 0x100000000ull) return -1;
    const uint32_t room = room_at(static_cast<uint32_t>(a - fe10_win));
    const int count = dispos_count(g, room);
    if (count < 0 || !out || index < 0 || index >= count) return count;
    DisposNumbers d;
    if (!dispos_unit(g, room, index, d)) return count;
    out->serial = d.serial;
    out->flags = d.flags;
    out->x = d.x;
    out->y = d.y;
    out->x_end = d.x_end;
    out->y_end = d.y_end;
    out->level = d.level;
    out->army = d.army;
    out->pid = text_or_null(d.pid);
    out->jid = text_or_null(d.jid);
    for (int i = 0; i < disposItems; ++i) out->items[i] = text_or_null(d.items[i]);
    return count;
}
} // namespace

Fe10MapService gMap = {FE10_SERVICE_HEADER(Fe10MapService, 1, 1),
                       map_size,
                       map_terrain,
                       map_unit,
                       map_set_terrain,
                       map_range,
                       map_danger,
                       map_fog,
                       map_visible,
                       map_set_fog,
                       map_object_count,
                       map_object,
                       map_door,
                       map_set_door,
                       map_chest,
                       map_set_chest,
                       map_dispos};
} // namespace fe10::fe
