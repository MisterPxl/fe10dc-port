#include "game/names.h"
/* AI: use a staff on the best reachable target (names guessed). */
#include "game/rQ_80163178/common.h"
extern "C" {
extern ListHdr lbl_803E7320[];
#if TARGET_PC
FE10_PROTO extern void *lbl_804CA514;
#else
extern u32 lbl_804CA514;
#endif
u8* aiActiveSeqRecordGet(void);
#if TARGET_PC
FE10_PROTO int skillTableHasName(void*, p32arg);
#else
int skillTableHasName(void*, u32);
#endif
int aiFindChestTileRoofsOpen(Unit*, int, s16*, s16*);
#if TARGET_PC
FE10_PROTO p32ret fn_80079150(int);
#else
u32 fn_80079150(int);
#endif
#if TARGET_PC
FE10_PROTO void fn_80079210(p32arg);
#else
void fn_80079210(u32);
#endif
#if TARGET_PC
FE10_PROTO void mapRoofProcStart(p32arg, int);
#else
void mapRoofProcStart(int, int);
#endif
void procMapRoofKill(void);
u8* mapPathDownhillWalk(Map*, u32, int, int, int);
int aiPathFirstDoorTile(Unit*, u8*, s16*, s16*);
int aiMoveLimitHpOrDefault(Unit*);
void aiFillAndMoveToward(Unit*, int, int, int, u16, int, int, int);
int tileSideOpen(int, int, int, int);
void aiStartMove(u8, int, int, Unit*, int, int, int, int, int);
s8* recordListAt(ListHdr*, int);

struct TmpBuf {
    u32 p;
    TmpBuf(int n) { p = fn_80079150(n); }
    ~TmpBuf() { fn_80079210(p); }
};
u8 aiUseItemTreasureKey(Unit* u, s8 a) {
    s16 x, y;
    /*P*/
    u8* r;
    u8* k;
    s8* c;
/*E*/
    if (!(u->w3B4 & 0x20000000)) {
        return 0;
    }
    k = aiActiveSeqRecordGet();
#if TARGET_PC
    if (skillTableHasName((u8*)u + 0x12C, lbl_804CA514) && !(fe10_ld32(k + 0x14) & 0x400)) {
#else
    if (skillTableHasName((u8*)u + 0x12C, lbl_804CA514) && !(*(u32*)(k + 0x14) & 0x400)) {
#endif
        if (!aiFindChestTileRoofsOpen(u, 0x100, &x, &y)) {
            return 0;
        }
        TmpBuf buf(lbl_803EC898.w * lbl_803EC898.h);
        mapRoofProcStart(0, 9);
        r = mapPathDownhillWalk(&lbl_803EC898, buf.p, (s8)x, (s8)y, lbl_803EC898.w * lbl_803EC898.h);
        procMapRoofKill();
        if (aiPathFirstDoorTile(u, r, &x, &y)) {
            aiFillAndMoveToward(u, x, y, 1, aiMoveLimitHpOrDefault(u), 0, 0, -1);
            if (lbl_804183F0.done && tileSideOpen(x, y, lbl_803CA870.x, lbl_803CA870.y)) {
                aiStartMove(0xB, (s8)*(u8*)&lbl_803CA870.x, lbl_803CA870.y, lbl_803CA870.unit2, (s8)x, (s8)y, a, 0, 0);
                lbl_804183F0.res[1] = 0xE;
            }
            return lbl_804183F0.done;
        }
    } else if (!aiFindChestTileRoofsOpen(u, 0, &x, &y)) {
        return 0;
    }
    c = 0;
    while (lbl_803E7320->n > 0) {
        c = recordListAt(lbl_803E7320, 0);
        break;
    }
    if (!c) {
        return 0;
    }
    aiFillAndMoveToward(u, x, y, 1, aiMoveLimitHpOrDefault(u), 0, 0, -1);
    if (lbl_804183F0.done && x == lbl_803CA870.x && y == lbl_803CA870.y) {
        aiStartMove(0xC, lbl_803CA870.x, lbl_803CA870.y, lbl_803CA870.unit2, c[0], (s8)((u8*)c)[1], a, 0, 0);
        lbl_804183F0.res[1] = 0xF;
    }
    return lbl_804183F0.done;
}
}
