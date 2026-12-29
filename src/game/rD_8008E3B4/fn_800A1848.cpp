#include "game/names.h"
/* Round 23 (r23b), exact: kind19NodeSpawn. From equiv/fn_800A1848.cpp with evSet13's stores in the order e, a, b
   (this file's copy only; fn_800A04C8.cpp keeps a, e, b for its own functions). */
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
int kind5NodeSpawn(void* parent, int c, int a, int b);

BOOL kind5NodeExists(int c, int a, int b);

int kind5NodeCodeLookup(int a, int b);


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
char* conversationNodeNameAt(int n);

BOOL conversationNodeFlagIsSet(int n);

BOOL conversationNodeRun(int n);


#pragma push
#pragma use_lmw_stmw on

int talkNodePairOpen(u8* a, u8* b, int c, void* parent);

int kind5NodeCriteriaRun(u8* p);

#pragma pop

BOOL kind5NodeCriteriaRunFirst(int c, int a, int b);


#pragma push
#pragma use_lmw_stmw on

int kind17NodeMatchTest(u8* p);

#pragma pop

#pragma push
#pragma use_lmw_stmw on

int kind18NodeMatchTest(u8* p);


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
    lbl_803E50B0.e = 0;
    lbl_803E50B0.a = a;
    lbl_803E50B0.b = b;
}

static inline void evSet13x(s8 a, s8 b)
{
    lbl_803E50B0.e = 0;
    lbl_803E50B0.a = a;
    lbl_803E50B0.b = b;
}
BOOL kind19NodeExists(int a, int b);


#pragma push
#pragma use_lmw_stmw on
#pragma auto_inline off

int epilogueNodeMatchTest(u8* p);

#pragma pop

int epilogueNodeSpawn(u8* u, void* parent);


}

/* ---- from build/tmp/r19hpbs/frag_da1848.cpp ---- */
extern "C" {
/* kind19NodeSpawn (from ../fn_800A04C8.cpp): 6 of 67 words: volatile registers for the first three stores (want s8 value r6, base r7, zero r9). */
int kind19NodeSpawn(void* parent, int a, int b)
{
    EvProc* q;
    evSet13(a, b);
    if (!evAny13()) {
        return 0;
    }
    evSet13x(a, b);
    q = (EvProc*)spriteCreateActive(lbl_80381BD4, parent);
    q->kind = 0x13;
    q->cond = kind19NodeMatchTest;
    return 1;
}
}
