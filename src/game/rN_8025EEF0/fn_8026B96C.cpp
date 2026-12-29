#include "game/names.h"
/* Title intro: press-start screen and its setup */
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

void titleScreenDraw(TitleProc* p) {
    TexInfo t;
    p->m50++;
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, 200.0f, 1.0f);
    gfxStateEnd();
    tplGetTextureObject(p->m4C, t.obj, 0);
    t.w = fn_80305DF8(t.obj);
    t.h = fn_80305E0C(t.obj);
    gfxStateBegin();
    gfxStateLoadTexture(t.obj, 0x10);
    gfxStateEnd();
    gfxDrawBegin(1);
    gfxSetQuadRect(152.0f, 394.0f, t.w, t.h);
    gfxDrawEnd();
    if ((s8)p->m54 != 0 && (p->m50 & 4)) {
        return;
    }
    p->m3C[0]->m30->m10 = 0;
    p->m3C[1]->m30->m10 = 0;
    p->m3C[2]->m30->m10 = 0;
    p->m3C[3]->m30->m10 = 0;
    switch (lbl_804CB5B8->v18()) {
    case 0:
    case 1:
        if (inputGlobalFlagsTest(1) != 0) {
            p->m3C[1]->m30->m10 = 0xFF;
        } else {
            p->m3C[0]->m30->m10 = 0xFF;
        }
        break;
    case 3:
        p->m3C[3]->m30->m10 = 0xFF;
        break;
    case 2:
    case 4:
    case 5:
        p->m3C[2]->m30->m10 = 0xFF;
        break;
    }
    if (p->m55 == 0 && (lbl_804CB5B8->v48() & 0x4400)) {
        if (lbl_804CB5B8->v34() != lbl_804CB5B8->v20()) {
            soundSfxStart(lbl_803922C4, 0.0f);
            soundBgmVolumeRamp(6, 0.5f, 500.0f);
            p->m55 = 1;
            if (p->m28 <= 0) {
                fadeOverlayStartMapped(0, 0);
            }
            gameControllerSetWord60(7);
            p->m54 = 1;
            procScriptGotoState(p, 0);
        }
    }
}

}
