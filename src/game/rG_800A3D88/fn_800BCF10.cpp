#include "game/names.h"
#include "game/rG_800A3D88/chr.h"
extern "C" {
#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
struct Eg_m38 { u8 p[0x21]; u8 m21; };
struct Eg { u8 p[0x34]; FE10_P32(Mdl) m34; FE10_P32(Eg_m38) m38; u8 p3c[4]; FE10_P32(struct Eh) m40; u8 p44[2]; u16 m46; u8 p48[0xC]; f32 m54; u8 p58[0x44]; f32 m9c, ma0; u16 ma4, ma6; };
#else
struct Eg { u8 p[0x34]; Mdl* m34; struct { u8 p[0x21]; u8 m21; }* m38; u8 p3c[4]; struct Eh* m40; u8 p44[2]; u16 m46; u8 p48[0xC]; f32 m54; u8 p58[0x44]; f32 m9c, ma0; u16 ma4, ma6; };
#endif
struct Eh { u8 p[0x50]; u8 m50; u8 p51[5]; s16 m56; };
f32 lerpFloat(f32, f32, f32, f32);
void gActorSetAlpha(Mdl*, u8);
void gAnimClockAdvance(Mdl*);
void gActorPoseUpdate(Mdl*);
void gModelFlatGreyOverlayQueue(Mdl*);
void gModelQueueLayers(Mdl*);
void gModelCaptureMaterialsQueue(Mdl*);
void fxWeaponPoseUpdate(Eg*);
void fxWeaponFlightUpdate(Eg*);
void fxWeaponTrailStepByEvent(Eg*);
void procBWeaponActorUpdate(Eg* e) {
    if (e->m34 == NULL) return;
    if (e->m46 & 1) return;
    if (e->m34 != NULL && e->ma4 != 0) {
        e->ma6++;
        if (e->m38->m21 & 8) {
            gActorSetAlpha(e->m34, (int)lerpFloat(e->m9c, e->ma0, e->ma4, e->ma6));
        } else {
            e->m54 = lerpFloat(e->m9c, e->ma0, e->ma4, e->ma6);
        }
        if (e->ma6 >= e->ma4) e->ma4 = 0;
    }
    if (e->m34 != NULL && (e->m46 & 0x10)) {
        gAnimClockAdvance(e->m34);
        gActorPoseUpdate(e->m34);
        gModelFlatGreyOverlayQueue(e->m34);
        gModelQueueLayers(e->m34);
        gModelCaptureMaterialsQueue(e->m34);
    }
    fxWeaponPoseUpdate(e);
    fxWeaponFlightUpdate(e);
    fxWeaponTrailStepByEvent(e);
}
struct C4 { u8 r, g, b, a; };
#if TARGET_PC
struct Pk { u8 p[0x30]; FE10_P32(Chr) m30; C4 m34; C4 m38; int m3c; int m40; };
#else
struct Pk { u8 p[0x30]; Chr* m30; C4 m34; C4 m38; int m3c; int m40; };
#endif
Pk* procCreate(void*, Chr*);
f32 battleSetupValue(const char*);
extern u8 lbl_80382508[];
extern char lbl_803657E8[];
extern C4 lbl_804CD45C;
static inline C4 MCol(Chr* c) { C4 a; if (c->mdl == NULL) { *(u32*)&a = 0; } else { a = *(C4*)((u8*)c->mdl + 8); } return a; }
void fxEntityHitFlashStart(Chr* c) {
    int n = battleSetupValue(lbl_803657E8 + 0x318);
    if (n != 0) {
        C4 col = lbl_804CD45C;
        C4 t;
        C4 a;
        Pk* p = procCreate(lbl_80382508, c);
        p->m30 = c;
        p->m3c = 1;
        if (c->mdl == NULL) { *(u32*)&t = 0; } else { t = *(C4*)((u8*)c->mdl + 8); }
        *(u32*)&a = *(u32*)&t;
        p->m34 = a;
        p->m38 = col;
        p->m40 = n;
    }
}
}
