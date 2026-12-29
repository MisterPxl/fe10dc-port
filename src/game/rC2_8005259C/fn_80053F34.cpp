#include "game/names.h"
#include "game/rC2_8005259C/base.h"
#if TARGET_PC
struct FlagTable { u8 pad[0x144]; FE10_P32(const char) names[0x80]; u32 hashes[0x80]; u8 bits[0x10]; };
#else
struct FlagTable { u8 pad[0x144]; const char* names[0x80]; u32 hashes[0x80]; u8 bits[0x10]; };
#endif
extern "C" {
extern FlagTable lbl_803CAB38;
extern char lbl_80361CF0[];
extern u8 lbl_803E7320[];
u32 stringHash(const char*);
int fn_80291188(const char*, const char*);
void recordListTruncateAtCursor(void*);
void recordListCursorAdvance(void*);
}
static inline int flagFind(FlagTable* t, const char* name) {
    u32 h = stringHash(name);
    int i;
    for (i = 0; i < 0x80; i++) {
        if (h == t->hashes[i] && fn_80291188(t->names[i], name) == 0) {
            return i;
        }
    }
    return -1;
}
static inline bool flagTestBit(FlagTable* t, int i) {
    if (i < 0 || i >= 0x80) {
        return false;
    }
    return t->bits[i >> 3] & (1 << (i & 7));
}
static inline bool flagGetBit(FlagTable* t, int i) {
    if (i < 0 || i >= 0x80) {
        return false;
    }
    return flagTestBit(t, i);
}
static inline bool flagGet(FlagTable* t, const char* const& name) {
    if (name[0] == 0) {
        return false;
    }
    return flagGetBit(t, flagFind(t, name));
}

static inline bool at0(){ return flagGet(&lbl_803CAB38, lbl_80361CF0);}
static inline bool at1(const char* s){ return flagGet(&lbl_803CAB38, s);}
extern "C" void targetListCursorEndIfNamedFlagSet(void) {
    if (at0() || at1(lbl_80361CF0 + 0xc)) {
        recordListTruncateAtCursor(lbl_803E7320);
    } else {
        recordListCursorAdvance(lbl_803E7320);
    }
}
