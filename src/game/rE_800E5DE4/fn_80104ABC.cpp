#include "game/names.h"
#include "game/rE_800E5DE4/types.h"
#pragma auto_inline off

/* The map-unit process classes live in one data block at lbl_80385050. The
 * original addresses all of them off one base register (addi rN, rBase, 0x0),
 * which only file statics reproduce. Offsets match the lbl_ symbols, the block
 * base is lbl_80385050 in all three functions (read from the asm). */
#if TARGET_PC
typedef struct Probe { u8 pad[0x30]; FE10_P32(void) a; } Probe;
#else
typedef struct Probe { u8 pad[0x30]; void* a; } Probe;
#endif

#if TARGET_PC
/* host: Proc_Find / Proc_ForEach / kill compare the script address, so these must be the
   window process scripts the game starts its map-unit procs from (gen_data kind script, Wii
   layout: offsets inside a merged object stay as on the Wii), not file statics (with statics
   unit escape never stopped an E_MuWalk and unitProcsAnyActive never saw a running map-unit proc) */
extern "C" u8 lbl_80385050[], lbl_80385070[], lbl_80385090[], lbl_803850B0[], lbl_803850C8[], lbl_80385120[],
    lbl_80385148[], lbl_80385198[], lbl_803851C8[], lbl_80385290[], lbl_803853E8[], lbl_8038541C[],
    lbl_80385450[], lbl_80385518[], lbl_803855CC[], lbl_80385678[];
#define c000 lbl_80385050
#define c020 lbl_80385070
#define c040 lbl_80385090
#define c060 lbl_803850B0
#define c078 lbl_803850C8
#define c0A8 (lbl_803850C8 + 0x30)
#define c0D0 lbl_80385120
#define c0F8 lbl_80385148
#define c120 (lbl_80385148 + 0x28)
#define c148 lbl_80385198
#define c178 lbl_803851C8
#define c240 lbl_80385290
#define c398 lbl_803853E8
#define c3CC lbl_8038541C
#define c400 lbl_80385450
#define c4C8 lbl_80385518
#define c57C lbl_803855CC
#define c628 lbl_80385678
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
static u8 c240[0x158];
static u8 c398[0x34];
static u8 c3CC[0x34];
static u8 c400[0xC8];
static u8 c4C8[0xB4];
static u8 c57C[0xAC];
static u8 c628[0x50];
#endif

extern "C" {
extern void* nodeTableFirstResultForScript(void*, void*, Probe*);
extern void unitProcNodeSameUnitDestroy(void* a, void* b);
extern void* procFindByScript(void*);
extern void nodeTableDestroyByScript(void*);

static inline void Stop(u8* cls, void* u) {
    Probe s;
    s.a = u;
    nodeTableFirstResultForScript(cls, unitProcNodeSameUnitDestroy, &s);
}
void unitProcNodesDestroyForUnit(void* u) {
    Stop(c000, u);
    Stop(c020, u);
    Stop(c078, u);
    Stop(c0A8, u);
    Stop(c0D0, u);
    Stop(c120, u);
    Stop(c0F8, u);
    Stop(c040, u);
    Stop(c060, u);
    Stop(c178, u);
    Stop(c4C8, u);
    Stop(c148, u);
    Stop(c57C, u);
    Stop(c628, u);
    Stop(c240, u);
}
int unitProcsAnyActive(void) {
    if (procFindByScript(c000)) return 1;
    if (procFindByScript(c020)) return 1;
    if (procFindByScript(c078)) return 1;
    if (procFindByScript(c0A8)) return 1;
    if (procFindByScript(c0D0)) return 1;
    if (procFindByScript(c120)) return 1;
    if (procFindByScript(c0F8)) return 1;
    if (procFindByScript(c4C8)) return 1;
    if (procFindByScript(c57C)) return 1;
    if (procFindByScript(c628)) return 1;
    if (procFindByScript(c148)) return 1;
    if (procFindByScript(c240)) return 1;
    if (procFindByScript(c398)) return 1;
    if (procFindByScript(c3CC)) return 1;
    return procFindByScript(c400) != 0;
}
void unitProcsDestroyAll(void) {
    nodeTableDestroyByScript(c000);
    nodeTableDestroyByScript(c020);
    nodeTableDestroyByScript(c078);
    nodeTableDestroyByScript(c0A8);
    nodeTableDestroyByScript(c0D0);
    nodeTableDestroyByScript(c120);
    nodeTableDestroyByScript(c0F8);
    nodeTableDestroyByScript(c4C8);
    nodeTableDestroyByScript(c57C);
    nodeTableDestroyByScript(c628);
    nodeTableDestroyByScript(c148);
    nodeTableDestroyByScript(c178);
    nodeTableDestroyByScript(c240);
    nodeTableDestroyByScript(c398);
    nodeTableDestroyByScript(c3CC);
    nodeTableDestroyByScript(c400);
}
}
