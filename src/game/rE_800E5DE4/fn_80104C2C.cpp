#include "game/names.h"
#include "game/rE_800E5DE4/types.h"
#pragma auto_inline off

/* Same stand-in statics as fn_80104ABC.cpp: the classes live in one data block at lbl_80385050. */
#if TARGET_PC
typedef struct Probe { u8 pad[0x30]; FE10_P32(void) a; } Probe;
#else
typedef struct Probe { u8 pad[0x30]; void* a; } Probe;
#endif

#if TARGET_PC
/* host: the window process scripts, not file statics (see fn_80104ABC.cpp) */
extern "C" u8 lbl_80385050[], lbl_80385070[], lbl_80385090[], lbl_803850B0[], lbl_803850C8[], lbl_80385120[], lbl_80385148[], lbl_80385198[], lbl_803851C8[], lbl_80385290[], lbl_8038536C[], lbl_803853A0[], lbl_803853E8[], lbl_8038541C[], lbl_80385450[], lbl_80385484[], lbl_803854D0[], lbl_80385518[], lbl_803855CC[], lbl_80385678[];
#define c000 lbl_80385050
#define c020 lbl_80385070
#define c040 lbl_80385090
#define c060 lbl_803850B0
#define c078 lbl_803850C8
#define c0D0 lbl_80385120
#define c0F8 lbl_80385148
#define c148 lbl_80385198
#define c178 lbl_803851C8
#define c240 lbl_80385290
#define c31C lbl_8038536C
#define c350 lbl_803853A0
#define c398 lbl_803853E8
#define c3CC lbl_8038541C
#define c400 lbl_80385450
#define c434 lbl_80385484
#define c480 lbl_803854D0
#define c4C8 lbl_80385518
#define c57C lbl_803855CC
#define c628 lbl_80385678
#define c0A8 (lbl_803850C8 + 0x30)
#define c120 (lbl_80385148 + 0x28)
#else
static u8 c000[0x20];
static u8 c020[0x20];
static u8 c040[0x20];
static u8 c060[0x18];
static u8 c078[0x30];
static u8 c0A8[0x28];
static u8 c0D0[0x28];
static u8 c0F8[0x28];
static u8 c120[0x28];
static u8 c148[0x30];
static u8 c178[0xC8];
static u8 c240[0xDC];
static u8 c31C[0x34];
static u8 c350[0x48];
static u8 c398[0x34];
static u8 c3CC[0x34];
static u8 c400[0x34];
static u8 c434[0x4C];
static u8 c480[0x48];
static u8 c4C8[0xB4];
static u8 c57C[0xAC];
static u8 c628[0x50];
#endif

extern "C" {
extern void* nodeTableFirstResultForScript(void*, void*, Probe*);
extern void unitProcNodeSameUnitFind(void* a, void* b);

static inline void* Has(u8* cls, void* u) {
    Probe s;
    s.a = u;
    return nodeTableFirstResultForScript(cls, unitProcNodeSameUnitFind, &s);
}
u32 unitHasActiveProc(void* u) {
    if (Has(c000, u)) return 1;
    if (Has(c020, u)) return 1;
    if (Has(c078, u)) return 1;
    if (Has(c0A8, u)) return 1;
    if (Has(c0D0, u)) return 1;
    if (Has(c120, u)) return 1;
    if (Has(c0F8, u)) return 1;
    if (Has(c4C8, u)) return 1;
    if (Has(c148, u)) return 1;
    if (Has(c57C, u)) return 1;
    if (Has(c628, u)) return 1;
    if (Has(c240, u)) return 1;
    if (Has(c350, u)) return 1;
    if (Has(c31C, u)) return 1;
    if (Has(c434, u)) return 1;
    if (Has(c400, u)) return 1;
    if (Has(c3CC, u)) return 1;
    if (Has(c398, u)) return 1;
    return Has(c480, u) != 0;
}
}
