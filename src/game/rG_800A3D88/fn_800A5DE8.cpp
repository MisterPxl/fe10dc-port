#include "game/names.h"
#include "game/rG_800A3D88/chr.h"
extern "C" {
char* strcpy(char*, const char*);
void fn_80291110(char*, const char*);
#if TARGET_PC
FE10_PROTO void* battleCamFileByName(char*);
#else
void battleCamFileByName(char*);
#endif
extern char lbl_80365064[];
struct A5 { u8 p[0x6D]; u8 m6d; u8 m6e; u8 p6f[7]; s8 m76; };
void
#if TARGET_PC
*
#endif
bcamFocusMoveEntry(A5* a) {
    char buf[0x40];
    buf[0] = 0;
    switch (a->m76) {
    case 0: strcpy(buf, lbl_80365064 + 0xEE); break;
    case 1: strcpy(buf, lbl_80365064 + 0xFF); break;
    case 2: strcpy(buf, lbl_80365064 + 0x110); break;
    case 3: strcpy(buf, lbl_80365064 + 0x11F); break;
    case 4: strcpy(buf, lbl_80365064 + 0x12E); break;
    }
    if (a->m6d) fn_80291110(buf, lbl_80365064 + 0x13B);
    if (a->m6e) fn_80291110(buf, lbl_80365064 + 0x140);
#if TARGET_PC
    return battleCamFileByName(buf);
#else
    battleCamFileByName(buf);
#endif
}
struct B44 { u8 p[1]; };
struct EffE;
#if TARGET_PC   /* Unit +0xF4: 32-bit slot */
struct UnitF4 { u8 p[8]; u8 m8; };
struct Unit { u8 p[0xF4]; FE10_P32(UnitF4) f4; };
#else
struct Unit { u8 p[0xF4]; struct { u8 p[8]; u8 m8; }* f4; };
#endif
#if TARGET_PC
struct UP { FE10_P32(Unit) u; };
#else
struct UP { Unit* u; };
#endif
#if TARGET_PC
struct Bat {
    u8 p[0x3C];
    FE10_P32(Chr) e[2];
    FE10_P32(void) m44;
    u8 p48[0x70 - 0x48];
    FE10_P32(Chr) m70;
    FE10_P32(Chr) m74;
    s8 p78; u8 p79[5];
    s16 m7e;
    u8 m80; u8 m81; u8 p82[3]; u8 m85;
    FE10_P32(void) m88;
};
#else
struct Bat {
    u8 p[0x3C];
    Chr* e[2];
    void* m44;
    u8 p48[0x70 - 0x48];
    Chr* m70;
    Chr* m74;
    s8 p78; u8 p79[5];
    s16 m7e;
    u8 m80; u8 m81; u8 p82[3]; u8 m85;
    void* m88;
};
#endif
extern char lbl_80365488[];
int procGrowSeqSpawn(void*);
f32 battleSetupValue(const char*);
int fxEntityHasModel(Chr*);
int battleSlotIndexForSide(void*, int);
UP* battleFighterSlotAddress(void*, int);
int battleEventSeqScanA(void*);
Chr* fxSeqPickTarget(void*);
void fxSeqSetOwner(void*, Chr*);
void fxSeqReplaceEntryById(void*, Chr*, const char*);
static inline Chr* At(Bat* b, int i) { if (i < 0) return NULL; return b->e[i]; }
static inline Chr* Pick(Bat* b) {
    for (int i = 0; i < 2; i++) {
        Chr* c = At(b, i);
        if (fxEntityHasModel(c)) {
            UP* up = battleFighterSlotAddress(b->m88, battleSlotIndexForSide(b->m88, i));
            if (up->u->f4->m8 == 0) return c;
        }
    }
    return NULL;
}
void battleSeqGrowSeqStart(Bat* b) {
    if (procGrowSeqSpawn(b) != 0) {
    Chr* c = Pick(b);
    if (battleEventSeqScanA(b->m88) < 0 && fxSeqPickTarget(b->m44) != c) {
        fxSeqSetOwner(b->m44, c);
        fxSeqReplaceEntryById(b->m44, c, lbl_80365488 + 0x49);
    }
    b->m7e = battleSetupValue(lbl_80365488 + 0x150);
    } else {
        b->m7e = battleSetupValue(lbl_80365488 + 0x15F);
    }
}
struct FA { u8 p[0x18]; int m18; };
FA* gActorOwnerClip(Mdl*);
int fxEntityAnimDone(Chr*);
int battleSceneDeathAnimPlaying(Bat* b) {
    UP* up = battleFighterSlotAddress(b->m88, battleEventSeqScanA(b->m88));
#if TARGET_PC
    Unit* u = up->u != NULL ? ((Unit*)fe10_p32(*(u32*)((u8*)up->u + 0x3F0))) : NULL;
#else
    Unit* u = up->u != NULL ? *(Unit**)((u8*)up->u + 0x3F0) : NULL;
#endif
    Mdl* m = b->m74->mdl;
    FA* a = gActorOwnerClip(m);
    int t = a->m18 - (int)battleSetupValue(lbl_80365488 + 0x120);
    if (!(b->m74->flags & 0x400000))
    switch (u->f4->m8) {
    case 0:
        if (!fxEntityAnimDone(b->m74)) return 1;
        break;
    default:
        if (m->frame > t) break;
        return 1;
    }
    return 0;
}
int battleMotionIndexByName(const char*);
#if TARGET_PC
FE10_PROTO ptr32<void> fxEntryHasNamedFlag(ChrData*, const char*);
#else
void* fxEntryHasNamedFlag(ChrData*, const char*);
#endif
int fxEntityMotionStart(Chr*, int, int, u16, int);
int fxEntityMotionStartByKey(Chr*, const char*, int, u16);
void fxSeqReplaceEntry(void*, Chr*, int);
void fxEntityFollowUpMotionSet(Chr*, const char*);
void battleSceneAppealMotionStart(Bat* b) {
    Chr* c = NULL;
    if (b->m85 == 0) c = b->m70;
    if (b->m85 == 1) c = b->m74;
    if (c != NULL) {
        int k = battleMotionIndexByName(lbl_80365488 + 0x4E);
        if (fxEntryHasNamedFlag(c->data, lbl_80365488 + 0x1D) != NULL && fxEntityMotionStart(c, k, 0, 0xFFFF, -1) != 0) {
            fxSeqSetOwner(b->m44, c);
            fxSeqReplaceEntry(b->m44, c, k);
            fxEntityFollowUpMotionSet(c, lbl_80365488 + 0x49);
        } else {
            fxEntityMotionStartByKey(c, lbl_80365488 + 0x49, -1, 0xFFFF);
        }
    }
    b->m85++;
}
int fxEntityAnimKeyHasReachEvent(Chr*, int);
f32 entityEdgeDistance(Chr*, int);
void battleSceneRunMotionStart(Bat* b) {
    int k = battleMotionIndexByName(lbl_80365488 + 0xCE);
    if (b->m81 != 0) {
        b->m80 = 1;
        fxEntityMotionStart(b->m70, k, -1, 0xFFFF, -1);
        b->m81 = 0;
    } else if (fxEntityAnimKeyHasReachEvent(b->m70, *(s8*)((u8*)b + 0x68)) == 0) {
        f32 d = entityEdgeDistance(b->m70, 1);
        if (d < battleSetupValue(lbl_80365488 + 0xD3)) return;
        if (fxEntityMotionStart(b->m70, k, -1, 0xFFFF, -1) != 0) {
            b->m80 = 1;
            b->m70->flags |= 0x80000;
            if (d > battleSetupValue(lbl_80365488 + 0xE0)) {
                fxSeqSetOwner(b->m44, b->m70);
                fxSeqReplaceEntry(b->m44, b->m70, k);
            }
        }
    }
}
}
