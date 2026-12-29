#include "game/names.h"
/* AI: pick a tile to move to from a list, aiCmdRandomRewarpMove and aiCmdSafetyRewarpMove. */
#define fn_8012A088 fn_8012A088_u16
#include "game/rM_8014C9F8/ai.h"
#undef fn_8012A088
extern "C" void unitEquipItem(Unit*, int);
#define ABS(a) ((a) < 0 ? -(a) : (a))
#if TARGET_PC
/* AI script command and its tile list: big-endian data like AiCmd (equiv/fn_80158CA0.cpp) */
typedef const FE10_BES16 ListT;
struct Cmd { FE10_BES32 op, a, b, c, d; FE10_BE32 fl; FE10_BP32(ListT) x; FE10_BE32 y; FE10_BE32 z; };
#else
typedef s16 ListT;
struct Cmd { int op, a, b, c, d; u32 fl; s16* x; u32 y; u32 z; };
#endif
struct Pt { s8 x, y; };
extern "C" {
extern Cmd* lbl_804CB8B8;
extern void* lbl_804CB8B4;
extern u8 lbl_803E7320[];
extern char lbl_8036AB58[];
extern int scriptGetRnd(int);
extern void* itemRecordByName(const char*);
extern s8 unitIndexOfItem(Unit*, void*);
extern int unitCanUseStaffItem(Unit*, void*);
extern u8 magicRangeClampedWide(Unit*);
extern void unitWarpRangeMark(Unit*, int);
extern void pairListInit(void*);
extern int aiTileClosedToArmy2Unit(Unit*, int, int);
extern u16 aiThreatValueAtTile(int, int);
extern int aiMoveLimitHpOrDefault(Unit*);
#if TARGET_PC
extern FE10_PROTO void recordListAppendInit(void*, int, int, int, p32arg);
#else
extern void recordListAppendInit(void*, int, int, int, int);
#endif
extern Pt* recordListAt(void*, int);
#if TARGET_PC
extern FE10_PROTO void unitAiSeqAdvance(Unit*, ptr32<const void>);
#else
extern void unitAiSeqAdvance(Unit*, void*);
#endif

#if TARGET_PC
/* fn_8010F4F0.c: a campaign's staff is a copy. The one that the unit carries, or the disc's. */
extern FE10_PROTO void *(*fe10_item_original)(void *);
static inline void* Carried(Unit* u, void* it) {
    for (int i = 0; fe10_item_original && i < 7 && u->inv[i].item; i++)
        if (fe10_item_original(u->inv[i].item) == it) return u->inv[i].item;
    return it;
}
#endif
static inline BOOL InList(ListT* p, s16 y, s16 x) {
    BOOL r = 0;
    for (; p[0] >= 0; p += 2) {
        if (x == p[0] && y == p[1]) {
            r = 1;
            break;
        }
    }
    return r;
}
#pragma use_lmw_stmw on
void aiCmdRandomRewarpMove(Unit* u) {
    
    ListT* list;
    int rng;
    Map* m;
    int ux;
    int uy;
    int x1;
    int y;
    Cmd* c;
    int x;
    int sl;
    AiCfg* cfg;
    void* it;
    int x0;
    int y1;

    m = &lbl_803EC898;
    cfg = &lbl_804183F0;
    c = lbl_804CB8B8;
    cfg->res[c->a] = 0;
    if (c->a > scriptGetRnd(100)) {
        it = itemRecordByName(lbl_8036AB58);
#if TARGET_PC
        it = Carried(u, it);
#endif
        sl = unitIndexOfItem(u, it);
        if (sl >= 0 && unitCanUseStaffItem(u, it)) {
            rng = 0;
            list = c->x;
            if ((lbl_804183F0.flags & 2) || (u->w3B4 & 0x7000000)) {
                mapPlaneFill(m, 6, -1);
                mapPlaneSelect(m, 6);
                m->cur[u->x + u->y * 0x40] = 0;
            } else {
                rng = (u8)magicRangeClampedWide(u);
                unitWarpRangeMark(u, rng);
            }
            pairListInit(lbl_803E7320);
            ux = u->x;
            uy = u->y;
            x0 = ux - rng;
            if (x0 < lbl_803EC898.x0) {
                x0 = lbl_803EC898.x0;
            }
            y = uy - rng;
            if (y < lbl_803EC898.y0) {
                y = lbl_803EC898.y0;
            }
            x1 = ux + rng;
            if (x1 > lbl_803EC898.x1 - 1) {
                x1 = lbl_803EC898.x1 - 1;
            }
            y1 = uy + rng;
            if (y1 > lbl_803EC898.y1 - 1) {
                y1 = lbl_803EC898.y1 - 1;
            }
            for (; y <= y1; y++) {
                for (x = x0; x <= x1; x++) {
                    if (rng >= ABS(ux - x) + ABS(uy - y)) {
                        if (((Map*)&lbl_803EC898)->costS[(s8)x + (s8)y * 0x40] >= 0 && ((Map*)&lbl_803EC898)->b5S[(s8)x + (s8)y * 0x40] == 0 && !aiTileClosedToArmy2Unit(u, (s8)x, (s8)y)) {
                            u32 t = m->ter[0][(s8)x + (s8)y * 0x40];
                            if (t == 0 || t == u->padFC[0]) {
                                if (list == 0 || InList(list, y, x)) {
                                    if (ux != x || uy != y) {
                                        int mv = aiMoveLimitHpOrDefault(u);
                                        if (aiThreatValueAtTile((s8)x, (s8)y) < mv) {
                                            recordListAppendInit(lbl_803E7320, (s8)x, (s8)y, 0, ((Map*)&lbl_803EC898)->costS[(s8)x + (s8)y * 0x40]);
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            if (*(int*)lbl_803E7320 != 0) {
                Pt* q = recordListAt(lbl_803E7320, scriptGetRnd(*(int*)lbl_803E7320));
                int tx = q->x;
                int ty = q->y;
                if (ux != tx || uy != ty) {
                    if (sl >= 0 && sl < 7) {
                        unitEquipItem(u, sl);
                        sl = 0;
                    }
                    aiStartMove(0x10, ux, uy, u, tx, ty, sl, 0, 0);
                }
            }
        }
    }
    unitAiSeqAdvance(u, lbl_804CB8B4);
}
void aiCmdSafetyRewarpMove(Unit* u) {
    
    int mvv;
    int dummy;
    ListT* list;
    int rng;
    u16 bc;
    s16 bx;
    s16 by;
    int ux;
    int x1;
    void* it;
    int y;
    Cmd* c;
    int x;
    AiCfg* cfg;
    Map* m;
    int sl;
    int uy;
    int x0;
    int y1;
    
    m = &lbl_803EC898;
    cfg = &lbl_804183F0;
    c = lbl_804CB8B8;
    cfg->res[c->a] = 0;
    if (c->a > scriptGetRnd(100)) {
        it = itemRecordByName(lbl_8036AB58);
#if TARGET_PC
        it = Carried(u, it);
#endif
        sl = unitIndexOfItem(u, it);
        if (sl >= 0 && unitCanUseStaffItem(u, it)) {
            rng = 0;
            list = c->x;
            if ((lbl_804183F0.flags & 2) || (u->w3B4 & 0x7000000)) {
                mapPlaneFill(m, 6, -1);
                mapPlaneSelect(m, 6);
                m->cur[u->x + u->y * 0x40] = 0;
            } else {
                rng = (u8)magicRangeClampedWide(u);
                unitWarpRangeMark(u, rng);
            }
            bc = 0xFFFF;
            uy = u->y;
            ux = u->x;
            x0 = ux - rng;
            if (x0 < lbl_803EC898.x0) {
                x0 = lbl_803EC898.x0;
            }
            y = uy - rng;
            if (y < lbl_803EC898.y0) {
                y = lbl_803EC898.y0;
            }
            x1 = ux + rng;
            if (x1 > lbl_803EC898.x1 - 1) {
                x1 = lbl_803EC898.x1 - 1;
            }
            y1 = uy + rng;
            if (y1 > lbl_803EC898.y1 - 1) {
                y1 = lbl_803EC898.y1 - 1;
            }
            for (; y <= y1; y++) {
                for (x = x0; x <= x1; x++) {
                    if (rng >= ABS(ux - x) + ABS(uy - y)) {
                        if (((Map*)&lbl_803EC898)->costS[(s8)x + (s8)y * 0x40] >= 0 && ((Map*)&lbl_803EC898)->b5S[(s8)x + (s8)y * 0x40] == 0 && !aiTileClosedToArmy2Unit(u, (s8)x, (s8)y)) {
                            u32 t = m->ter[0][(s8)x + (s8)y * 0x40];
                            if (t == 0 || t == u->padFC[0]) {
                                if (list == 0 || InList(list, y, x)) {
                                    int mv = aiMoveLimitHpOrDefault(u);
                                    if (aiThreatValueAtTile((s8)x, (s8)y) < mv) {
                                        int k = ((Map*)&lbl_803EC898)->costS[(s8)x + (s8)y * 0x40];
                                        if (k < bc) {
                                            bx = x;
                                            by = y;
                                            bc = k;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            if (bc != 0xFFFF) {
                if (ux != bx || uy != by) {
                    if (sl >= 0 && sl < 7) {
                        unitEquipItem(u, sl);
                        sl = 0;
                    }
                    aiStartMove(0x10, ux, uy, u, (s8)bx, (s8)by, sl, 0, 0);
                }
            }
        }
    }
    unitAiSeqAdvance(u, lbl_804CB8B4);
}
}
