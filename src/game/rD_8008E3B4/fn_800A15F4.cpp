#include "game/names.h"
/* Event trigger condition for kind 0x13 entries (from round 12's near miss; names guessed).
   Same declarations as fn_800A04C8.cpp. */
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

#pragma push
#pragma use_lmw_stmw on
/* The current unit's person data; the accessor ranks id like the original. */
#if TARGET_PC
static inline void* curPid() { return ((void*)fe10_p32(*(uint32_t*)(lbl_803CA870.a + 0xec))); }
#else
static inline void* curPid() { return *(void**)(lbl_803CA870.a + 0xec); }
#endif

int kind19NodeMatchTest(u8* p)
{
    void* id;
    char* name = scriptNodeStringAt(p, *(u16*)(p + 0x1a));
    if (name != NULL && *name != 0) {
        if (flagHas(&lbl_803CAB38, (const char*)name)) {
            if (flagGet(&lbl_803CAB38, (const char*)name)) {
                return 0;
            }
        } else if (residentSymbolFind(name)) {
            scriptVmPushWord(scriptVmGetCurrent(), lbl_803E50B0.a);
            scriptVmPushWord(scriptVmGetCurrent(), lbl_803E50B0.b);
            if (!scriptVmLoadByName(scriptVmGetCurrent(), name)) {
                return 0;
            }
        } else {
            return 0;
        }
    }
    if (*(s16*)(p + 0x16) >= 0 && lbl_803E50B0.a != *(s16*)(p + 0x16)) {
        return 0;
    }
    if (*(s16*)(p + 0x18) >= 0 && lbl_803E50B0.b != *(s16*)(p + 0x18)) {
        return 0;
    }
    id = curPid();
    if (id != (void*)personRecordByName(scriptNodeStringAt(p, *(u16*)(p + 0x14)))) {
        return 0;
    }
    return 1;
}

#pragma pop
}
