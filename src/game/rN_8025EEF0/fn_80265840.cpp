#include "game/names.h"
/* Dictionary relation chart: unit box */
#include "game/rN_8025EEF0/dict.h"
#include "game/rN_8025EEF0/prim2d.h"

extern "C" {

void gfxDepthAddInState(f32 v);
void gfxSelectScreenMatrix(void);
int textWidthEscaped(const char* s, int a, f32 v);
void textDrawFormattedSized(int x, int y, int a, int b, int c, f32 s, f32 t, const char* f, ...);
u8* rectNodeFindByName(const char* s);
u8* menuObjectSpawn(const char* s, void* p);
#if TARGET_PC
FE10_PROTO char * fn_80291480(const char* a, const char* b);
#else
int fn_80291480(const char* a, const char* b);
#endif
void gfxSetQuadRect(f32 x, f32 y, f32 w, f32 h);
void gfxSetColour(int r, int g, int b, int a);

#if TARGET_PC
struct RelBox { FE10_BP32(const char) name; FE10_BES16 x; FE10_BES16 y; FE10_BP32(const char) msg; FE10_BES16 tx; FE10_BES16 ty; };   /* dictionary.bin: big-endian */
#else
struct RelBox { const char* name; s16 x; s16 y; const char* msg; s16 tx; s16 ty; };
#endif

static inline void SetPos(u8* p, f32 x, f32 y) { *(f32*)(p + 0x40) = x; *(f32*)(p + 0x44) = y; }
static inline void SetV(u8* p, f32 x, f32 y) { *(f32*)(p + 0x4C) = x; *(f32*)(p + 0x50) = y; }
static inline void SetS(u8* p, f32 x, f32 y) { *(f32*)(p + 0x54) = x; *(f32*)(p + 0x58) = y; }

void relationChartGroupFrameDraw(u8* m, RelBox* e, int flag) {
        int tx;
    f32 sc;
    u8* q;
    u8* p2;
    const char* name;
    int ty;
    u8* p;
    const char* s;
    int x;
    char buf[0x40];
    int y;
    int w;
    int bw;
    const char* msg;

    x = e->x;
    y = e->y;
    tx = e->tx;
    ty = e->ty;
    sc = 0.7f;
    if (e->name != 0) {
        if (*(u32*)(saveSystemBlockAddress() + 0x18C0) & 0x80000000) {
            s = lbl_80372C90;
            name = e->name;
            if (fn_80291188(name, s + 0x1F7) == 0 || fn_80291188(name, s + 0x200) == 0) {
                fn_80290DDC(buf, lbl_80372C90 + 0x20B, name);
            } else {
                fn_80290DDC(buf, lbl_80372C90 + 0x11C, name);
            }
        } else {
#if TARGET_PC
            fn_80290DDC(buf, lbl_80372C90 + 0x11C, (const char*)(e->name));
#else
            fn_80290DDC(buf, lbl_80372C90 + 0x11C, e->name);
#endif
        }
        p = rectNodeFindByName(buf);
        if (p == 0) {
            p = menuObjectSpawn(buf, lbl_804CC000);
        }
        if (p != 0) {
            SetPos(p, (f32)x + lbl_804CC008->f54, (f32)y + lbl_804CC008->f58);
            SetV(p, 0.0f, 0.0f);
            SetS(p, lbl_804CC008->f5C, lbl_804CC008->f60);
        }
    }
    if (flag != 0 && (q = (u8*)e->msg) != 0) {
#if TARGET_PC
        if (fn_80291480(((const char*)fe10_p32(fe10_ld32(m + 4))), lbl_80372C90 + 0x10) != 0)
#else
        if (fn_80291480(*(const char**)(m + 4), lbl_80372C90 + 0x10) != 0)
#endif
        {
            fn_80290DDC(buf, lbl_80372C90 + 0x11C, (const char*)q);
            p2 = rectNodeFindByName(buf);
            if (p2 == 0) {
                p2 = menuObjectSpawn(buf, lbl_804CC000);
            }
            if (p2 != 0) {
                f32 a;
                if (widescreenFlagGet() != 0) {
                    a = 0.764f;
                } else {
                    a = 1.0f;
                }
                SetPos(p2, (f32)tx + lbl_804CC008->f54, (f32)ty + lbl_804CC008->f58);
                SetV(p2, tx, ty);
                SetS(p2, lbl_804CC008->f5C * a, lbl_804CC008->f60);
            }
        } else {
            gfxDepthAddInState(-4.0f);
            msg = messageTextResolve(e->msg);
            w = textWidthEscaped(msg, -1, sc);
            gfxStateBegin();
            gfxStateLoadTexture(0, 0x12);
            gfxStateEnd();
            gfxDrawBegin(1);
            bw = w + 10;
            gfxSetQuadRect(tx - bw / 2, ty, bw, 20.0f);
            gfxSetColour(0x5A, 0x4B, 0x40, 0xFF);
            gfxDrawEnd();
            gfxDepthAddInState(-1.0f);
            gfxSelectScreenMatrix();
            textDrawFormattedSized((s16)(tx - w / 2), (s16)(ty + 1), 1, 0, 0, sc, 0.0f, msg);
            gfxDepthAddInState(5.0f);
        }
    }
}

}
