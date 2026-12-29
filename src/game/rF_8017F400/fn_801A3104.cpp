#include "game/names.h"
#include "game/rF_8017F400/types.h"
#pragma auto_inline off
#pragma pool_strings on
extern "C" {
void StringPool(const char** p) {
    p[0] = "MIR_NAVI_SELECT"; p[1] = "\x81H\x81H\x81H\x81H\x81H\x81H"; p[2] = "window/illustroom/illustroom"; p[3] = ".cms"; p[4] = "%s%s %s%s %s%s"; p[5] = "MIR_SELECT"; p[6] = "MIR_END"; p[7] = "MIR_DECIDE"; p[8] = "SFX_SYS_SELECT1"; p[9] = "SFX_SYS_CANCEL1"; p[10] = "SFX_SYS_CURSOR_WINDOW_MOVE1"; p[11] = "%s%s %s\x81^%s%s"; p[12] = "MIR_RETURN"; p[13] = "illust/akatuki/";
}
#if TARGET_PC
struct Pic { FE10_P32(const char) x0; FE10_P32(const char) x4; };
#else
struct Pic { const char* x0; const char* x4; };
#endif
#if TARGET_PC
typedef struct IData {
    u8 p0[4]; FE10_P32(void) x4; FE10_P32(void) x8; int xC; s16 x10; s16 x12; s16 x14; s16 x16; u8 p18[8]; u8 x20; u8 p21; s16 x22; u8 p24[6]; s16 x2A; u8 p2C[4]; FE10_P32(Pic) x30; char x34[0x80];
} IData;
#else
typedef struct IData {
    u8 p0[4]; void* x4; void* x8; int xC; s16 x10; s16 x12; s16 x14; s16 x16; u8 p18[8]; u8 x20; u8 p21; s16 x22; u8 p24[6]; s16 x2A; u8 p2C[4]; Pic* x30; char x34[0x80];
} IData;
#endif
extern IData* lbl_804CB94C;
extern Pic lbl_80388AA0[];
extern const char* messageTextResolve(const char*);
#if TARGET_PC
extern FE10_PROTO char * controlGlyphA(void);
extern FE10_PROTO char * controlGlyphB(void);
extern FE10_PROTO char * controlGlyphPlus(void);
extern FE10_PROTO char * controlGlyphBar(void);
#else
extern int controlGlyphA(void);
extern int controlGlyphB(void);
extern int controlGlyphPlus(void);
extern int controlGlyphBar(void);
#endif
extern int fn_80290DDC(char*, const char*, ...);
#if TARGET_PC
extern void tplRelease(void*);
#else
extern void tplRelease(void**);
#endif
extern char* strcpy(char*, const char*);
extern char* fn_80291110(char*, const char*);
extern void pathBuildLanguage(const char*, const char*, char*);
#if TARGET_PC
extern void tplLoadAndBind(void*, char*);
#else
extern void tplLoadAndBind(void**, char*);
#endif

#pragma use_lmw_stmw on
void illustRoomEnterListMode(void) {
    IData* d = lbl_804CB94C;
    int z = 0;
    Pic* q = lbl_80388AA0;
    d->xC = 3;
    lbl_804CB94C->x34[0] = z;
    d->x30 = q;
    d->x20 = z;
    for (; q->x0; q++) d->x20++;
    {
    int r = d->x20 / 3;
    if (d->x20 % 3 > 0) r++;
    d->x22 = r * 0x1C + 0x30;
    if (d->x22 > 0xF0) d->x22 = 0xF0;
    }
    {
    int i;
    int z2 = 0;
    i = lbl_804CB94C->x10 - lbl_804CB94C->x2A * 3;
    lbl_804CB94C->x16 = z2;
    lbl_804CB94C->x12 = (i % 3) * 0x92 + 0x4D;
    lbl_804CB94C->x14 = (i / 3) * 0x1C + 0x98;
    fn_80290DDC(lbl_804CB94C->x34, "%s%s %s%s %s%s", controlGlyphPlus(), messageTextResolve("MIR_SELECT"), controlGlyphB(), messageTextResolve("MIR_END"), controlGlyphA(), messageTextResolve("MIR_DECIDE"));
    if (lbl_804CB94C->x4) {
        tplRelease(&lbl_804CB94C->x4);
        lbl_804CB94C->x4 = (void*)z2;
    }
    if (lbl_804CB94C->x8) {
        tplRelease(&lbl_804CB94C->x8);
        lbl_804CB94C->x8 = 0;
    }
    }
}
#pragma use_lmw_stmw on
void illustRoomLoadPicture(void) {
    char buf[0x48];
    IData* d = lbl_804CB94C;
    int z = 0;
    d->xC = 4;
    lbl_804CB94C->x34[0] = z;
    fn_80290DDC(lbl_804CB94C->x34, "%s%s %s\x81^%s%s", controlGlyphBar(), messageTextResolve("MIR_SELECT"), controlGlyphA(), controlGlyphB(), messageTextResolve("MIR_RETURN"));
    if (lbl_804CB94C->x8) {
        tplRelease(&lbl_804CB94C->x8);
        lbl_804CB94C->x8 = (void*)z;
    }
    lbl_804CB94C->x8 = lbl_804CB94C->x4;
    strcpy(buf, "illust/akatuki/");
    fn_80291110(buf, d->x30[lbl_804CB94C->x10].x4);
    pathBuildLanguage(buf, ".cms", buf);
    tplLoadAndBind(&lbl_804CB94C->x4, buf);
}
#pragma use_lmw_stmw off
}
