#include "game/names.h"
/* Round 20, functionally equal (check_regs.py: sched): biorhythmIconDraw. Self-contained. fn_8006E278.cpp with exported bodies removed plus the draft from wip/near2.cpp. Moved (harmless): in cases 1 and 3 the original emits addi x; addi y; li id, ours li id; addi y; addi x (three independent register updates). The switch jump table is compiler generated and not reference-checked. */
/* Window and menu sprite drawing built on frameEdgeSegmentDraw: frames, bars, unit panels, range stats. */
#include "game/rO_80065D64/types.h"
#pragma auto_inline off
struct Tex {
    u32 d[8];
    u16 w;
    u16 h;
};
extern "C" {
extern void* lbl_804CB58C;
extern void tplGetTextureObject(void*, Tex*, u16);
extern u16 fn_80305DF8(Tex*);
extern u16 fn_80305E0C(Tex*);
extern void gfxStateBegin(void);
extern void gfxStateEnd(void);
extern void gfxStateLoadTexture(Tex*, int);
extern void gfxDepthAdd(f32);
extern void transformSetTranslateScale(f32, f32, f32, f32);
extern void gfxSetAlphaScale(int);
extern void gfxDrawBegin(int);
extern void gfxSetQuadPos(f32, f32);
extern void gfxSetQuadRect(f32, f32, f32, f32);
extern void gfxSetQuadUv(f32, f32, f32, f32);
extern void gfxSetColour(int, int, int, int);
#if TARGET_PC
extern FE10_PROTO void gfxAppendText(p32arg);
#else
extern void gfxAppendText(int);
#endif
extern void gfxDrawEnd(void);
extern Tex frameEdgeSegmentDraw(int x, int y, int w, int h, int u0, int v0, int u1, int v1, int color, u8 alpha, u16 id, int flags);

static inline void TexLoad(Tex* t, u16 id) {
    tplGetTextureObject(lbl_804CB58C, t, id);
    t->w = fn_80305DF8(t);
    t->h = fn_80305E0C(t);
}

static inline Tex Spr(int x, int y, int w, int h, int color, u8 alpha, u16 id, int flags) {
    Tex t;
    TexLoad(&t, id);
    gfxStateBegin();
    gfxStateLoadTexture(&t, 0x11);
    gfxStateEnd();
    if (w == -1) {
        w = t.w;
    }
    if (h == -1) {
        h = t.h;
    }
    return frameEdgeSegmentDraw(x, y, w, h, 0, 0, t.w, t.h, color, alpha, id, flags);
}

static inline Tex Spr3(int x, int y, int color, u8 alpha, u16 id, int flags) {
    Tex t0;
    TexLoad(&t0, id);
    int w = t0.w;
    int h = t0.h;
    Tex t;
    TexLoad(&t, id);
    gfxStateBegin();
    gfxStateLoadTexture(&t, 0x11);
    gfxStateEnd();
    if (w == -1) {
        w = t.w;
    }
    if (h == -1) {
        h = t.h;
    }
    return frameEdgeSegmentDraw(x, y, w, h, 0, 0, t.w, t.h, color, alpha, id, flags);
}
#if TARGET_PC
FE10_PROTO void queuedMessageDraw(int x, int y, int a, int b, int f, p32arg);
#else
void queuedMessageDraw(int x, int y, int a, int b, int f, int s);
#endif

void tipBannerLabelDraw(int x, int y, int w);


#if TARGET_PC
extern FE10_PROTO u8 unitBiorhythmCategory(void*);
#else
extern u8 unitBiorhythmCategory(int);
#endif
#pragma use_lmw_stmw on
#pragma use_lmw_stmw off

extern void scissorLeftPaneSet(int, int);
#if TARGET_PC
extern FE10_PROTO char * unitGetFaceId(void*);
extern FE10_PROTO void* portraitCardCreate(p32arg, int);
extern FE10_PROTO void* drawStateMatrixGet(p32arg);
#else
extern int unitGetFaceId(void*);
extern void* portraitCardCreate(int, int);
extern void* drawStateMatrixGet(int);
#endif
extern int fn_8028C1A0(f32);
#if TARGET_PC
extern FE10_PROTO void gfxSetStateCallback(ptr32<const void>, int);
#else
extern void gfxSetStateCallback(void (*)(int, int), int);
#endif
extern void faceDrawWithMouthAndEyes(int, int, int, void*);
extern void gfxClearStateCallback(void);
#if TARGET_PC
extern FE10_PROTO char* personDisplayName(p32arg);
extern FE10_PROTO char* recordDisplayName(p32arg);
#else
extern char* personDisplayName(int);
extern char* recordDisplayName(int);
#endif
extern u8 unitGetExperience(u8*);
extern char* strcpy(char*, const char*);
extern void faceReleaseAlt(void*);
void listFrameDraw(u8*, int, int, int);
extern int unitSkillCapacityMax(u8*);
extern int skillTableCapacityUsed(u8*);
extern int fn_80290DDC(char*, const char*, ...);
extern int textWidthEscaped(f32, const char*, int);
extern void textDrawPulsedAt(f32, f32, int, const char*);
extern char lbl_803622BC[];
void listFrameDrawWithSkillCapacity(u8* u, int x, int y);

void frameWithEdgesDraw(int x, int y, int h);


#pragma use_lmw_stmw on

void infoCardFrameDraw(int x, int y, int w, u8 a);

#pragma use_lmw_stmw off

extern void gfxSelectScreenMatrix(int);
#if TARGET_PC
extern FE10_PROTO int* battleUnitUsableWeaponSlotOrDefault(p32arg);
extern FE10_PROTO int unitCanUseWeaponItem(p32arg, p32arg);
#else
extern int* battleUnitUsableWeaponSlotOrDefault(int);
extern int unitCanUseWeaponItem(int, int);
#endif
extern int fn_80291188(const char*, const char*);
extern void textDrawFormattedSized(f32, f32, s16, s16, int, int, int, const char*, ...);
void weaponInfoValueDraw(int u, const char* name, int cur, int max, u32 f, u32 g, f32 x, f32 y);


#if TARGET_PC
extern FE10_PROTO char* messageTextResolve(p32arg);
#else
extern char* messageTextResolve(int);
#endif
extern void gfxDepthAddInState(f32);
#pragma use_lmw_stmw off

void plateStackDraw(int x, int y, int mid);


#pragma use_lmw_stmw on

void dialogTitleFrameDraw(int x, int y, u8 a, int k);

#pragma use_lmw_stmw off

void unitInfoNamePlateDraw(u8* u, int x, int y, int f);


class DB { u8 pad[0x44]; };
#if TARGET_PC
class Drawer : public DB {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); }
    void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }
    void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); }
    void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void v18(int a0, int a1, int a2) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18, a0, a1, a2); }
};
#else
class Drawer : public DB {
public:
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18(int, int, int);
};
#endif
extern u8 lbl_803E7290[];
static inline int Icon(u16* p, u32 m, f32 x, f32 y, int id) {
    if (*p & m) {
        ((Drawer*)lbl_803E7290)->v18(x, y, id);
        return 1;
    }
    return 0;
}
void weaponStatusIconsDraw(u16* p, f32 x, f32 y);

