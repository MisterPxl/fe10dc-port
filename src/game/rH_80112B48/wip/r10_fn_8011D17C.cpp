#include "game/names.h"
/* NOT MATCHING, not compiled. databaseTerrainHashAll: 7 words: table pointer and hash char swapped. */
#include "game/rH_80112B48/unit.h"
#pragma auto_inline off
extern "C" {
extern int skillTableHasName(void*, void*);
extern u8* itemSlotAttrsPtr(Inv*);
extern u32 lbl_80413098[];
extern u8* terrainRecordById(int);
static inline u32 SH(const u8* s0) { u32 h = 0; const u8* p=s0; while ((s8)*p != 0) { h += *p; p++; h <<= 4; } return h; }
void databaseTerrainHashAll(void) {
    /*P*/
    u8* t;
    u32* d;
    int i;
/*E*/
    t = terrainRecordById(0);
    d = lbl_80413098;
    for (i = 0; i < 0xc7; i++) {
#if TARGET_PC
        *d = SH(((const u8*)fe10_p32(*(u32*)(t))));
#else
        *d = SH(*(const u8**)t);
#endif
        d++;
        t += 0x10;
    }
}
}
