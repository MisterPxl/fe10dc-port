#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/fn_wf.h"
#if TARGET_PC   /* the chapter record (FE10Data) is big-endian: its name pointer too */
#define FE10_CHAPNAME(p) ((char*)fe10_p32(fe10_ld32(p)))
#else
#define FE10_CHAPNAME(p) *p
#endif
extern "C" {
extern u8 lbl_8038FAA0[], lbl_803CAB38[], lbl_803715F0[];
extern char lbl_80371974[];
const char** gameDataCurrentChapterRecord(void*);
void fn_80290D04(char*, int, const char*, ...);
void* residentSymbolFind(const char*);
#if TARGET_PC
struct W68 { WF w; int a40; LN l44; u8 x4c; s16 x4e, x50, x52, x54, x56; u8 p[8]; FE10_P32(void) x60; int x64, x68; FE10_P32(void) x6c; };
#else
struct W68 { WF w; int a40; LN l44; u8 x4c; s16 x4e, x50, x52, x54, x56; u8 p[8]; void* x60; int x64, x68; void* x6c; };
#endif
W68* shopListWindowCtor(W68* o, int x, int y, int w, int h, int z, int fl) {
    char buf[0x20];
    gInit((G40*)o, x, y, (s16)x + (s16)w, (s16)y + (s16)h, w, h, z, 0x10);
    o->w.vt = lbl_8038FAA0;
    o->x4c = 1;
    o->x4e = 0;
    o->x50 = -0x8000;
    o->x52 = -0x8000;
    o->x54 = 0x20;
    o->x56 = 1;
    o->x60 = fl ? fn_80079150(0xc) : 0;
    o->x64 = 0;
    o->x68 = 0;
    o->x6c = 0;
    ((Lst*)o)->v2C();
    fn_80290D04(buf, 0x20, lbl_80371974, FE10_CHAPNAME(gameDataCurrentChapterRecord(lbl_803CAB38)));
    o->x6c = residentSymbolFind(buf);
    if (!o->x6c) o->x6c = lbl_803715F0;
    return o;
}
}
