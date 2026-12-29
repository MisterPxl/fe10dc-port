#include "game/names.h"
/* Event lookups: 0x800A04C8.. */
#include "game/rD_8008E3B4/evflags.h"

extern "C" {

typedef struct EvFilter {
    s16 a;
    s16 b;
    s16 c;
    s16 d;
    s16 d2;
    u8 e;    /* 0xA */
} EvFilter;
extern EvFilter lbl_803E50B0;

extern u8 lbl_80381BD4[];
extern u8 lbl_80381B80[];
extern char lbl_80364B30[];
extern u8 lbl_803C8DA0[];
extern u32 lbl_804CB700;
#if TARGET_PC
typedef struct BattleCur {
    FE10_P32(u8) a;      FE10_P32(u8) b;      /* 0x04 */
    u8 pad8[0x18];
} BattleCur;
#else
typedef struct BattleCur {
    u8* a;      /* 0x00 */
    u8* b;      /* 0x04 */
    u8 pad8[0x18];
} BattleCur;
#endif
extern BattleCur lbl_803CA870;
#if TARGET_PC
FE10_PROTO void * scriptVmStatus(void);
#else
int scriptVmStatus(void);
#endif
void nodeDestroy(void* p);
int talkNodePersonPairMatch(u8* p);
void* supportConvoKeyBuild(void* a, void* b, int c);
void* residentSymbolFind(void* p);
void talkOpenById(void* ctx, void* p);
void* personRecordByName(void* x);
#if TARGET_PC
struct RunBits { u32 b1 : 1; u32 b2 : 1; u32 b4 : 1; u32 pad : 29; };  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
struct RunBits { u32 pad : 29; u32 b4 : 1; u32 b2 : 1; u32 b1 : 1; };
#endif
u8* scriptVmGetCurrent(void);
u8* scriptNodeNext(void* p);
void* spriteCreateActive(void* cls, void* parent);
char* scriptNodeStringAt(void* p, int ofs);
int eventNodeCriteriaMatch(u8* p);
void scriptVmPushFrame(void* ctx, void* p);
int scriptVmRunAndPop(void* ctx);
#if TARGET_PC
FE10_PROTO void scriptVmPushWord(void* ctx, p32arg);
#else
void scriptVmPushWord(void* ctx, int v);
#endif
int scriptVmLoadByName(void* ctx, void* v);
void* personRecordById(int v);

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

static inline BOOL evAny5(void)
{
    u8* p = scriptNodeNext(NULL);
    while (p != NULL) {
        if ((int)p[0xc] == 5 && eventNodeCriteriaMatch(p)) {
            return 1;
        }
        p = scriptNodeNext(p);
    }
    return 0;
}

int kind5NodeSpawn(void* parent, int c, int a, int b)
{
    EvProc* q;
    lbl_803E50B0.a = (s8)a;
    lbl_803E50B0.b = (s8)b;
    lbl_803E50B0.c = c;
    lbl_803E50B0.e = 1;
    if (!evAny5()) {
        return 0;
    }
    lbl_803E50B0.e = 0;
    q = (EvProc*)spriteCreateActive(lbl_80381BD4, parent);
    q->kind = 5;
    q->cond = eventNodeCriteriaMatch;
    return 1;
}

BOOL kind5NodeExists(int c, int a, int b)
{
    lbl_803E50B0.a = (s8)a;
    lbl_803E50B0.b = (s8)b;
    lbl_803E50B0.c = c;
    lbl_803E50B0.e = 1;
    return evAny5();
}

int kind5NodeCodeLookup(int a, int b)
{
    lbl_803E50B0.a = (s8)a;
    lbl_803E50B0.b = (s8)b;
    lbl_803E50B0.c = 0;
    lbl_803E50B0.e = 1;
    if (evAny5()) {
        return lbl_803E50B0.c;
    }
    return -1;
}

static inline u8* evNth(int n)
{
    u8* p = scriptNodeNext(NULL);
    int i = 0;
    while (p != NULL) {
        if ((int)p[0xc] == 0xe) {
            if (i++ == n) {
                break;
            }
        }
        p = scriptNodeNext(p);
    }
    return p;
}

char* conversationNodeNameAt(int n)
{
    u8* p = evNth(n);
    return scriptNodeStringAt(p, *(u16*)(p + 0x14));
}

BOOL conversationNodeFlagIsSet(int n)
{
    /*P*/
    u32 h;
    int i;
    FlagTable* q;
    const char* name;
    BOOL r;
    /*E*/
    u8* p = evNth(n);
    name = scriptNodeStringAt(p, *(u16*)(p + 0x16));
    FLAG_GET_R(r, q, name, h, i);
    return r;
}

BOOL conversationNodeRun(int n)
{
    u8* p = evNth(n);
    lbl_803E50B0.e = 1;
    scriptVmPushFrame(scriptVmGetCurrent(), p);
    return scriptVmRunAndPop(scriptVmGetCurrent()) != 0;
}

#pragma push
#pragma use_lmw_stmw on

int talkNodePairOpen(u8* a, u8* b, int c, void* parent)
{
    u8* p;
    BOOL found;
    void* s;
    if (a == NULL || b == NULL) {
        return 0;
    }
    lbl_803E50B0.d = *(s16*)(a + 0x1c);
    lbl_803E50B0.d2 = *(s16*)(b + 0x1c);
    lbl_803E50B0.a = c;
    lbl_803E50B0.e = 1;
    p = scriptNodeNext(NULL);
    while (p != NULL) {
        if ((int)p[0xc] == 0xd && talkNodePersonPairMatch(p)) {
            found = 1;
            goto done;
        }
        p = scriptNodeNext(p);
    }
    found = 0;
done:
    if (found) {
        EvProc* q;
        lbl_803E50B0.e = 0;
        q = (EvProc*)spriteCreateActive(lbl_80381BD4, parent);
        q->kind = 0xd;
        q->cond = talkNodePersonPairMatch;
        return 1;
    }
    s = supportConvoKeyBuild(a, b, c);
    if (residentSymbolFind(s)) {
        talkOpenById(s, parent);
        return 1;
    }
    return 0;
}

int kind5NodeCriteriaRun(u8* p)
{
    /*P*/
    u32 h;
    int i;
    FlagTable* q;
    const char* name;
    BOOL r;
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
    scriptVmPushFrame(scriptVmGetCurrent(), p);
    return scriptVmRunAndPop(scriptVmGetCurrent()) != 0;
}
#pragma pop

BOOL kind5NodeCriteriaRunFirst(int c, int a, int b)
{
    u8* p;
    lbl_803E50B0.a = (s8)a;
    lbl_803E50B0.b = (s8)b;
    lbl_803E50B0.c = c;
    lbl_803E50B0.e = 1;
    p = scriptNodeNext(NULL);
    while (p != NULL) {
        if ((int)p[0xc] == 5 && kind5NodeCriteriaRun(p)) {
            return 1;
        }
        p = scriptNodeNext(p);
    }
    return 0;
}

#pragma push
#pragma use_lmw_stmw on
int kind17NodeMatchTest(u8* p)
{
    /*P*/
    u32 h;
    int i;
    const char* name;
    u8* ub;
    BOOL r;
    u8* ua;
    void* id;
    void* id4;
    void* id3;
    void* id2;
    FlagTable* q;
    char* s2;
    char* s1;
/*E*/
    name = scriptNodeStringAt(p, *(u16*)(p + 0x1a));
    FLAG_GET_R(r, q, name, h, i);
    if (r) {
        return 0;
    }
    ua = lbl_803CA870.a;
    ub = lbl_803CA870.b;
    s1 = scriptNodeStringAt(p, *(u16*)(p + 0x14));
    s2 = scriptNodeStringAt(p, *(u16*)(p + 0x16));
#if TARGET_PC
    if (*s1 != 0 && (id = (void*)fe10_p32(*(u32*)(ua + 0xec)), personRecordByName(s1) != id) &&
        (*(s16*)(p + 0x18) == 0 || (*s2 != 0 && (id2 = ((void*)fe10_p32(*(u32*)(ua + 0xec))), personRecordByName(s2) != id2))))
#else
    if (*s1 != 0 && (id = *(void**)(ua + 0xec), personRecordByName(s1) != id) &&
        (*(s16*)(p + 0x18) == 0 || (*s2 != 0 && (id2 = *(void**)(ua + 0xec), personRecordByName(s2) != id2))))
#endif
        {
        return 0;
    }
#if TARGET_PC
    if (*s2 != 0 && (id3 = (void*)fe10_p32(*(u32*)(ub + 0xec)), personRecordByName(s2) != id3) &&
        (*(s16*)(p + 0x18) == 0 || (*s1 != 0 && (id4 = ((void*)fe10_p32(*(u32*)(ub + 0xec))), personRecordByName(s1) != id4))))
#else
    if (*s2 != 0 && (id3 = *(void**)(ub + 0xec), personRecordByName(s2) != id3) &&
        (*(s16*)(p + 0x18) == 0 || (*s1 != 0 && (id4 = *(void**)(ub + 0xec), personRecordByName(s1) != id4))))
#endif
        {
        return 0;
    }
    return 1;
}
#pragma pop

#pragma push
#pragma use_lmw_stmw on
int kind18NodeMatchTest(u8* p)
{
    /*P*/
    void* x;
    void* y;
    void* b;
    u32 h;
    const char* name;
    int i;
    FlagTable* q;
    BOOL r;
    void* z;
    void* a;
    void* c;
    u8* u;
    u8* v;
/*E*/
    name = scriptNodeStringAt(p, *(u16*)(p + 0x1c));
    FLAG_GET_R(r, q, name, h, i);
    if (r) {
        return 0;
    }
#if TARGET_PC   /* not set when neither fighter has a third unit (+0xf8): no match, as the Wii's leftover registers */
    x = NULL;
    y = NULL;
    z = NULL;
#endif
    a = NULL;
    b = NULL;
    c = NULL;
    if (scriptNodeStringAt(p, *(u16*)(p + 0x14))) {
        a = personRecordByName(scriptNodeStringAt(p, *(u16*)(p + 0x14)));
    }
    if (scriptNodeStringAt(p, *(u16*)(p + 0x16))) {
        b = personRecordByName(scriptNodeStringAt(p, *(u16*)(p + 0x16)));
    }
    if (scriptNodeStringAt(p, *(u16*)(p + 0x18))) {
        c = personRecordByName(scriptNodeStringAt(p, *(u16*)(p + 0x18)));
    }
    u = lbl_803CA870.a;
#if TARGET_PC
    if (((u8*)fe10_p32(*(u32*)(u + 0xf8))) != NULL)
#else
    if (*(u8**)(u + 0xf8) != NULL)
#endif
    {
#if TARGET_PC
        x = ((void*)fe10_p32(*(u32*)(u + 0xec)));
#else
        x = *(void**)(u + 0xec);
#endif
#if TARGET_PC
        y = ((void*)fe10_p32(*(u32*)(lbl_803CA870.b + 0xec)));
#else
        y = *(void**)(lbl_803CA870.b + 0xec);
#endif
#if TARGET_PC
        z = ((void*)fe10_p32(*(u32*)(((u8*)fe10_p32(*(u32*)(u + 0xf8))) + 0xec)));
#else
        z = *(void**)(*(u8**)(u + 0xf8) + 0xec);
#endif
    } else {
        v = lbl_803CA870.b;
#if TARGET_PC
        if (((u8*)fe10_p32(*(u32*)(v + 0xf8))) != NULL)
#else
        if (*(u8**)(v + 0xf8) != NULL)
#endif
        {
#if TARGET_PC
            x = ((void*)fe10_p32(*(u32*)(v + 0xec)));
#else
            x = *(void**)(v + 0xec);
#endif
#if TARGET_PC
            y = ((void*)fe10_p32(*(u32*)(u + 0xec)));
#else
            y = *(void**)(u + 0xec);
#endif
#if TARGET_PC
            z = ((void*)fe10_p32(*(u32*)(((u8*)fe10_p32(*(u32*)(v + 0xf8))) + 0xec)));
#else
            z = *(void**)(*(u8**)(v + 0xf8) + 0xec);
#endif
        }
    }
    if ((a == NULL || a == x) && (b == NULL || b == y) && (c == NULL || c == z)) {
        return 1;
    }
    if (*(s16*)(p + 0x1a) != 0 && (a == NULL || a == y) && (b == NULL || b == x) &&
        (c == NULL || c == z)) {
        return 1;
    }
    return 0;
}

#pragma pop

int kind19NodeMatchTest(u8* p);

static inline BOOL evAny13(void)
{
    u8* p = scriptNodeNext(NULL);
    while (p != NULL) {
        if ((int)p[0xc] == 0x13 && kind19NodeMatchTest(p)) {
            return 1;
        }
        p = scriptNodeNext(p);
    }
    return 0;
}

static inline void evSet13(s8 a, s8 b)
{
    lbl_803E50B0.a = a;
    lbl_803E50B0.e = 0;
    lbl_803E50B0.b = b;
}

static inline void evSet13x(s8 a, s8 b)
{
    lbl_803E50B0.e = 0;
    lbl_803E50B0.a = a;
    lbl_803E50B0.b = b;
}


BOOL kind19NodeExists(int a, int b)
{
    lbl_803E50B0.a = (s8)a;
    lbl_803E50B0.e = 0;
    lbl_803E50B0.b = (s8)b;
    return evAny13();
}

#pragma push
#pragma use_lmw_stmw on
#pragma auto_inline off
int epilogueNodeMatchTest(u8* p)
{
    char* name = scriptNodeStringAt(p, *(u16*)(p + 0x16));
    char* s;
    if (name != NULL && *name != 0) {
        if (flagHas(&lbl_803CAB38, (const char*)name)) {
            if (flagGet(&lbl_803CAB38, (const char*)name)) {
                return 0;
            }
        } else if (!scriptVmLoadByName(scriptVmGetCurrent(), name)) {
            return 0;
        }
    }
    s = scriptNodeStringAt(p, *(u16*)(p + 0x14));
    if (*s != 0) {
        void* id = personRecordByName(s);
        if (personRecordById(lbl_803E50B0.d) != id) {
            return 0;
        }
    }
    return 1;
}
#pragma pop

int epilogueNodeSpawn(u8* u, void* parent)
{
    u8* p;
    BOOL found;
    EvProc* q;
    lbl_803E50B0.e = 0;
    lbl_803E50B0.d = *(s16*)(u + 0x1c);
    p = scriptNodeNext(NULL);
    while (p != NULL) {
        if ((int)p[0xc] == 0x14 && epilogueNodeMatchTest(p)) {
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
    lbl_803E50B0.d = *(s16*)(u + 0x1c);
    q = (EvProc*)spriteCreateActive(lbl_80381BD4, parent);
    q->kind = 0x14;
    q->cond = epilogueNodeMatchTest;
    return 1;
}

}
