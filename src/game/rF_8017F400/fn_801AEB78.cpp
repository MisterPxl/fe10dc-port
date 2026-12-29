#include "game/names.h"
#include "game/rF_8017F400/types.h"
#pragma auto_inline off
extern "C" {
extern char lbl_8036D68C[];
typedef struct CData { u8 x0[4]; u8 x4; u8 x5; s16 x6; s16 x8; s16 xA; u8 pad0[8]; u8 x14[2]; u8 x16; u8 x17; s16 x18; s16 x1A; s16 x1C; u8 pad[0x28-0x1E]; char title[0x60]; u8 x88; } CData;
#if TARGET_PC
typedef struct CProc { u8 pad[0x30]; FE10_P32(CData) d; } CProc;
#else
typedef struct CProc { u8 pad[0x30]; CData* d; } CProc;
#endif
extern const char* messageTextResolve(const char*);
#if TARGET_PC
extern FE10_PROTO char * controlGlyphB(void);
extern FE10_PROTO char * controlGlyphA(void);
extern FE10_PROTO char * controlGlyphBar(void);
extern FE10_PROTO char * controlGlyphMinus(void);
#else
extern int controlGlyphB(void);
extern int controlGlyphA(void);
extern int controlGlyphBar(void);
extern int controlGlyphMinus(void);
#endif
extern int fn_80290DDC(char*, const char*, ...);
extern void trialMenuBuildEntryRows(CData*);
extern void soundSfxStart(const char*, f32);
#pragma use_lmw_stmw on
void trialMenuSetHelpText(CProc* p) {
    CData* d = p->d;
    d->x88 = 0;
    d->x4 = 1;
    d->x5 = 1;
    d->x8 = 0x31;
    d->xA = d->x6 * 0x18 + 0x78;
    d->x16 = 0;
    fn_80290DDC(d->title, lbl_8036D68C + 0xEE, controlGlyphBar(), messageTextResolve(lbl_8036D68C + 0xFD), controlGlyphA(), messageTextResolve(lbl_8036D68C + 0x108), controlGlyphB(), messageTextResolve(lbl_8036D68C + 0x113));
}
#pragma use_lmw_stmw off
void procTrialMenuStep(CProc* p) {
    CData* d = p->d;
    d->x88 = 1;
    d->x5 = 0;
    d->x16 = 1;
    d->x17 = 1;
    d->x18 = 0;
    d->x1A = 0x1C2;
    d->x1C = 0x3D;
    trialMenuBuildEntryRows(d);
    soundSfxStart(lbl_8036D68C + 0x15A, 0.0f);
    fn_80290DDC(d->title, lbl_8036D68C + 0xEE, controlGlyphMinus(), messageTextResolve(lbl_8036D68C + 0xFD), controlGlyphA(), messageTextResolve(lbl_8036D68C + 0x108), controlGlyphB(), messageTextResolve(lbl_8036D68C + 0x173));
}
}
