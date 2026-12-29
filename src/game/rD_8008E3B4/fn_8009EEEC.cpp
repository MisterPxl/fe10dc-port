#include "game/names.h"
/* Exact (round m26): kind1NodeFlagSpawn and kind2NodeMatchSpawn (event triggers). The unit loop of clearUnitFlags takes the unit
   array base into a local before the loop and picks the unit with `if (n) u = base + (n - 1) * 0x3F0; else u = 0;`
   (the ternary/inline forms put i and u in r8/r10 instead of r10/r8). */
/* Event triggers: 0x8009E900..0x8009F630. */
#include "game/rD_8008E3B4/types.h"

extern "C" {

typedef struct FlagTable {
    u8 pad0[0x11];
    u8 b11;             /* 0x11 */
    s16 s12;            /* 0x12 */
    u8 pad14[0x144 - 0x14];
    char* names[0x80];  /* 0x144 */
    u32 hashes[0x80];   /* 0x344 */
    u8 bits[0x10];      /* 0x544 */
    u8 pad554[0x988 - 0x554];
} FlagTable;

extern FlagTable lbl_803CAB38;
u32 stringHash(const char* s);        /* string hash */
int fn_80291188(const char* a, const char* b); /* strcmp */

extern u32 lbl_804CB700;
extern u8* lbl_804CB810;
extern char lbl_80364B30[];
extern u8 lbl_80381B80[];
extern u8 lbl_80381BD4[];
extern u8 lbl_803C8DA0[];
extern u8 lbl_803C8E80[];
extern u8 lbl_803E50B0[];
extern u8 lbl_803EC898[];

u8* scriptVmGetCurrent(void);
int scriptVmStatus(void);
u8* scriptNodeNext(void* p);
void* spriteCreateActive(void* cls, void* parent);
void scriptVmPushFrame(void* ctx, void* p);
void scriptVmRunAndPop(void* ctx);
void nodeDestroy(void* p);
void nodeUnblock(void* p);
char* scriptNodeStringAt(void* p, int ofs);
int turnWindowActive(u8* p);
void* personRecordByName(void* x);
void* battleDownedCombatant(void* x);
void moveLimitViewStop(void);
void infoPanelsFadeOut(void);
void armyRelationTableBuild(u8* mask, int k);
void mapUnitsAndFogRefresh(void* map);
void armyTeamBytesSet(void* p, int k);
void achievementListBuild(void);
int scriptDefaultDieTalk(void);
u8* gameDataSettingsPtr(void* p);
char* personRecordNameStringPtr(void* pid);
void* talkKeyBuildSingleAlt(void* pid);
void* residentSymbolFind(void* p);
int fn_80290D04(char* buf, int n, const char* fmt, ...);
void talkOpenById(void* ctx, void* p);

typedef int (*EvCond)(u8*);
typedef struct EvProc {
    u8 pad0[0x30];
    u8* cur;     /* 0x30 */
    int kind;    /* 0x34 */
    EvCond cond; /* 0x38 */
} EvProc;

static inline int flagFind(FlagTable* t, const char* const& name)
{
    u32 h = stringHash(name);
    int i;
    for (i = 0; i < 0x80; i++) {
        if (h == t->hashes[i] && fn_80291188(t->names[i], name) == 0) {
            return i;
        }
    }
    return -1;
}

static inline BOOL flagSlotUsed(FlagTable* t, int i)
{
    return i >= 0 && i < 0x80 && t->names[i] != NULL;
}

static inline void flagClearBit(FlagTable* t, int i)
{
    if (i >= 0 && i < 0x80) {
        t->bits[i >> 3] &= ~(1 << (i & 7));
    }
}

static inline void flagRegist(char* name)
{
    int i;
    if (flagFind(&lbl_803CAB38, name) < 0) {
        for (i = 0; i < 0x80; i++) {
            if (!flagSlotUsed(&lbl_803CAB38, i)) {
                lbl_803CAB38.names[i] = name;
                lbl_803CAB38.hashes[i] = stringHash(name);
                flagClearBit(&lbl_803CAB38, i);
                break;
            }
        }
    }
}

static inline BOOL flagTestBit(FlagTable* t, int i)
{
    if (i < 0 || i >= 0x80) {
        return 0;
    }
    return (t->bits[i >> 3] & (1 << (i & 7))) != 0;
}

static inline BOOL flagGetBit(FlagTable* t, int i)
{
    if (i < 0 || i >= 0x80) {
        return 0;
    }
    return flagTestBit(t, i);
}

static inline BOOL flagGet(FlagTable* t, const char* name)
{
    if (name[0] == 0) {
        return 0;
    }
    return flagGetBit(t, flagFind(t, name));
}

static inline void flagSetBit3(FlagTable* t, int i)
{
    if (i < 0 || i >= 0x80) {
        return;
    }
    t->bits[i >> 3] |= (1 << (i & 7));
}

static inline void flagSetBit2(FlagTable* t, int i)
{
    if (i < 0 || i >= 0x80) {
        return;
    }
    flagSetBit3(t, i);
}

static inline void flagSetBit(FlagTable* t, int i)
{
    if (i < 0 || i >= 0x80) {
        return;
    }
    flagSetBit2(t, i);
}

static inline void flagClrBit3(FlagTable* t, int i)
{
    if (i < 0 || i >= 0x80) {
        return;
    }
    t->bits[i >> 3] &= ~(1 << (i & 7));
}

static inline void flagClrBit2(FlagTable* t, int i)
{
    if (i < 0) {
        return;
    }
    flagClrBit3(t, i);
}

static inline void flagClrBit(FlagTable* t, int i)
{
    if (i < 0 || i >= 0x80) {
        return;
    }
    flagClrBit2(t, i);
}

static inline int flagFindV(FlagTable* t, const char* name)
{
    u32 h = stringHash(name);
    int i;
    for (i = 0; i < 0x80; i++) {
        if (h == t->hashes[i] && fn_80291188(t->names[i], name) == 0) {
            return i;
        }
    }
    return -1;
}

static inline int flagFindR(FlagTable*& q, const char* name, u32& h)
{
    int k;
    h = stringHash(name);
    q = &lbl_803CAB38;
    for (k = 0; k < 0x80; k++, q = (FlagTable*)((u32*)q + 1)) {
        if (h == q->hashes[0] && fn_80291188(q->names[0], name) == 0) {
            return k;
        }
    }
    return -1;
}

struct RunBits { u32 pad : 29; u32 b4 : 1; u32 b2 : 1; u32 b1 : 1; };

#pragma push
#pragma use_lmw_stmw on

void eventCallerStep(EvProc* e);

#pragma pop

static inline BOOL evCheck(u8* p)
{
    s16 m = *(s16*)(p + 0x18);
    if (m >= 0 && m != lbl_803CAB38.b11) {
        return 0;
    }
    if (*(s16*)(p + 0x14) == 0) {
        return 1;
    }
    if (*(s16*)(p + 0x14) > lbl_803CAB38.s12) {
        return 0;
    }
    return *(s16*)(p + 0x16) >= lbl_803CAB38.s12;
}

static inline int evRun(void* parent, int kind, EvCond c)
{
    EvProc* q;
    lbl_803E50B0[0xa] = 0;
    q = (EvProc*)spriteCreateActive(lbl_80381BD4, parent);
    q->kind = kind;
    q->cond = c;
    return 1;
}
int kind3NodeMatchSpawn(void* parent);

int kind6NodeMatchSpawn(void* parent);


#pragma push
#pragma auto_inline off

int eventFlagBitFromNodeName(u8* p);

#pragma pop

#pragma push
#pragma use_lmw_stmw on
#pragma pop

int kindEntryIsDownedCombatant(u8* p);


static inline BOOL evAny2(int kind)
{
    u8* p = scriptNodeNext(NULL);
    while (p != NULL) {
        if ((int)p[0xc] == kind && kindEntryIsDownedCombatant(p)) {
            return 1;
        }
        p = scriptNodeNext(p);
    }
    return 0;
}
int battleTalkSpawn(void* parent);


#pragma push
#pragma use_lmw_stmw on

int triangleAttackTalkOpen(void* ctx);

#pragma pop

}

