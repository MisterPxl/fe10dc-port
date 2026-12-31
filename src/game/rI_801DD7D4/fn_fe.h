#ifndef RI_FE_H
#define RI_FE_H
#if TARGET_PC
/* FE::flags is changed by the main thread (fileTableLoad) and the loader thread (fileTableWorkerThread
   dispatch) at the same time on the host (on the Wii one core ran them in turn): plain |= / &=
   lost the loader's "loaded" bit 0x200000 and the main thread waited forever in waitLoaded
   (4-2 chapter start, 2 of 6 runs). Atomic read-modify-write on both sides. */
#define FE_OR(e, v) __atomic_fetch_or((u32*)&(e)->flags, (u32)(v), __ATOMIC_SEQ_CST)
#define FE_AND(e, v) __atomic_fetch_and((u32*)&(e)->flags, (u32)(v), __ATOMIC_SEQ_CST)
/* file loader event ring, printed by FE10_WATCHDOG (port/rvl-extra/os_min.cpp); no `;` after a use */
extern "C" void fe10_fe_event(const char* what, const void* e, unsigned a);
#define FE_EV(what, e, a) fe10_fe_event(what, (const void*)(e), (unsigned)(a));
#else
#define FE_EV(what, e, a)
#endif
/* Archive/file entry manager (0x802383F4..0x8023FBF4): the entry and its file statics.
   Names are guesses. Each file that uses the statics must keep this exact order. */
#include "game/rI_801DD7D4/fn_thp.h"
#include "game/rI_801DD7D4/vobj.h"
#if TARGET_PC
#define VO0N VO0NHost   /* host lock objects (vobj.h) */
#endif
#if TARGET_PC
/* Host: Wii layout (0xA8-byte unit-heap blocks; the DVDFileInfo at +0x6C overlaps a98 =
   its cb.userData; m2c code uses Wii offsets), pointers as 32-bit window addresses,
   docs/port/P3_BOOT.md 3 */
struct FE {
    FE10_P32(void) vt;
    int a4;
    int a8;
    char name[0x3F];
    s8 a4b;
    u32 hash;
    volatile u32 flags;
    u16 rc;
    s8 a56;
    u8 p57;
    u32 a58;
    FE10_P32(FE) parent;
    u32 data;
    u32 size;
    u32 pos;
    u8 task[0x98 - 0x6C];
    FE10_P32(FE) a98;
};
static_assert(__builtin_offsetof(FE, a98) == 0x98, "FE keeps the Wii layout");
/* Releasing an entry. The main thread and the loader thread both evict unused entries, and a
   release can switch threads halfway (locks, sleeps): both then released the same entry, the
   second one through the free list's link instead of the vtable. So
   - a thread first claims the entry: it takes it off its list under sLock, and only the thread
     that got it frees it (fe10_fe_claim, fn_8023E264.cpp);
   - collecting and freeing run under the game heaps' mutex (FE_HEAP_LOCK), always taken before
     sLock: the allocator evicts and heapDestroyCurrent drops a heap with that mutex held. One thread
     evicts at a time, the other gets the memory, and no release is under way in a dropped heap.
     Never wait for a load with it held: the loader needs it. */
extern "C" {
int fe10_fe_claim(FE* e, int heap, int unused);   /* 0: not listed any more, a child of a pack, of another heap
                                                      (heap >= -1; -2 any) or, with unused, referenced again */
extern u8 lbl_803CD8A8[];
void fn_8031DD44(void*);   /* OSLockMutex: recursive */
void fn_8031DE20(void*);
}
#define FE_HEAP_LOCK() fn_8031DD44(lbl_803CD8A8 + 4)
#define FE_HEAP_UNLOCK() fn_8031DE20(lbl_803CD8A8 + 4)
#else
struct FE {
    void* vt;
    int a4;
    int a8;
    char name[0x3F];
    s8 a4b;
    u32 hash;
    volatile u32 flags;
    u16 rc;
    s8 a56;
    u8 p57;
    u32 a58;
    FE* parent;
    u32 data;
    u32 size;
    u32 pos;
    u8 task[0x98 - 0x6C];
    FE* a98;
};
#endif
#if TARGET_PC
/* Host: one shared copy defined in port/rvl-extra/os_min.cpp, sized for 64-bit
   pointers (MEMList, lock object with host vptr, OSThread). */
#define sA fe10_fe_sA
#define sB fe10_fe_sB
#define sPad fe10_fe_sPad
#define sLock fe10_fe_sLock
#ifdef FE10_M1_LOADER
#define sQ1 fe10_fe_sQ1
#define sQ2 fe10_fe_sQ2
#else
/* the Wii statics are lbl_80425478+0x40/+0x60; m2c code (fileDecompressDoneCallback) names them */
#define sQ1 lbl_804254B8
#define sQ2 lbl_804254D8
#endif
#define sThread fe10_fe_sThread
#define sStack fe10_fe_sStack
extern "C" {
extern u8 sA[0x20];
extern u8 sB[0x20];
extern u8 sPad[0x20];
extern u8 sLock[0x40];
extern u8 sQ1[0x40];
extern u8 sQ2[0x40];
extern u8 sThread[0x400];
extern u8 sStack[0x2000];
}
#else
extern "C" {
static u8 sA[0xC];
static u8 sB[0xC];
static u8 sPad[0xC];
static u8 sLock[0x1C];
static u8 sQ1[0x20];
static u8 sQ2[0x20];
static u8 sThread[0x318];
static u8 sStack[0x2000];
}
#endif
#endif
