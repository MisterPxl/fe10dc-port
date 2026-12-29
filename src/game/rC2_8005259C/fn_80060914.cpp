#include "game/names.h"
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

static inline u32 sysBit3(void) { return (saveGameBlockAddress()->w40 >> 3) & 1; }
static inline u32 sysBit4(void) { return (saveGameBlockAddress()->w40 >> 4) & 1; }
static inline u32 sysBit5(void) { return (saveGameBlockAddress()->w40 >> 5) & 1; }
extern "C" int gameDataAnyFlagBit3To5(GameData* g) {
    u32 r = sysBit3();
    if (r == 0) {
        r = sysBit4();
    }
    if (r == 0) {
        r = sysBit5();
    }
    return r;
}

extern "C" u32 gameDataFlagBit3Get(void) {
    return (saveGameBlockAddress()->w40 >> 3) & 1;
}

extern "C" u32 gameDataFlagBit4Get(void) {
    return (saveGameBlockAddress()->w40 >> 4) & 1;
}

extern "C" u32 gameDataFlagBit5Get(void) {
    return (saveGameBlockAddress()->w40 >> 5) & 1;
}
