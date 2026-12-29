#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/vobj.h"
#pragma auto_inline off
extern "C" {
int textLineHeightScaled(f32, int);
void textDrawFormattedSimple(int, int, int, const char*, ...);
void uiNodeMapPoint(void*, void*, void*);
void uiWindowApplyScissor(void* p, void* arg);
void gfxStateBegin(void);
void gfxStateEnd(void);
#if TARGET_PC
FE10_PROTO void gfxStateLoadTexture(p32arg, int);
#else
void gfxStateLoadTexture(int, int);
#endif
#if TARGET_PC
FE10_PROTO void gfxSetStateCallback(ptr32<const void>, ptr32<const void>);
#else
void gfxSetStateCallback(void (*)(void*, void*), void*);
#endif
void gfxClearStateCallback(void);
const char* skillGetHelpText(void*);
char* strcpy(char*, const char*);
unsigned long strlen(const char*);
char* fn_8029135C(char*, const char*);
extern char lbl_80371B80[];
struct XY { s16 x, y; };
#if TARGET_PC   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
struct OE { FE10_P32(void) vt; int rc; s16 id; s16 pa; u8 pc[6]; s16 a12, a14, a16, a18; u8 p1a[4]; s16 a1e, a20; u8 p22[0x16]; u32 flags; u8 p3c[4]; FE10_P32(void) a40; XY a44; XY a48; };
#else
struct OE { void* vt; int rc; s16 id; s16 pa; u8 pc[6]; s16 a12, a14, a16, a18; u8 p1a[4]; s16 a1e, a20; u8 p22[0x16]; u32 flags; u8 p3c[4]; void* a40; XY a44; XY a48; };
#endif
static inline void setR(OE* o, s16 a, s16 b, s16 c, s16 d) { o->a44.x = a; o->a44.y = b; o->a48.x = c; o->a48.y = d; }
void eduSkillDetailPanelDrawContent(OE* o) {
    /*P*/
    char* p;
    const char* src;
    int ty;
    char* buf;
    int y;
/*E*/
    ((VO0N*)o)->v18();
    y = (s16)(o->a1e - 6);
    ty = (0x1a - textLineHeightScaled(1.0f, -1)) >> 1;
    setR(o, y - 4, 0x31, (s16)(o->a16 - o->a12) - o->a1e + 10, (s16)(o->a18 - o->a14) - o->a20 - 4);
    uiNodeMapPoint(o, &o->a44, &o->a44);
    uiNodeMapPoint(o, &o->a48, &o->a48);
    gfxStateBegin();
    gfxSetStateCallback(uiWindowApplyScissor, &o->a44);
    gfxStateLoadTexture(0, (u16)(o->flags | 3));
    gfxStateEnd();
    src = skillGetHelpText(o->a40);
    buf = (char*)__alloca(strlen(src) + 1);
    strcpy(buf, src);
    p = fn_8029135C(buf, lbl_80371B80 + 0xae);
    ty += 0x31;
    while (p != NULL) {
        textDrawFormattedSimple(y, (s16)ty, 1, p);
        ty += 0x1a;
        p = fn_8029135C(NULL, lbl_80371B80 + 0xae);
    }
    gfxStateBegin();
    gfxClearStateCallback();
    gfxStateEnd();
}
}
