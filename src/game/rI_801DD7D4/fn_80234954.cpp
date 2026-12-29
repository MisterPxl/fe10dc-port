#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
#pragma auto_inline off
extern "C" {
void* memset(void*, int, u32);
void actionStateSet(void*, int);
void mapPlaneFill(void*, int, int);
void mapPlaneSelect(void*, int);
void aiBuildMoveRangeOwnArmy(void*, int, int);
void aiFillTargetListInReach(void*, void*);
s8* recordListAt(void*, int);
u8* armyUnitRecordFromIndex(s8*);
u8 armyRelation(void*, void*);
int unitOutweighsByTwo(void*, void*);
void aiStartMove(u8, int, int, void*, int, int, int, int, int);
extern u8 lbl_803CA870[0x130];
extern u8 lbl_804183F0[0x300];
extern int lbl_803E7320[0x100];
extern u8 lbl_803EC898[0x20000];
#if TARGET_PC
class FL { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v08(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08, a0); } int v0C(void* a0, int a1, int a2) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C, a0, a1, a2); } };
#else
class FL { public: virtual int v08(void*); virtual int v0C(void*, int, int); };
#endif
#if TARGET_PC
struct Best { s8 x; u8 y; u16 a12; FE10_P32(u8) u; int sc; u8 a1c; u8 p1d[3]; };
#else
struct Best { s8 x; u8 y; u16 a12; u8* u; int sc; u8 a1c; u8 p1d[3]; };
#endif
#if TARGET_PC   /* Map::cur and lbl_803CA870[0] are 32-bit slots */
#define FE10_CURMAP(m) ((s16*)fe10_p32(*(u32*)(m + 0x15190)))
#define FE10_G0(p) ((u8*)fe10_p32(*(u32*)p))
#else
#define FE10_CURMAP(m) (*(s16**)(m + 0x15190))
#define FE10_G0(p) *(u8**)p
#endif
#define BODY(EXTRA) \
    u8* g = FE10_G0(lbl_803CA870); \
    u8* map = lbl_803EC898; \
    Best b; \
    int i; \
    actionStateSet(lbl_803CA870, (u8)mode); \
    memset(&b, 0, 0x10); \
    b.sc = 0x7fffffff; \
    b.u = NULL; \
    if ((lbl_804183F0[2] & 2) || (*(u32*)(g + 0x3b4) & 0x07000000)) { \
        mapPlaneFill(map, 6, -1); \
        mapPlaneSelect(map, 6); \
        FE10_CURMAP(map)[(s8)g[0x102] + ((s8)g[0x103] << 6)] = 0; \
    } else { \
        aiBuildMoveRangeOwnArmy(g, 6, -1); \
    } \
    aiFillTargetListInReach(g, f); \
    for (i = 0; i < lbl_803E7320[0]; i++) { \
        s8* e = recordListAt(lbl_803E7320, i); \
        u8* t = armyUnitRecordFromIndex(e); \
        if (f->v08(t) != 0) { \
            EXTRA \
            if (unitOutweighsByTwo(g, t) != 0) { \
                u32 v = *(u32*)(t + 0x10c); \
                if (!(v & 6) && !(v & 0x10000dc)) { \
                    u8 ty = t[0x103]; \
                    if (!outBox(t[0x102], ty)) { \
                        if (sc->v0C(t, e[0], e[1]) != 0) { \
                            int d = *(s16*)(lbl_803EC898 + (e[0] + (e[1] << 6)) * 2 + 0x710e); \
                            if (d < b.sc) { b.u = t; b.x = e[0]; b.y = e[1]; b.sc = d; } \
                        } \
                    } \
                } \
            } \
        } \
    } \
    if (b.u != NULL) { \
        aiStartMove(lbl_803CA870[0xc], b.x, (s8)b.y, b.u, (s8)b.u[0x102], (s8)b.u[0x103], (s8)b.a12, 0, 0); \
        g[0x3bc] |= b.a1c; \
        *(s16*)(g + 0x3be) = b.sc; \
    } \
    return lbl_804183F0[0x22c];
static inline BOOL outBox(s8 x, u8 y) {
    BOOL r = FALSE;
    if (x < (s8)lbl_803EC898[8] || (s8)lbl_803EC898[10] - 1 < x || (s8)y < (s8)lbl_803EC898[9] || (s8)lbl_803EC898[11] - 1 < (s8)y) r = TRUE;
    return r;
}
#pragma push
#pragma use_lmw_stmw on
u8 aiRescueSearchBestMove(FL* f, FL* sc, int mode) {
#if TARGET_PC
    BODY(BOOL q = (u8)armyRelation(((void*)fe10_p32(*(uint32_t*)(g + 0xf4))), ((void*)fe10_p32(*(uint32_t*)(t + 0xf4)))) == 1; if (q) continue;)
#else
    BODY(BOOL q = (u8)armyRelation(*(void**)(g + 0xf4), *(void**)(t + 0xf4)) == 1; if (q) continue;)
#endif
}
u8 aiForceRescueSearchBestMove(FL* f, FL* sc, int mode) {
    BODY()
}
#pragma pop
}
