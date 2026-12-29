#include "game/names.h"
#include "game/rC2_8005259C/base.h"
struct Rec { u8 b0, b1; u16 h2; u32 w4; s16 h8; s16 ha; int wc; };
struct GS { u8 pad[0x10]; u8 b10; u8 p11[0x543]; Rec recs[0x3c]; };
#if TARGET_PC
struct ChapD { FE10_BP32(const char) name; };   /* chapter record (FE10Data): big-endian */
#else
struct ChapD { const char* name; };
#endif
struct Ver { u8 pad[0x24]; u32 w24; };
struct CK { u8 pad[8]; u8 b8; };
#if TARGET_PC
struct UX { u8 pad[0xec]; FE10_P32(void) ec; u8 pf0[4]; FE10_P32(CK) f4; u8 pe[0x3f0 - 0xf8]; };
#else
struct UX { u8 pad[0xec]; void* ec; u8 pf0[4]; CK* f4; u8 pe[0x3f0 - 0xf8]; };
#endif
extern "C" {
extern GS lbl_803CAB38;
extern UX* lbl_804CB810;
extern char lbl_803620E4[116];
ChapD* chapterDataFind(u8);
Ver* saveSystemBlockAddress(void);
int unitsCountByArmyMask(int);
int fn_80290DDC(char*, const char*, ...);
u32 fileTableFlagsOfName(const char*);
void residentFileLoadLinked(const char*);
void disposJoinSpawn(const char*, int);
void fileEntryReleaseInternal(const char*);
void armyRelationTableBuild(void*, int);
void unitTransformUpdate(UX*, int);
void unitInitTransformGauge(UX*);
}
static inline UX* unitAt(u8 id) {
    if (id) {
        return &lbl_804CB810[id - 1];
    }
    return 0;
}
static inline int firstFree(GS* g) {
    int i;
    for (i = 0; i < 0x3c; g = (GS*)((u8*)g + 0x10), i++) {
        if (g->recs[0].h2 == 0) {
            return i;
        }
    }
    return -1;
}

extern "C" void chapterDebugDisposLoad(void) {
    char a[0x20];
    char b[0x20];
    u8 buf[0x10];
    GS* g = &lbl_803CAB38;
    ChapD* c = chapterDataFind(g->b10);
    if (c && (saveSystemBlockAddress()->w24 & 0x20000) && firstFree(g) == 0 && unitsCountByArmyMask(5) == 0) {
        const char* s = lbl_803620E4;
#if TARGET_PC
        fn_80290DDC(a, s + 0x51, (const char*)(c->name));
#else
        fn_80290DDC(a, s + 0x51, c->name);
#endif
        fn_80290DDC(b, s + 0x5c);
        if (fileTableFlagsOfName(b) != 0x40000) {
            residentFileLoadLinked(b);
            disposJoinSpawn(a, -1);
            fileEntryReleaseInternal(b);
        }
        armyRelationTableBuild(buf, 5);
        {
            u8* p = buf;
            int i;
            for (i = 1; i <= 0xfe; i++) {
                UX* u = unitAt(i);
                if (u->ec && p[u->f4->b8]) {
                    unitTransformUpdate(u, 0);
                    unitInitTransformGauge(u);
                }
            }
        }
    }
}
