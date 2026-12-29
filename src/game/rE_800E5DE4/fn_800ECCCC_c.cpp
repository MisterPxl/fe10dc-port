#include "game/names.h"
#include "game/rE_800E5DE4/types.h"
#pragma auto_inline off

#if TARGET_PC
typedef struct BtlProc {
    u8 pad[0x34];
    FE10_P32(Handle) h1;   /* 0x34 */
    u8 pad38[0xF];
    s8 b47;       /* 0x47 */
} BtlProc;
#else
typedef struct BtlProc {
    u8 pad[0x34];
    Handle* h1;   /* 0x34 */
    u8 pad38[0xF];
    s8 b47;       /* 0x47 */
} BtlProc;
#endif

extern "C" {
extern u8 lbl_803672A0[];
#if TARGET_PC
extern FE10_PROTO char ** fighterWeaponSlot(Handle*);
extern FE10_PROTO GXColor itemSlotColour(void*);
#else
extern BOOL fighterWeaponSlot(Handle*);
extern GXColor itemSlotColour(void);
#endif
extern void unitTraceSpawn(void*, GXColor, void*);
#if TARGET_PC
extern FE10_PROTO void unitAnimRecordStart(void*, s32, s32, s32, p32arg);
extern FE10_PROTO void unitAnimWaitSpawnByName(void*, char*, p32arg, p32arg);
#else
extern void unitAnimRecordStart(void*, s32, s32, s32, s32);
extern void unitAnimWaitSpawnByName(void*, char*, s32, s32);
#endif

void battleSeqAttackMotionStart(BtlProc* p) {
    void* a = HandleActor(p->h1);
#if TARGET_PC
    if (void* s = fighterWeaponSlot(p->h1)) {
        unitTraceSpawn(a, itemSlotColour(s), p);   /* on the Wii the result is still in r3 */
    }
#else
    if (fighterWeaponSlot(p->h1)) {
        unitTraceSpawn(a, itemSlotColour(), p);
    }
#endif
    unitAnimRecordStart(a, p->b47, 8, 0, 0);
    unitAnimWaitSpawnByName(a, (char*)lbl_803672A0 + 0xCA, 4, 0);
}
}
