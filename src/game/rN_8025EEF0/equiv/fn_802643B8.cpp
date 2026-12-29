#include "game/names.h"
/* r19: self-contained (helpers of fn_80263418.cpp + wip fragment); `sched` level. */
/* Dictionary menu: relation chart draw and teardown */
#include "game/rN_8025EEF0/dict.h"
#include "game/rN_8025EEF0/prim2d.h"

#pragma use_lmw_stmw on

extern "C" {

void transformApply2D(f32 x, f32 y, f32 z, f32 a, f32 b, f32 sx, f32 sy, f32 c);
void tiledFrameDraw(void);
void relationChartPersonBoxDraw(void* e, int a);
void relationChartLinkDraw(void* e);
void relationChartGroupFrameDraw(void* a, void* b, int c);
void relationChartCornersDraw(void);
void relationChartPersonCardDraw(void);
void relationChartHintLineDraw(void);
void cursorArrowBounceDraw(int x, int y, int a);
void faceTplRelease(void* p);
void faceRelease(void* p);
void glossaryNodesDestroy(void);
void fileEntryReleaseInternal(const char* s);
void pathBuildLanguage(const char* a, const char* b, char* out);
void mapVisualizeHoldDrop(void);
extern int* lbl_804CC00C;


#if TARGET_PC
class DtorObj28 {
public:
    u8 pad[0x28];
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); }
    void dtor(int del) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14, del); }
};
#else
class DtorObj28 {
public:
    u8 pad[0x28];
    virtual void v08(); virtual void v0C(); virtual void v10();
    virtual void dtor(int del);
};
#endif
void procDictionaryDtor(void);


}

/* ---- from rN_8025EEF0/wip/fn_802643B8.cpp ---- */
extern "C" {
/* glossaryTabsDraw: 10 words. st should be r30, the page-match flag r29; increments come y, then ofs. */
void gfxDepthAddInState(f32 v);
void gfxSelectScreenMatrix(void);
void textDrawFormattedSized(s16 x, s16 y, u8 a, int b, int c, f32 s, f32 t, const char* f, ...);
void captionLabelDraw(int x, int y, int w, int h, int a, int b, int c);
void cursorArrowBounceDraw(int x, int y, int a);
const char* personDisplayName(void* p);
int textWidthEscaped(const char* s, int a, f32 v);
void textDrawPulsedAt(f32 x, f32 y, int a, const char* s);

static inline u8 pageSel(DictState* st, int i) { return st->page - i == 0; }

#pragma push
#pragma use_lmw_stmw off
void glossaryTabsDraw(int x, int y) {
    DictState* st = lbl_804CC004;
    int ofs;
    int i;
    gfxDepthAddInState(-1.0f);
    gfxSelectScreenMatrix();
    i = 0;
    ofs = 0;
    do {
        int sel = i == st->page;
#if TARGET_PC
        textDrawFormattedSized(x, y, (u8)sel, 1, 0, 1.0f, 0.0f, messageTextResolve(((const char*)fe10_p32(fe10_ld32((u8*)lbl_804306E8.t0 + ofs)))))  /* big-endian */;
#else
        textDrawFormattedSized(x, y, (u8)sel, 1, 0, 1.0f, 0.0f, messageTextResolve(*(const char**)((u8*)lbl_804306E8.t0 + ofs)));
#endif
        i++;
        y += 0x18;
        ofs += 8;
    } while (i < 2);
    if (lbl_804CC004->mode == 0) {
        gfxDepthAddInState(-1.0f);
        captionLabelDraw(st->m1A + 0x2E, st->m1C + 0xC, 0xB4, 0x17, 0x19, 0x4B, 1);
        gfxDepthAddInState(-1.0f);
        cursorArrowBounceDraw(st->m1A, st->m1C, 1);
        gfxDepthAddInState(2.0f);
    }
    gfxDepthAddInState(1.0f);
}
#pragma pop

}
