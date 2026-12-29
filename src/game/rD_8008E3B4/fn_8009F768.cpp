#include "game/names.h"
/* Event trigger conditions: 0x8009F768..0x800A0330. */
#include "game/rD_8008E3B4/evflags.h"

extern "C" {

#if TARGET_PC
typedef struct BattleCur {
    FE10_P32(u8) a;      FE10_P32(u8) b;      /* 0x04 */
    u8 pad8[9];
    s8 x;       /* 0x11 */
    s8 y;       /* 0x12 */
} BattleCur;
#else
typedef struct BattleCur {
    u8* a;      /* 0x00 */
    u8* b;      /* 0x04 */
    u8 pad8[9];
    s8 x;       /* 0x11 */
    s8 y;       /* 0x12 */
} BattleCur;
#endif
extern BattleCur lbl_803CA870;

typedef struct MapSize {
    int w;
    int h;
    u8 pad[0x20000];
} MapSize;
extern MapSize lbl_803EC898;

typedef struct EvFilter {
    s16 a;
    s16 b;
    s16 c;
    u8 d[4];
    u8 e;    /* 0xA */
} EvFilter;
extern EvFilter lbl_803E50B0;

extern char lbl_80364B30[];
extern u8 lbl_80381BD4[];

u8* scriptVmGetCurrent(void);
u8* scriptNodeNext(void* p);
int scriptVmLoadByName(void* ctx, void* v);
void* spriteCreateActive(void* cls, void* parent);
char* scriptNodeStringAt(void* p, int ofs);
void* personRecordByName(void* x);
int kind15NodeCondAlwaysTrue(u8* p);
int actionKindIsWholeAttack(void* p);

typedef int (*EvCond)(u8*);
#if TARGET_PC
typedef struct EvProc {
    u8 pad0[0x30];
    FE10_P32(u8) cur;     /* 0x30 */
    int kind;    /* 0x34 */
    fe10_field_t<EvCond> cond; /* 0x38 */
} EvProc;
#else
typedef struct EvProc {
    u8 pad0[0x30];
    u8* cur;     /* 0x30 */
    int kind;    /* 0x34 */
    EvCond cond; /* 0x38 */
} EvProc;
#endif

#pragma push
#pragma use_lmw_stmw on
int eventNodeMatchActionArea(u8* p)
{
    /*P*/
    BOOL r;
    u8* u;
    s8 x1, y1, x2, y2;
    u32 h;
    int i;
    FlagTable* q;
    const char* name;
/*E*/
    u = lbl_803CA870.a;
    if ((s8)u[0x114] == 0) {
        return 0;
    }
#if TARGET_PC
    if (*(s16*)(p + 0x1c) >= 0 && *(s16*)(p + 0x1c) != (((u8*)fe10_p32(*(u32*)(u + 0xf4))))[8])
#else
    if (*(s16*)(p + 0x1c) >= 0 && *(s16*)(p + 0x1c) != (*(u8**)(u + 0xf4))[8])
#endif
    {
        return 0;
    }
    name = scriptNodeStringAt(p, *(u16*)(p + 0x1e));
    FLAG_GET_R(r, q, name, h, i);
    if (r) {
        return 0;
    }
    x1 = *(s16*)(p + 0x14);
    y1 = *(s16*)(p + 0x16);
    x2 = *(s16*)(p + 0x18);
    y2 = *(s16*)(p + 0x1a);
    if (x2 <= 0) {
        x2 = lbl_803EC898.w - 1 - x2;
    }
    if (y2 <= 0) {
        y2 = lbl_803EC898.h - 1 - y2;
    }
    if (x1 > lbl_803CA870.x) {
        return 0;
    }
    if (lbl_803CA870.x > x2) {
        return 0;
    }
    if (y1 > lbl_803CA870.y) {
        return 0;
    }
    return y2 >= lbl_803CA870.y;
}
#pragma pop

int isGameOverFlagClear(void)
{
    return !flagGet(&lbl_803CAB38, lbl_80364B30 + 0x23);
}

int kind15NodeSpawn(void* parent)
{
    u8* p = scriptNodeNext(NULL);
    BOOL found;
    EvProc* q;
    while (p != NULL) {
        if ((int)p[0xc] == 0xf) {
            found = 1;
            goto done;
        }
        p = scriptNodeNext(p);
    }
    found = 0;
done:
    if (!found) {
        return 0;
    }
    lbl_803E50B0.e = 0;
    q = (EvProc*)spriteCreateActive(lbl_80381BD4, parent);
    q->kind = 0xf;
    q->cond = kind15NodeCondAlwaysTrue;
    return 1;
}

#pragma push
#pragma use_lmw_stmw on
int nodePairFlagsMatch(u8* p)
{
    char* name = scriptNodeStringAt(p, *(u16*)(p + 0x1a));
    void* a;
    void* b;
    void* ua;
    void* ub;
    if (name != NULL && *name != 0) {
        if (flagHas(&lbl_803CAB38, (const char*)name)) {
            if (flagGet(&lbl_803CAB38, (const char*)name)) {
                return 0;
            }
        } else if (!scriptVmLoadByName(scriptVmGetCurrent(), (void*)name)) {
            return 0;
        }
    }
    a = personRecordByName(scriptNodeStringAt(p, *(u16*)(p + 0x14)));
    b = personRecordByName(scriptNodeStringAt(p, *(u16*)(p + 0x16)));
#if TARGET_PC
    ua = ((void*)fe10_p32(*(u32*)(lbl_803CA870.a + 0xec)));
#else
    ua = *(void**)(lbl_803CA870.a + 0xec);
#endif
#if TARGET_PC
    ub = ((void*)fe10_p32(*(u32*)(lbl_803CA870.b + 0xec)));
#else
    ub = *(void**)(lbl_803CA870.b + 0xec);
#endif
    if (ua == a && ub == b) {
        return 1;
    }
    if (*(s16*)(p + 0x18) != 0 && ua == b && ub == a) {
        return 1;
    }
    return 0;
}

int kind9NodeMatchTest(u8* p)
{
    /*P*/
    void* ua;
    void* ub;
    char* name;
    void* a;
    void* b;
    /*E*/
    if (actionKindIsWholeAttack(&lbl_803CA870)) {
        ub = NULL;
#if TARGET_PC
        ua = ((void*)fe10_p32(*(u32*)(lbl_803CA870.a + 0xec)));
#else
        ua = *(void**)(lbl_803CA870.a + 0xec);
#endif
    } else {
        u8* v = lbl_803CA870.b;
        if (v == NULL) {
            return 0;
        }
#if TARGET_PC
        ub = ((void*)fe10_p32(*(u32*)(v + 0xec)));
#else
        ub = *(void**)(v + 0xec);
#endif
#if TARGET_PC
        ua = ((void*)fe10_p32(*(u32*)(lbl_803CA870.a + 0xec)));
#else
        ua = *(void**)(lbl_803CA870.a + 0xec);
#endif
    }
    name = scriptNodeStringAt(p, *(u16*)(p + 0x1a));
    if (name != NULL && *name != 0) {
        if (flagHas(&lbl_803CAB38, (const char*)name)) {
            if (flagGet(&lbl_803CAB38, (const char*)name)) {
                return 0;
            }
        } else if (!scriptVmLoadByName(scriptVmGetCurrent(), (void*)name)) {
            return 0;
        }
    }
    a = personRecordByName(scriptNodeStringAt(p, *(u16*)(p + 0x14)));
    b = personRecordByName(scriptNodeStringAt(p, *(u16*)(p + 0x16)));
    if (*(s16*)(p + 0x18) == 0) {
        if (a != ua) {
            return 0;
        }
        if (b != NULL && b != ub) {
            return 0;
        }
    } else {
        if (a != NULL && a != ua && a != ub) {
            return 0;
        }
        if (b != NULL && b != ua && b != ub) {
            return 0;
        }
    }
    return 1;
}

int eventNodeCriteriaMatch(u8* p)
{
    /*P*/
    BOOL r;
    u32 h;
    int i;
    FlagTable* q;
    const char* name;
/*E*/
    if (lbl_803E50B0.a >= 0 && lbl_803E50B0.a != *(s16*)(p + 0x14)) {
        return 0;
    }
    if (lbl_803E50B0.b >= 0 && lbl_803E50B0.b != *(s16*)(p + 0x16)) {
        return 0;
    }
    if (lbl_803E50B0.c != 0 && lbl_803E50B0.c != *(s16*)(p + 0x18)) {
        return 0;
    }
    name = scriptNodeStringAt(p, *(u16*)(p + 0x1a));
    FLAG_GET_R(r, q, name, h, i);
    if (r) {
        return 0;
    }
    lbl_803E50B0.a = *(s16*)(p + 0x14);
    lbl_803E50B0.b = *(s16*)(p + 0x16);
    lbl_803E50B0.c = *(s16*)(p + 0x18);
    return 1;
}
#pragma pop

}
