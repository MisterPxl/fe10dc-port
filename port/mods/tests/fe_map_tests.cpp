// Pure-logic tests of fe10.map (fe_logic_tests.cpp). The logic under test is in
// fe_map_logic.hpp, which the service (fe_map.cpp) and the bindings (luau_fe_map.cpp) include.
#include "fe_deploy_logic.hpp"
#include "fe_map_logic.hpp"

#include <cstdio>
#include <string>
#include <vector>

using namespace fe10::fe::maplogic;

namespace {
int failures = 0;
void expect(bool ok, const char* what) {
    if (!ok) {
        fprintf(stderr, "fe_map_tests: %s\n", what);
        ++failures;
    }
}

// A dispos group as tools/formats/dispos.py reads it: header, then 0x68-byte records.
std::vector<uint8_t> group(int count, int version) {
    std::vector<uint8_t> g(disposHeader + size_t(count) * disposUnit, 0);
    g[0] = static_cast<uint8_t>(count);
    g[1] = static_cast<uint8_t>(version);
    g[2] = 1;
    g[3] = 14;
    for (int i = 0; i < count; ++i) {
        uint8_t* r = g.data() + disposHeader + i * disposUnit;
        r[0] = 0x17, r[1] = 0x72 + i;          // serial 6002 + i
        r[2] = 0x00, r[3] = 0x4C;              // flags
        r[4] = 0x80, r[5] = 0x12, r[6] = 0x34, r[7] = 0x56; // pid
        r[0x0C] = 19, r[0x0D] = 15, r[0x0E] = 21, r[0x0F] = 11;
        r[0x10] = 5, r[0x11] = 1;
        r[0x24] = 0x90, r[0x25] = 0, r[0x26] = 0, r[0x27] = 8; // first item
    }
    return g;
}
} // namespace

int fe_map_tests() {
    {
        namespace dl = fe10::fe::deploy;
        char id[dl::idMax + 1];
        expect(dl::split_options("IID_HERB", dl::itemOptions, id) && std::string(id) == "IID_HERB", "deploy: plain item");
        expect(dl::split_options("IID_HERB/D/2", dl::itemOptions, id) && std::string(id) == "IID_HERB", "deploy: item options");
        expect(!dl::split_options("IID_HERB/X", dl::itemOptions, id), "deploy: unknown option");
        expect(!dl::split_options("IID_HERB/", dl::itemOptions, id), "deploy: option letter missing");
        expect(!dl::split_options("/D", dl::itemOptions, id) && !dl::split_options("", dl::itemOptions, id) &&
                   !dl::split_options(nullptr, dl::itemOptions, id), "deploy: no ID");
        expect(!dl::split_options("IID_HERB/DD", dl::itemOptions, id), "deploy: two letters");
        expect(!dl::split_options(std::string(60, 'A').c_str(), dl::itemOptions, id), "deploy: too long");
        expect(dl::split_options("SID_WRATH/F", dl::skillOptions, id) && !dl::split_options("SID_WRATH/D", dl::skillOptions, id),
               "deploy: skill options");
    }
    failures = 0;
    expect(terrain_ok(-1) && terrain_ok(0) && terrain_ok(198), "terrain ids -1, 0, 198 accepted");
    expect(!terrain_ok(199) && !terrain_ok(-2) && !terrain_ok(255), "terrain ids 199, -2, 255 refused");
    expect(fog_ok(0) && fog_ok(3) && !fog_ok(4) && !fog_ok(-1), "fog modes 0..3 only");
    expect(side_ok(0) && side_ok(3) && !side_ok(4) && !side_ok(-1), "armies 0..3 only");

    expect(group_name_ok("bmap0101_teki_h"), "group name accepted");
    expect(!group_name_ok("") && !group_name_ok(nullptr), "empty group name refused");
    expect(!group_name_ok("bmap0101/teki") && !group_name_ok("a b") && !group_name_ok("..") &&
               !group_name_ok("\xE3\x81\x82"),
           "group name characters refused");
    std::string longest(63, 'a'), tooLong(64, 'a');
    expect(group_name_ok(longest.c_str()) && !group_name_ok(tooLong.c_str()), "group name length 63");

    expect(object_count_ok(0) && object_count_ok(0x80) && !object_count_ok(0x81) && !object_count_ok(-1),
           "object counts 0..128");
    expect(objectLimit < objectCapacity, "the service leaves room for the game's own objects");

    expect(range_bits(0, 0) == 1 && range_bits(6, 1) == 3 && range_bits(0xFFFF, 1) == 2 && range_bits(0xFFFF, 0) == 0,
           "range bits from the move and attack layers");
    expect(range_bits(0x7FFF, 0) == 1 && range_bits(0x8000, 0) == 0, "move cost sign");

    uint8_t in[gridCells], out[gridCells];
    for (int i = 0; i < gridCells; ++i) in[i] = static_cast<uint8_t>(i % 64 + i / 64 * 3);
    expect(grid_to_rows(in, 32, 30, out), "grid 32 x 30 converted");
    expect(out[0] == in[0] && out[31] == in[31] && out[32] == in[64] && out[32 * 29 + 31] == in[64 * 29 + 31],
           "grid rows keep x + y * w");
    expect(!grid_to_rows(in, 0, 30, out) && !grid_to_rows(in, 65, 30, out) && !grid_to_rows(nullptr, 1, 1, out),
           "grid sizes outside 1..64 refused");

    std::vector<uint8_t> g = group(2, 7);
    expect(dispos_count(g.data(), g.size()) == 2, "dispos count");
    expect(dispos_count(g.data(), g.size() - 1) == -1, "dispos group past its memory refused");
    std::vector<uint8_t> old = group(2, 6);
    expect(dispos_count(old.data(), old.size()) == -1, "dispos version other than 7 refused");
    expect(dispos_count(g.data(), 3) == -1 && dispos_count(nullptr, 100) == -1, "short dispos header refused");
    DisposNumbers d{};
    expect(dispos_unit(g.data(), g.size(), 1, d), "dispos unit 1 read");
    expect(d.serial == 6003 && d.flags == 0x4C && d.pid == 0x80123456u && d.x == 19 && d.y == 15 && d.x_end == 21 &&
               d.y_end == 11 && d.level == 5 && d.army == 1 && d.items[0] == 0x90000008u && d.items[1] == 0 && d.jid == 0,
           "dispos unit fields (dispos.py offsets, big-endian)");
    expect(!dispos_unit(g.data(), g.size(), 2, d) && !dispos_unit(g.data(), g.size(), -1, d), "dispos index range");
    std::vector<uint8_t> empty = group(0, 7);
    expect(dispos_count(empty.data(), empty.size()) == 0, "empty dispos group");
    return failures;
}
