#include "game/names.h"
/* EQUIVALENT (register-only, round 19): conversationNodeSpawn at regs level (3 words: counter r28 for r29); round 12 fragment made self-contained, use_lmw_stmw on. */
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
BOOL kind19NodeExists(int a, int b);


#pragma push
#pragma use_lmw_stmw on
#pragma auto_inline off

int epilogueNodeMatchTest(u8* p);

#pragma pop

int epilogueNodeSpawn(u8* u, void* parent);


}

#pragma use_lmw_stmw on
/* ---- from build/tmp/r19hpbs/frag_da0998.cpp ---- */
extern "C" {
/* conversationNodeSpawn (from ../fn_800A04C8.cpp): 3 of 97 words: counter wants r29, ours r28. Inputs from ../fn_800A04C8.cpp. */
void conversationNodeSpawn(int n, void* parent)
{
    /*P*/
    u8* p;
    void* proc;
    u32 h;
    const char* name;
    int i;
    FlagTable* q;
/*E*/
    p = evNth(n);
    lbl_803E50B0.e = 0;
    proc = spriteCreateActive(lbl_80381B80, parent);
    flagClrBit(&lbl_803CAB38, flagFind(&lbl_803CAB38, lbl_80364B30));
    lbl_804CB700 &= ~1;
    ((RunBits*)&lbl_804CB700)->b4 = 0;
#if TARGET_PC
    *(u32*)(scriptVmGetCurrent() + 0x20) = fe10_c32((const void*)(proc));
#else
    *(void**)(scriptVmGetCurrent() + 0x20) = proc;
#endif
    scriptVmPushFrame(scriptVmGetCurrent(), p);
    scriptVmRunAndPop(scriptVmGetCurrent());
    if (scriptVmStatus() == 0) {
        u8* c = scriptVmGetCurrent();
        u8 z = 0;
        *(int*)(c + 0x20) = z;
        lbl_803C8DA0[0xa1] = z;
        nodeDestroy(proc);
    }
}
}