/* ---- from build/tmp/r19hpbs/frag_eeec.cpp ---- */
extern "C" {
static inline BOOL evAny(int kind)
{
    u8* p = scriptNodeNext(NULL);
    while (p != NULL) {
        if ((int)p[0xc] == kind && eventFlagBitFromNodeName(p)) {
            return 1;
        }
        p = scriptNodeNext(p);
    }
    return 0;
}
static inline u8* unitAt(int i)
{
    int z = (u8)i;
    if (z) {
        return lbl_804CB810 + (z - 1) * 0x3f0;
    }
    return NULL;
}
/* Clear flag bits 0 and 11 on every unit of the sides in mask 5. */
static inline void clearUnitFlags(void)
{
    u8 mask[0x10];
    int i;
    u8* base;
    u8* u;
    armyRelationTableBuild(mask, 5);
    base = lbl_804CB810;
    for (i = 1; i < 0xFF; i++) {
        u8 n = i;
        if (n) u = base + (n - 1) * 0x3F0; else u = 0;
        if (*(void**)(u + 0xEC) && mask[*(*(u8**)(u + 0xF4) + 8)]) {
            *(u64*)(u + 0x108) &= ~1ULL;
            *(u64*)(u + 0x108) &= ~0x800ULL;
        }
    }
}
#pragma push
#pragma use_lmw_stmw on
int kind1NodeFlagSpawn(void* parent)
{
    if (!evAny(1)) {
        return 0;
    }
    if (flagGet(&lbl_803CAB38, lbl_80364B30 + 0x23)) {
        return 0;
    }
    moveLimitViewStop();
    infoPanelsFadeOut();
    clearUnitFlags();
    mapUnitsAndFogRefresh(lbl_803EC898);
    armyTeamBytesSet((u8*)&lbl_803CAB38 + 0x134, 0);
    armyTeamBytesSet((u8*)&lbl_803CAB38 + 0x13c, 3);
    achievementListBuild();
    return evRun(parent, 1, eventFlagBitFromNodeName);
}

#pragma pop
/* kind2NodeMatchSpawn (from ../fn_8009E900.cpp): 22 of 122 words: same unit loop as kind1NodeFlagSpawn. */
int kind2NodeMatchSpawn(void* parent)
{
    if (!evAny(2)) {
        return 0;
    }
    moveLimitViewStop();
    infoPanelsFadeOut();
    clearUnitFlags();
    mapUnitsAndFogRefresh(lbl_803EC898);
    armyTeamBytesSet((u8*)&lbl_803CAB38 + 0x134, 0);
    armyTeamBytesSet((u8*)&lbl_803CAB38 + 0x13c, 3);
    return evRun(parent, 2, eventFlagBitFromNodeName);
}
}
