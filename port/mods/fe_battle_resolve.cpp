// fe10.battle helpers of the resolution side (lot D2): the open group of the battle log, the
// skill a log code names, the item of a Battle BU (fe10/svc_fe.h). Shared helpers: fe_common.hpp.
// Read-only: nothing here writes game memory.
#include "fe_common.hpp"
#include "fe_battle_resolve_logic.hpp"

using namespace fe10::fe;
namespace br = fe10::battle_resolve;

// The .sdata slots that battleEventSkillRecordForCode (rF) reads: each holds the host address of a skill's ID
// string (generated host data widens the Wii pointer). Declared as the game's C++ code does.
extern "C" {
extern void *lbl_804CA5DC, *lbl_804CA5E4, *lbl_804CA5E8, *lbl_804CA5EC, *lbl_804CA5F0, *lbl_804CA5F4,
    *lbl_804CA5F8, *lbl_804CA5FC, *lbl_804CA600, *lbl_804CA604, *lbl_804CA608, *lbl_804CA60C, *lbl_804CA610,
    *lbl_804CA614, *lbl_804CA618, *lbl_804CA61C, *lbl_804CA620, *lbl_804CA624, *lbl_804CA628, *lbl_804CA63C,
    *lbl_804CA640, *lbl_804CA644, *lbl_804CA648, *lbl_804CA64C, *lbl_804CA670, *lbl_804CA674, *lbl_804CA680,
    *lbl_804CA684, *lbl_804CA688, *lbl_804CA68C, *lbl_804CA690, *lbl_804CA694, *lbl_804CA698, *lbl_804CA69C,
    *lbl_804CA6A0, *lbl_804CA6A8, *lbl_804CA6E0, *lbl_804CA6F0, *lbl_804CA6F4;
}

namespace {
constexpr int buSize = 0x4A0, logOff = 0xDE0;

const uint8_t* battle_bu(const void* bu) {
    const uintptr_t a = reinterpret_cast<uintptr_t>(bu), b = reinterpret_cast<uintptr_t>(lbl_803C8E80);
    if (!bu || a < b || a >= b + 3 * buSize || (a - b) % buSize) return nullptr;
    return static_cast<const uint8_t*>(bu);
}

void* slot_value(int slot) {
    switch (slot) {
    case 0x5DC: return lbl_804CA5DC;
    case 0x5E4: return lbl_804CA5E4;
    case 0x5E8: return lbl_804CA5E8;
    case 0x5EC: return lbl_804CA5EC;
    case 0x5F0: return lbl_804CA5F0;
    case 0x5F4: return lbl_804CA5F4;
    case 0x5F8: return lbl_804CA5F8;
    case 0x5FC: return lbl_804CA5FC;
    case 0x600: return lbl_804CA600;
    case 0x604: return lbl_804CA604;
    case 0x608: return lbl_804CA608;
    case 0x60C: return lbl_804CA60C;
    case 0x610: return lbl_804CA610;
    case 0x614: return lbl_804CA614;
    case 0x618: return lbl_804CA618;
    case 0x61C: return lbl_804CA61C;
    case 0x620: return lbl_804CA620;
    case 0x624: return lbl_804CA624;
    case 0x628: return lbl_804CA628;
    case 0x63C: return lbl_804CA63C;
    case 0x640: return lbl_804CA640;
    case 0x644: return lbl_804CA644;
    case 0x648: return lbl_804CA648;
    case 0x64C: return lbl_804CA64C;
    case 0x670: return lbl_804CA670;
    case 0x674: return lbl_804CA674;
    case 0x680: return lbl_804CA680;
    case 0x684: return lbl_804CA684;
    case 0x688: return lbl_804CA688;
    case 0x68C: return lbl_804CA68C;
    case 0x690: return lbl_804CA690;
    case 0x694: return lbl_804CA694;
    case 0x698: return lbl_804CA698;
    case 0x69C: return lbl_804CA69C;
    case 0x6A0: return lbl_804CA6A0;
    case 0x6A8: return lbl_804CA6A8;
    case 0x6E0: return lbl_804CA6E0;
    case 0x6F0: return lbl_804CA6F0;
    case 0x6F4: return lbl_804CA6F4;
    }
    return nullptr;
}
} // namespace

extern "C" {
int fe10_fe_battle_log_group(const void* battle, int* codes, int max) {
    if (battle != static_cast<const void*>(lbl_803C8E80) || (!codes && max > 0) || max < 0) return -1;
    const uint8_t* log = lbl_803C8E80 + logOff;
    int16_t n, mark;
    memcpy(&n, log, 2);
    memcpy(&mark, log + 2, 2);
    int first = 0, last = 0;
    if (!br::group_range(n, mark, first, last)) return -1;
    int count = 0;
    for (int i = first; i < last && count < max; ++i) codes[count++] = log[4 + 4 * i]; // {u8 code; u8; s16 value}
    return count;
}

const char* fe10_fe_battle_skill(int code) {
    const char* s = static_cast<const char*>(slot_value(br::skill_slot(code)));
    if (!s || memcmp(s, "SID_", 4) != 0 || !memchr(s, 0, 48)) return nullptr;
    return s;
}

const void* fe10_fe_battle_other(const void* battle, const void* bu) {
    if (battle != static_cast<const void*>(lbl_803C8E80) || !battle_bu(bu)) return nullptr;
    const uint8_t* p = static_cast<const uint8_t*>(bu);
    return p == lbl_803C8E80 ? p + buSize : p == lbl_803C8E80 + buSize ? lbl_803C8E80 : nullptr;
}

const char* fe10_fe_bu_item2(const void* bu) {
    const uint8_t* p = battle_bu(bu);
    return p ? id_of(FE10_DATA_ITEM, u32at(p + 0x41C)) : nullptr;
}

const char* fe10_fe_bu_weapon(const void* bu) {
    const uint8_t* p = battle_bu(bu);
    if (!p || static_cast<int8_t>(p[0x47C]) <= 0 || p[0x47D]) return nullptr;
    return id_of(FE10_DATA_ITEM, u32at(p + 0x3F4));
}
}