void listFrameDraw(u8* u, int x, int y, int id);


#pragma use_lmw_stmw on

void rankPromptFrameDraw(int x, int y, int w, int h);

#pragma use_lmw_stmw off

void clearRecordFrameDraw(f32 x, f32 y, f32 w, f32 h);


extern s16 unitEffectiveMaxHp(u8*);
void listFrameDrawWithHp(u8* u, int x, int y);


extern s64 OSGetTime(void);
extern s64 fn_8028C418(s64, s64);
extern s64 fn_8028C634(s64, s64);
extern f32 fn_8028C764(s64);
extern double fn_80295940(double);
extern double fn_80295534(double);
extern int timeCycleMs(int, int);
void menuLineHighlightIconsDraw(int x, int y, int f);

void menuLineHighlightIconsAltDraw(int x, int y, int f);


extern int widescreenFlagGet(void);
extern void* lbl_804CB580;
extern u8 lbl_803C8E80[];
extern int* battleUnitSecondSlotPtr(u8*);
extern u32* itemSlotAttrsPtr(int*);
#if TARGET_PC
extern FE10_PROTO u8 itemMaxRangeWithSkill(p32arg, u8*);
extern FE10_PROTO u8 itemMinRangeBase(p32arg);
#else
extern u8 itemMaxRangeWithSkill(int, u8*);
extern u8 itemMinRangeBase(int, u8*);
#endif
static inline void Spr3Z(int x, int y, int color, u8 alpha, u16 id, int& w, int& z) {
    Tex t0;
    TexLoad(&t0, id);
    w = t0.w;
    int h = t0.h;
    Tex t;
    TexLoad(&t, id);
    gfxStateBegin();
    gfxStateLoadTexture(&t, 0x11);
    gfxStateEnd();
    if (w == -1) {
        w = t.w;
    }
    if (h == -1) {
        h = t.h;
    }
    frameEdgeSegmentDraw(x, y, w, h, 0, 0, t.w, t.h, color, alpha, id, z = 0);
}
void weaponInfoValueDraw(int u, const char* name, int cur, int max, u32 f, u32 g, f32 x, f32 y);
void weaponStatusIconsDraw(u16* p, f32 x, f32 y);
void weaponInfoFrameDraw(int k, f32 x, f32 y);

void windowFrameEdgesDraw(f32 x, f32 y, f32 w, f32 h);

void windowFrameDrawFull(f32 x, f32 y, f32 w, f32 h);

}

#pragma use_lmw_stmw on
/* ---- from rO_80065D64/wip/near2.cpp ---- */
extern "C" {
/* Round 11 near misses, not compiled. Helpers: Spr3 in fn_8006E278.cpp; GrowOf, PICK, GetD, SetD in fn_8006C2D0.cpp. */

/* 4 to 6 of 88 words differ: in cases 1 and 3 the original has addi x; addi y; li id. The compiler always
   emits li id; addi y; addi x, whatever the statement order, parameter types or inline form. */
void biorhythmIconDraw(
#if TARGET_PC
int x, int y, void* k
#else
int x, int y, int k
#endif
) {
    int id;
    int v = unitBiorhythmCategory(k);
    if (v == 2) {
        return;
    }
    switch (v) {
    case 0:
        id = 0x30;
        break;
    case 4:
        id = 0x33;
        break;
    case 1:
        x = x + 4;
        y = y + 4;
        id = 0x31;
        break;
    case 3:
        x = x + 4;
        y = y + 4;
        id = 0x32;
        break;
    case 2:
    default:
        break;
    }
    Spr3(x, y, 1, 0xFF, id, 0);
    //
}
}
