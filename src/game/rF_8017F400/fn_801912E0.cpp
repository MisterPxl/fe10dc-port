#if TARGET_PC
#include "fe10/panel_replay.h"
#endif
#include "game/names.h"
#include "game/rF_8017F400/types.h"
#pragma auto_inline off
#pragma pool_strings on
extern "C" {
void StringPool(const char** p) {
    p[0] = "";
    p[1] = "%s%s %s/%s%s %s%s";
    p[2] = "%s%s %s%s %s/%s%s %s%s";
    p[3] = "%s%s %s%s %s%s %s%s %s%s";
    p[4] = "%s%s %s%s %s%s %s%s";
    p[5] = "%s%s %s%s";
    p[6] = "%s%s";
    p[7] = "%s%s %s%s %s%s";
}
typedef struct CI { u8 pad[0x30]; u16 fl; s16 dir; s16 v34; s16 wait; s16 a; char buf[1]; } CI;
extern u8 lbl_803CAB38[];
extern u8 lbl_8037A1E8[];
extern u32* gameDataSettingsPtr(void*);
extern const char* controlGlyphA(void);
extern const char* controlGlyphB(void);
extern const char* controlGlyphX(void);
extern const char* controlGlyphY(void);
extern const char* controlGlyphZ(void);
extern const char* controlGlyphStart(void);
extern const char* messageTextResolve(const char*);
extern int fn_80290DDC(char*, const char*, ...);
#if TARGET_PC
const char* fe10_input_status_glyph(void);
#endif
extern void* procFindByScript(void*);
extern void* nodeTableFindByName(const char*);
extern void gfxStateBegin(void);
extern void gfxStateEnd(void);
extern void transformSetTranslateScale(f32, f32, f32, f32);
extern void gfxSetAlphaScale(int);
extern void textDrawWithShadowThunk(char*, int, int, int);
#pragma pool_strings off
static inline const char* N(int i) {
    const char* t[] = {"MBM_STAT", "MD_NOACT", "MD_ELSE_UNIT", "MD_MAPMENU", "MP_IDO", "MD_STATUS", "MD_SAVE_HANI", "MD_FREE_HANI", "MD_RTN", "MD_DECIDE", "MD_CANCEL", "MD_HLP"};
    return messageTextResolve(t[i]);
}
#pragma pool_strings on
void controlHelpLineBuild(CI* d) {
    u32* st = gameDataSettingsPtr(lbl_803CAB38);
    const char* a = controlGlyphA();
    const char* b = controlGlyphB();
    const char* c = controlGlyphX();
    const char* d2 = controlGlyphY();
    const char* e = controlGlyphZ();
    const char* f = controlGlyphStart();
#if TARGET_PC
    if (const char* g = fe10_input_status_glyph()) d2 = g;   /* Mac port: LT instead of B + 1 (input.cpp) */
#endif
    if (((*st >> 18) & 3) == 2) return;
    switch (lbl_803CAB38[0x92C]) {
    case 0: fn_80290DDC(d->buf, ""); break;
    case 1: fn_80290DDC(d->buf, "%s%s %s/%s%s %s%s", c,N(1),a,e,N(3),f,N(0)); break;
    case 2: fn_80290DDC(d->buf, "%s%s %s%s %s/%s%s %s%s", b,N(7),c,N(1),a,e,N(3),f,N(0)); break;
    case 3: fn_80290DDC(d->buf, "%s%s %s%s %s%s %s%s %s%s", a,N(4),c,N(1),d2,N(5),e,N(3),f,N(0)); break;
    case 4: fn_80290DDC(d->buf, "%s%s %s%s %s/%s%s %s%s", c,N(1),d2,N(5),a,e,N(3),f,N(0)); break;
    case 5:
        if (*((u8*)st + 0x11) == 2) fn_80290DDC(d->buf, "%s%s %s%s %s%s %s%s", c,N(1),d2,N(5),e,N(3),f,N(0));
        else fn_80290DDC(d->buf, "%s%s %s%s %s%s %s%s %s%s", a,N(6),c,N(1),d2,N(5),e,N(3),f,N(0));
        break;
    case 6: fn_80290DDC(d->buf, "%s%s %s%s %s%s %s%s %s%s", b,N(7),c,N(1),d2,N(5),e,N(3),f,N(0)); break;
    case 7: fn_80290DDC(d->buf, "%s%s %s%s %s%s %s%s", c,N(1),d2,N(5),e,N(3),f,N(0)); break;
    case 8: fn_80290DDC(d->buf, "%s%s %s%s %s%s %s%s", c,N(1),d2,N(5),e,N(3),f,N(0)); break;
    case 9: fn_80290DDC(d->buf, "%s%s %s%s", b,N(8),a,N(9)); break;
    case 10: fn_80290DDC(d->buf, "%s%s", b,N(8)); break;
    case 11: fn_80290DDC(d->buf, "%s%s %s%s", b,N(8),d2,N(5)); break;
    case 12: fn_80290DDC(d->buf, "%s%s", a,N(9)); break;
    case 13: fn_80290DDC(d->buf, ""); break;
    case 14: fn_80290DDC(d->buf, "%s%s", d2,N(5)); break;
    case 15: fn_80290DDC(d->buf, "%s%s %s%s %s%s", b,N(10),a,N(9),d2,N(11)); break;
    case 16: fn_80290DDC(d->buf, "%s%s %s%s", b,N(10),a,N(9)); break;
    case 17: fn_80290DDC(d->buf, "%s%s %s%s %s%s", b,N(10),a,N(9),d2,N(5)); break;
    case 18: fn_80290DDC(d->buf, "%s%s %s%s", b,N(10),a,N(9)); break;
    }
    if (d->wait <= 0) {
        switch (d->dir) {
        case 0:
            d->v34++;
            if (d->v34 > 8) d->v34 = 8;
            break;
        case 1:
            d->v34--;
            if (d->v34 < 0) d->v34 = 0;
            break;
        }
        if (d->v34 != 0 || (procFindByScript(lbl_8037A1E8) != 0 && nodeTableFindByName("E_Event") == 0) || (d->fl & 1)) {
            d->a += 0x19;
            if (d->a > 0xFF) d->a = 0xFF;
        } else {
            d->a -= 0x19;
            if (d->a < 0) d->a = 0;
        }
    } else {
        d->wait--;
    }
    if (d->a > 0) {
        gfxStateBegin();
        transformSetTranslateScale(0.0f, 0.0f, 300.0f, 1.0f);
        gfxSetAlphaScale((u8)d->a);
        gfxStateEnd();
#if TARGET_PC
        fe10_panel_begin(FE10_CONTROLS, d, 0, 0, d->a);
#endif
        textDrawWithShadowThunk(d->buf, 0xFF, 0xFF, 0);
#if TARGET_PC
        fe10_panel_end();
#endif
        gfxStateBegin();
        gfxSetAlphaScale(0xFF);
        gfxStateEnd();
    }
}
}
