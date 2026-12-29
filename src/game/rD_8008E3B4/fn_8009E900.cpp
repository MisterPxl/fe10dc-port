#include "game/names.h"
/* Event triggers: 0x8009E900..0x8009F630. */
#include "game/rD_8008E3B4/types.h"

extern "C" {

#if TARGET_PC
typedef struct FlagTable {
    u8 pad0[0x11];
    u8 b11;             /* 0x11 */
    s16 s12;            /* 0x12 */
    u8 pad14[0x144 - 0x14];
    FE10_P32(char) names[0x80];  /* 0x144 */
    u32 hashes[0x80];   /* 0x344 */
    u8 bits[0x10];      /* 0x544 */
    u8 pad554[0x988 - 0x554];
} FlagTable;
#else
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
#endif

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
#if TARGET_PC
FE10_PROTO void * scriptVmStatus(void);
#else
int scriptVmStatus(void);
#endif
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
#if TARGET_PC
int fe10_scripts_event_skip(const void* header); /* port/mods: 1 = a script mod skips this event */
#endif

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

#if TARGET_PC
struct RunBits { u32 b1 : 1; u32 b2 : 1; u32 b4 : 1; u32 pad : 29; };  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
struct RunBits { u32 pad : 29; u32 b4 : 1; u32 b2 : 1; u32 b1 : 1; };
#endif

#pragma push
#pragma use_lmw_stmw on
void eventCallerStep(EvProc* e)
{
    /*P*/
    const char* name;
    void* p;
    u8* s;
    u32 z;
    u32 h;
    int i;
    FlagTable* q;
/*E*/
    z = 0;
    while (e->cur != NULL) {
#if TARGET_PC
        if ((s8)e->cur[0xc] == e->kind && e->cond(e->cur) && !fe10_scripts_event_skip(e->cur)) /* skipped: as if the trigger did not match */
#else
        if ((s8)e->cur[0xc] == e->kind && e->cond(e->cur))
#endif
        {
            s = e->cur;
#if TARGET_PC
            if ((int)(((u8*)fe10_p32(*(u32*)(s + 8))))[3] != 0x53)
#else
            if ((int)(*(u8**)(s + 8))[3] != 0x53)
#endif
            {
                int r;
                p = spriteCreateActive(lbl_80381B80, e);
                name = lbl_80364B30;
                i = flagFindR(q, name, h);
                flagClrBit(&lbl_803CAB38, i);
                lbl_804CB700 &= ~1;
                ((RunBits*)&lbl_804CB700)->b4 = 0;
#if TARGET_PC
                *(u32*)(scriptVmGetCurrent() + 0x20) = fe10_c32((const void*)(p));
#else
                *(void**)(scriptVmGetCurrent() + 0x20) = p;
#endif
                scriptVmPushFrame(scriptVmGetCurrent(), s);
                scriptVmRunAndPop(scriptVmGetCurrent());
                if (scriptVmStatus() == 0) {
                    *(u32*)(scriptVmGetCurrent() + 0x20) = z;
                    lbl_803C8DA0[0xa1] = z;
                    nodeDestroy(p);
                    r = 1;
                } else {
                    r = 0;
                }
                if (r == 0) {
                    e->cur = scriptNodeNext(e->cur);
                    if (e->cur == NULL) {
                        break;
                    }
                    return;
                }
            }
        }
        e->cur = scriptNodeNext(e->cur);
    }
    nodeUnblock(e);
}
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

int kind3NodeMatchSpawn(void* parent)
{
    u8* p = scriptNodeNext(NULL);
    BOOL found;
    while (p != NULL) {
        if ((int)p[0xc] == 3 && evCheck(p)) {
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
    return evRun(parent, 3, turnWindowActive);
}

int kind6NodeMatchSpawn(void* parent)
{
    u8* p = scriptNodeNext(NULL);
    BOOL found;
    while (p != NULL) {
        if ((int)p[0xc] == 6 && evCheck(p)) {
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
    return evRun(parent, 6, turnWindowActive);
}

#pragma push
#pragma auto_inline off
int eventFlagBitFromNodeName(u8* p)
{
    /*P*/
    u32 h;
    int i;
    FlagTable* q;
    const char* name;
/*E*/
    name = scriptNodeStringAt(p, *(u16*)(p + 0x14));
    if (*name == 0) {
        return 0;
    }
    i = flagFindR(q, name, h);
    return flagGetBit(&lbl_803CAB38, i);
}
#pragma pop

#pragma push
#pragma use_lmw_stmw on
#pragma pop


int kindEntryIsDownedCombatant(u8* p)
{
    void* pid = personRecordByName(scriptNodeStringAt(p, *(u16*)(p + 0x14)));
    u8* u = (u8*)battleDownedCombatant(lbl_803C8E80);
    if (u == NULL) {
        return 0;
    }
#if TARGET_PC
    return ((void*)fe10_p32(*(uint32_t*)(u + 0xec))) == pid;
#else
    return *(void**)(u + 0xec) == pid;
#endif
}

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

int battleTalkSpawn(void* parent)
{
    int r;
    if (battleDownedCombatant(lbl_803C8E80) == NULL) {
        return 0;
    }
    if (evAny2(0xb)) {
        r = evRun(parent, 0xb, kindEntryIsDownedCombatant);
        lbl_804CB700 |= 4;
        return r;
    }
    if (*(u32*)gameDataSettingsPtr(&lbl_803CAB38) & 3) {
        return 0;
    }
    if (evAny2(0xa)) {
        r = evRun(parent, 0xa, kindEntryIsDownedCombatant);
        lbl_804CB700 |= 4;
        return r;
    }
    r = scriptDefaultDieTalk() != 0;
    if (r) {
        lbl_804CB700 |= 4;
    }
    return r;
}

#pragma push
#pragma use_lmw_stmw on
int triangleAttackTalkOpen(void* ctx)
{
    char buf[0x40];
    /*P*/
    u32 h;
    int i;
    u8* u;
    FlagTable* w;
    void* q;
/*E*/
    if (!(*(u32*)(lbl_803C8E80 + 0x15ec) & 0x1000)) {
        return 0;
    }
#if TARGET_PC
    u = ((u8*)fe10_p32(*(u32*)(lbl_803C8E80 + 0x3f0)));
#else
    u = *(u8**)(lbl_803C8E80 + 0x3f0);
#endif
#if TARGET_PC
    fn_80290D04(buf, 0x3f, lbl_80364B30 + 0x2f, personRecordNameStringPtr(((void*)fe10_p32(*(u32*)(u + 0xec)))));
#else
    fn_80290D04(buf, 0x3f, lbl_80364B30 + 0x2f, personRecordNameStringPtr(*(void**)(u + 0xec)));
#endif
    i = flagFindR(w, buf, h);
    flagSetBit(&lbl_803CAB38, i);
#if TARGET_PC
    q = talkKeyBuildSingleAlt(((void*)fe10_p32(*(u32*)(u + 0xec))));
#else
    q = talkKeyBuildSingleAlt(*(void**)(u + 0xec));
#endif
    if (residentSymbolFind(q) == NULL) {
        return 0;
    }
    talkOpenById(q, ctx);
    return 1;
}
#pragma pop

}
