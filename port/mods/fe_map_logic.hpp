// Pure logic of fe10.map 1.1 (fe_map.cpp, luau_fe_map.cpp, tests/fe_map_tests.cpp): argument
// rules, the layouts the service reads and the conversion of the game's 64 x 64 grids. No game
// globals here, so the unit tests build without the game.
#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace fe10::fe::maplogic {
// Terrain ids: TerrainData has 199 records (tools/formats/fe10data.py parse_terrain) and the
// map's cost table one u16 per id (Map +0x15294, 0xC7 entries, mapMoveCostGridBuildForUnit): a larger id
// would read past it during the flood fill.
constexpr int terrainCount = 199;
// Fog-of-war modes of lbl_804CB830 (sceneryPickSightAndWeather, from the map header flags & 0xC0000).
constexpr int fogModes = 4;
// The map object list holds 0x80 entries (mapObjTableInit) and the game's add (mapObjFindOrInsert) has no
// bound check: a write through the service is refused when the list already holds this many,
// which leaves 16 entries for the game's own adds.
constexpr int objectCapacity = 0x80, objectLimit = 0x70, objectSize = 8;
// Object types the service reads or writes (rK fn_800D7D74.cpp, port/rvl-extra/rewind.cpp).
constexpr int objTerrain = 0x11, objDoorOpen = 0x21, objChestOpen = 0x23;
// Group names: the labels of dispos_{n,h,c}.bin ("bmap0101_teki_h"); 1..63 of [A-Za-z0-9_].
constexpr size_t groupNameMax = 63;
// dispos group: u8 count, u8 version (7), u8 gtype, u8 param, then count records of 0x68.
constexpr int disposHeader = 4, disposUnit = 0x68, disposVersion = 7, disposItems = 7;
// Map layers (rH map.h, Map at lbl_803EC898): 64 x 64, x + y * 64.
constexpr int grid = 64, gridCells = grid * grid;

inline bool terrain_ok(int id) { return id == -1 || (id >= 0 && id < terrainCount); }
inline bool fog_ok(int mode) { return mode >= 0 && mode < fogModes; }
inline bool side_ok(int side) { return side >= 0 && side <= 3; }

inline bool group_name_ok(const char* s) {
    if (!s) return false;
    size_t n = 0;
    for (; s[n]; ++n) {
        const char c = s[n];
        if (n >= groupNameMax) return false;
        if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_')) return false;
    }
    return n > 0;
}

// The object list as the game keeps it: a count and an array of 8-byte entries.
inline bool object_count_ok(int n) { return n >= 0 && n <= objectCapacity; }

// Range bits of one tile from the game's layers after the range display (unitMoveRangeComputeWithExtras):
// layer 6 (Map +0x710E) holds the move cost, -1 (0xFFFF) where the unit cannot go; layer 9
// (Map +0xD18E) is 1 where mapRangeMarkFromStoppableSquares marked an attack.
inline uint8_t range_bits(uint16_t cost, uint16_t attack) {
    return static_cast<uint8_t>((static_cast<int16_t>(cost) >= 0 ? 1 : 0) | (attack ? 2 : 0));
}

// Copies the w x h part of a 64 x 64 grid into `out` (row-major, x + y * w).
inline bool grid_to_rows(const uint8_t* in, int w, int h, uint8_t* out) {
    if (!in || !out || w < 1 || h < 1 || w > grid || h > grid) return false;
    for (int y = 0; y < h; ++y) memcpy(out + y * w, in + y * grid, static_cast<size_t>(w));
    return true;
}

inline unsigned be16(const uint8_t* p) { return unsigned(p[0]) << 8 | p[1]; }
inline uint32_t be32(const uint8_t* p) {
    return uint32_t(p[0]) << 24 | uint32_t(p[1]) << 16 | uint32_t(p[2]) << 8 | p[3];
}

// The unit count of a group at `g` with `room` readable bytes, or -1 for a header the game's
// loader would not read as unit records (version other than 7) or a group past its memory.
inline int dispos_count(const uint8_t* g, size_t room) {
    if (!g || room < size_t(disposHeader)) return -1;
    if (g[1] != disposVersion) return -1;
    const int n = g[0];
    if (size_t(disposHeader) + size_t(n) * disposUnit > room) return -1;
    return n;
}

struct DisposNumbers {
    int serial, flags, x, y, x_end, y_end, level, army;
    uint32_t pid, jid, items[disposItems]; // big-endian Wii addresses of the strings (0 = none)
};

// The numeric fields of record `index` (offsets of tools/formats/dispos.py, read by the game's
// spawnRecordRead as a big-endian stream).
inline bool dispos_unit(const uint8_t* g, size_t room, int index, DisposNumbers& out) {
    const int n = dispos_count(g, room);
    if (n < 0 || index < 0 || index >= n) return false;
    const uint8_t* r = g + disposHeader + size_t(index) * disposUnit;
    out.serial = int(be16(r));
    out.flags = int(be16(r + 2));
    out.pid = be32(r + 4);
    out.jid = be32(r + 8);
    out.x = r[0x0C];
    out.y = r[0x0D];
    out.x_end = r[0x0E];
    out.y_end = r[0x0F];
    out.level = r[0x10];
    out.army = r[0x11];
    for (int i = 0; i < disposItems; ++i) out.items[i] = be32(r + 0x24 + 4 * i);
    return true;
}
} // namespace fe10::fe::maplogic
