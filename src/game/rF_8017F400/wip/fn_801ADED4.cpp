#include "game/names.h"
/* near miss: trialResultDrawStats 59 words. v wants r30, then the pool base r29 and table base r28 in the first branch. Declarations in ../fn_801ADED4.cpp */
#if TARGET_PC   /* host: self-contained (the MWCC check appends this to ../fn_801ADED4.cpp, whose declarations these copy) */
#include "game/rF_8017F400/drawinl.h"
extern "C" {
extern void timeDecompose(s64, u32*, u32*, u32*);   /* fn_8017F990.cpp: (OSTime, h, m, s) */
extern void gfxDepthAddInState(f32);
extern void gfxSelectScreenMatrix(void);
extern u8* saveSystemBlockAddress(void);
extern u8 lbl_803CAB38[];
extern u32 chapterGradeByTurns(void*);
extern u32 chapterGradeByLosses(void*);
extern u32 chapterGradeFromKills(void*);
extern u32 chapterGradeOverall(void*);
/* proc data of the trial map result screen (fn_801AD0D0.cpp PData: native s64 play time) */
typedef struct TrD { u8 pad[8]; s64 t; FE10_P32(void) arch; } TrD;
#define T1(col, sc, X, Y, ...) textDrawFormattedSized(sc, 0.0f, X, Y, col, 1, 0, __VA_ARGS__)
static inline void Rate(const char* key, u32 v, f32 x, f32 y) {
    textDrawFormattedSized(1.2f, 0.0f, x + textWidthEscaped(messageTextResolve(key), -1, 1.0f) + 32.0f, y, 6, 1, 0, "%c", v);
}
static inline void TI0(TrD* d, f32 x, f32 y) {
    GXColor2 c = mk(textColourGet(1), 0xFF);
    TexH** t = (TexH**)tplGetEntry(d->arch, 0);
    f32 tw = (*t)->x2, th = (*t)->x0;
    tplEntryQuadDraw(d->arch, 0, c, 0x11, 0, x, y, x + tw, y + th, 0.0f, 0.0f, tw, th);
}
#endif
void trialResultDrawStats(TrD* d, f32 x, f32 y) {
/*P*/
    const char* s;
    int v;
/*E*/
    u32 h, m, sec;
#if TARGET_PC
    timeDecompose(d->t, &h, &m, &sec);
#else
    timeDecompose(d->tlo, d->thi, &h, &m, &sec);
#endif
    if (h > 0x63) { h = 0x63; m = 0x3B; sec = 0x3B; }
    gfxDepthAddInState(-1.0f);
    TI0(d, x, y);
    gfxDepthAddInState(-1.0f);
    gfxSelectScreenMatrix();
    if (*(s8*)(saveSystemBlockAddress() + 0x1BC8) == 0) {
        T1(1, 1.0f, 96.0f + x, 48.0f + y, messageTextResolve("MTM_TRI_RES_COMP_TURN"));
        textDrawFormattedSized(1.2f, 0.0f, 216.0f + x, 44.0f + y, 6, 1, 0, "%d", *(s16*)(lbl_803CAB38 + 0x12));
        T1(1, 1.0f, 248.0f + x, 48.0f + y, messageTextResolve("MTM_TRI_RES_TURN"));
        textDrawFormattedSized(1.0f, 0.0f, 94.0f + x, 80.0f + y, 1, 1, 0, "#C01%s  #C06%02d\x81""F%02d\x81""F%02d", messageTextResolve("MTM_TRI_RES_PLAYTIME"), h, m, sec);
        T1(1, 1.0f, 94.0f + x, 112.0f + y, messageTextResolve("MTM_TRI_RES_TACT_RANK"));
        textDrawFormattedSized(1.2f, 0.0f, 182.0f + x, 108.0f + y, 6, 1, 0, "%c", (u8)chapterGradeByTurns(lbl_803CAB38));
        T1(1, 1.0f, 254.0f + x, 112.0f + y, messageTextResolve("MTM_TRI_RES_ALIVE_RANK"));
        textDrawFormattedSized(1.2f, 0.0f, 342.0f + x, 108.0f + y, 6, 1, 0, "%c", (u8)chapterGradeByLosses(lbl_803CAB38));
        T1(1, 1.0f, 94.0f + x, 144.0f + y, messageTextResolve("MTM_TRI_RES_BTL_RANK"));
        textDrawFormattedSized(1.2f, 0.0f, 182.0f + x, 140.0f + y, 6, 1, 0, "%c", (u8)chapterGradeFromKills(lbl_803CAB38));
        T1(0x19, 1.2f, 294.0f + x, 184.0f + y, messageTextResolve("MTM_TRI_RES_TOTAL_RANK"));
        textDrawFormattedSized(1.2f, 0.0f, 406.0f + x, 184.0f + y, 6, 1, 0, "%c", (u8)chapterGradeOverall(lbl_803CAB38));
    } else {
        T1(1, 1.0f, 96.0f + x, 48.0f + y, messageTextResolve("MTM_TRI_RES_COMP_TURN"));
        textDrawFormattedSized(1.2f, 0.0f, 216.0f + x, 44.0f + y, 6, 1, 0, "%d", *(s16*)(lbl_803CAB38 + 0x12));
        textDrawFormattedSized(1.0f, 0.0f, 94.0f + x, 80.0f + y, 1, 1, 0, "#C01%s   #C06%02d\x81""F%02d\x81""F%02d", messageTextResolve("MTM_TRI_RES_PLAYTIME"), h, m, sec);
        T1(1, 1.0f, 94.0f + x, 112.0f + y, messageTextResolve("MTM_TRI_RES_TACT_RANK"));
        v = (u8)chapterGradeByTurns(lbl_803CAB38);
        Rate("MTM_TRI_RES_TACT_RANK", v, 94.0f + x, 108.0f + y);
        T1(1, 1.0f, 254.0f + x, 112.0f + y, messageTextResolve("MTM_TRI_RES_ALIVE_RANK"));
        v = (u8)chapterGradeByLosses(lbl_803CAB38);
        Rate("MTM_TRI_RES_ALIVE_RANK", v, 254.0f + x, 108.0f + y);
        T1(1, 1.0f, 94.0f + x, 144.0f + y, messageTextResolve("MTM_TRI_RES_BTL_RANK"));
        v = (u8)chapterGradeFromKills(lbl_803CAB38);
        Rate("MTM_TRI_RES_BTL_RANK", v, 94.0f + x, 140.0f + y);
        T1(0x19, 1.2f, 294.0f + x, 184.0f + y, messageTextResolve("MTM_TRI_RES_TOTAL_RANK"));
        v = (u8)chapterGradeOverall(lbl_803CAB38);
        Rate("MTM_TRI_RES_TOTAL_RANK", v, 294.0f + x, 184.0f + y);
    }
    gfxDepthAddInState(-2.0f);
    gfxDepthAddInState(-1.0f);
    gfxSelectScreenMatrix();
    switch (lbl_803CAB38[0x10]) {
    case 0x5B: s = messageTextResolve("MTM_TRI_MAP1"); break;
    case 0x5C: s = messageTextResolve("MTM_TRI_MAP2"); break;
    case 0x5D: s = messageTextResolve("MTM_TRI_MAP3"); break;
    case 0x5E: s = messageTextResolve("MTM_TRI_MAP4"); break;
    case 0x5F: s = messageTextResolve("MTM_TRI_MAP5"); break;
    case 0x60: s = messageTextResolve("MTM_TRI_MAP6"); break;
    }
    textDrawFormattedSized(1.0f, 0.0f, 240.0f + x - (s16)textWidthEscaped(s, -1, 1.0f) / 2, y - 12.0f, 1, 1, 0, s);
    gfxDepthAddInState(5.0f);
}
#if TARGET_PC
}
#endif
