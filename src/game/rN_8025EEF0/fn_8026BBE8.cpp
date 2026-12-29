#include "game/names.h"
/* Title intro: press-start screen setup */
#include "game/rN_8025EEF0/types.h"
#include "game/rN_8025EEF0/calls.h"

struct Wf { u8 pad0[8]; s16 m8; u8 padA[6]; u8 m10; u8 pad11[7]; u32 m18; };
#if TARGET_PC
struct Obj { u8 pad[0x30]; FE10_P32(Wf) m30; };
#else
struct Obj { u8 pad[0x30]; Wf* m30; };
#endif
#if TARGET_PC
struct TitleProc {
    u8 pad0[0x28];
    s16 m28;
    u8 pad2A[6];
    FE10_P32(Obj) m30;
    FE10_P32(Obj) m34;
    FE10_P32(Obj) m38;
    FE10_P32(Obj) m3C[4];
    FE10_P32(void) m4C;
    int m50;
    u8 m54;
    u8 m55;
};
#else
struct TitleProc {
    u8 pad0[0x28];
    s16 m28;
    u8 pad2A[6];
    Obj* m30;
    Obj* m34;
    Obj* m38;
    Obj* m3C[4];
    void* m4C;
    int m50;
    u8 m54;
    u8 m55;
};
#endif
#if TARGET_PC
struct NameTbl { FE10_P32(const char) n[4]; };
#else
struct NameTbl { const char* n[4]; };
#endif
struct TexInfo { u8 obj[0x20]; u16 w; u16 h; };

extern "C" {

void gfxStateBegin(void);
void gfxStateEnd(void);
void gfxStateLoadTexture(void* a, int b);
void transformSetTranslateScale(f32 x, f32 y, f32 z, f32 s);
void gfxDrawBegin(int t);
void gfxSetQuadRect(f32 x, f32 y, f32 w, f32 h);
void gfxDrawEnd(void);
void tplGetTextureObject(void* a, void* b, int c);
u16 fn_80305DF8(void* t);
u16 fn_80305E0C(void* t);
int inputGlobalFlagsTest(int a);
void soundSfxStart(const char* s, f32 v);
void soundBgmVolumeRamp(int a, f32 b, f32 c);
void fadeOverlayStartMapped(int a, int b);
void tplLoadAndBind(void* a, const char* b);
Obj* effectNodeCreateByName(void* a, void* b);
Obj* effectNodeCreateByNameOnScreen(const char* a, void* b);
void effectSetPosition(Obj* a, f32 x, f32 y, f32 z);
int saveGetRoundCount(u8* s);
int randStir(void);
void* menuObjectSpawn(void* s, void* p);
s8 soundBgmFindByName(void* s);
void soundBgmStartInSlot(int a, void* b, f32 c);
extern char lbl_803922C4[];
extern char lbl_803922B8[];
extern char lbl_803922AC[];
extern char lbl_803922A0[];
extern char lbl_80392288[];
extern char lbl_80392270[];
extern char lbl_80392254[];
extern char lbl_80392240[];
extern char lbl_80392228[];
extern char lbl_80392214[];
extern char lbl_80392208[];
extern char lbl_803921FC[];
extern const char* lbl_80391FA0[][2];
extern const char* lbl_80373268[4];

void titleScreenStart(TitleProc* p) {
    
    int zero;
    int i;
    int dur;
    const char** np;
    Obj** op;
    Obj* u;
    const char* names[4];
    
    {
        s8 lang = saveSystemBlockAddress()[0x1BC8];
        tplLoadAndBind(&p->m4C, lbl_80391FA0[lang][widescreenFlagGet()]);
    }
    zero = 0;
    p->m50 = zero;
    p->m54 = zero;
    p->m55 = zero;
    p->m30 = effectNodeCreateByName(lbl_803922B8, p);
    p->m30->m30->m8 = 0x64;
    p->m30->m30->m18 |= 4;
    p->m30->m30->m18 &= ~0x8000;
    p->m34 = effectNodeCreateByName(lbl_803922AC, p);
    p->m34->m30->m8 = 0x63;
    p->m34->m30->m18 |= 4;
    p->m34->m30->m18 &= ~0x8000;
    p->m38 = effectNodeCreateByName(lbl_803922A0, p);
    p->m38->m30->m8 = 0x5A;
    p->m38->m30->m18 &= ~0x8000;
#if TARGET_PC
    for (int k = 0; k < 4; k++) names[k] = lbl_80373268[k]; /* host pointer tables */
#else
    *(NameTbl*)names = *(NameTbl*)lbl_80373268;
#endif
    dur = 200;
    for (i = 0; i < 4; i++) {
        u = effectNodeCreateByNameOnScreen(names[i], p);
        p->m3C[i] = u;
        effectSetPosition(u, 304.0f, 367.0f, 0.0f);
        u->m30->m8 = dur;
        u->m30->m10 = zero;
        u->m30->m18 |= 4;
        u->m30->m18 &= ~0x8000;
    }
    {
        char* s;
        if (saveGetRoundCount(saveSystemBlockAddress()) >= 1) {
            if (randStir() & 1) {
                s = widescreenFlagGet() != 0 ? lbl_80392288 : lbl_80392270;
            } else {
                s = widescreenFlagGet() != 0 ? lbl_80392254 : lbl_80392240;
            }
        } else {
            s = widescreenFlagGet() != 0 ? lbl_80392228 : lbl_80392214;
        }
        menuObjectSpawn(s, p);
    }
    if (soundBgmFindByName(lbl_80392208) < 0) {
        soundBgmStartInSlot(3, lbl_803921FC, 0.0f);
    }
    p->m28 = 0x438;
    gameControllerSetWord60(0x30);
}

}
