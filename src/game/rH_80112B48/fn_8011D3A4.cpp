#include "game/names.h"
/* Battle terrain name lookup, 8011D3A4. */
#include "game/rH_80112B48/unit.h"
#pragma auto_inline off
extern "C" {
extern int skillTableHasName(void*, void*);
extern u8* itemSlotAttrsPtr(Inv*);
extern u32 lbl_80413098[];
extern char lbl_80368FB8[];
extern u8* residentDataFindByName(char*);
extern u16 bufReadBE16(u8**);
#if TARGET_PC
extern FE10_PROTO ptr32<char> bufReadBE32(u8**);
#else
extern char* bufReadBE32(u8**);
#endif
extern int fn_80291188(const char*, const char*);
static inline u32 SH(const u8* s0) { const u8* p=s0; u32 h = 0; while ((s8)*p != 0) { h += *p; p++; h <<= 4; } return h; }
static inline u8 TerrainId(u32 h) {
    u32* d = lbl_80413098;
    int i;
    for (i = 0; i < 0xc7; i++) {
        if (h == *d) {
            switch (i) {
            case 0xb0:
            case 0xb6:
                return 0xb6;
            }
            return i;
        }
        d++;
    }
    return 0;
}
#pragma use_lmw_stmw on
char* battleTerrainFindByName(char** t, const char* s) {
    int off;
    u8* p;
    int stride;
    int id;
    int ofs2;
    int cols;
    int rows;
    int row;
    int i;
    int k;
    u8* q1;
    u8* q2;
#if TARGET_PC   /* TerrainData record: big-endian name pointer */
    id = TerrainId(SH((const u8*)fe10_p32(fe10_ld32(t))));
#else
    id = TerrainId(SH((const u8*)*t));
#endif
    p = residentDataFindByName(lbl_80368FB8);
    cols = bufReadBE16(&p);
    rows = bufReadBE16(&p);
    cols += cols % 2;
    row = -1;
    if (s == 0 || *s == 0) {
        row = 0;
    } else {
        i = 0;
        stride = cols * 2 + 4;
        off = 0;
        for (; i < rows; i++) {
            q1 = p + off;
            if (fn_80291188(bufReadBE32(&q1), s) == 0) {
                row = i;
                break;
            }
            off += stride;
        }
        if (row < 0) {
            return lbl_80368FB8 + 0x10;
        }
    }
    ofs2 = row * (cols * 2 + 4);
    {u16* b = (u16*)(p + ofs2 + 4); q2 = (u8*)&b[id];}
    k = (s16)bufReadBE16(&q2);
    if (k < 0) {
        q2 = p + ofs2 + 4;
        k = (s16)bufReadBE16(&q2);
    }
    p = residentDataFindByName(lbl_80368FB8 + 0x17);
    p += k * 4;
    return bufReadBE32(&p);
}
}
