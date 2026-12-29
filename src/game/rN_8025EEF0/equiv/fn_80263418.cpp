#include "game/names.h"
/* functionally equal (regs). Dictionary draw; helpers from ../fn_80263418.cpp, body from wip/fn_80263418.cpp */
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





static inline void dictDraw1(void) {
    int ofs;
    int i;

    i = 0;
    ofs = 0;
    for (; i < *lbl_804306E8.cnt1; ofs += 0x14, i++) {
        relationChartPersonBoxDraw((u8*)lbl_804306E8.t1 + ofs, lbl_804CC008->m6C[i]);
    }
}
static inline void dictDraw2(void) {
    int i;
    int ofs;

    i = 0;
    ofs = 0;
    for (; i < *lbl_804306E8.cnt2; ofs += 0x18, i++) {
        u8* e = (u8*)lbl_804306E8.t2 + ofs;
        if (lbl_804CC008->m70[i] != 0) {
            relationChartLinkDraw(e);
        }
    }
}
static inline void dictDraw3(void) {
    int ofs;
    int ofs2;
    int i;

    i = 0;
    ofs2 = 0;
    ofs = 0;
    for (; i < *lbl_804306E8.cnt3; ofs2 += 0x10, ofs += 8, i++) {
        relationChartGroupFrameDraw((u8*)lbl_80430710.tbl3 + ofs, (u8*)lbl_804306E8.t3 + ofs2, lbl_804CC008->m74[i]);
    }
}

#pragma push
#pragma use_lmw_stmw off
void relationChartDraw(void) {
    lbl_804CC008->f54 = -lbl_804CC008->m44 * lbl_804CC008->f64;
    lbl_804CC008->f58 = -lbl_804CC008->m46 * lbl_804CC008->f68;
    gfxStateBegin();
    transformApply2D(lbl_804CC008->f54, lbl_804CC008->f58, 50.0f, 0.0f, 0.0f, lbl_804CC008->f5C, lbl_804CC008->f60, 0.0f);
    gfxSetAlphaScale(0xFF);
    gfxStateEnd();
    tiledFrameDraw();
    dictDraw1();
    dictDraw2();
    dictDraw3();
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, 50.0f, 1.0f);
    gfxStateEnd();
    relationChartCornersDraw();
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, 18.0f, 1.0f);
    gfxStateEnd();
    relationChartPersonCardDraw();
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, 15.0f, 1.0f);
    gfxStateEnd();
    relationChartHintLineDraw();
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, 10.0f, 1.0f);
    gfxStateEnd();
    cursorArrowBounceDraw((int)(lbl_804CC008->m2A * lbl_804CC008->f5C - lbl_804CC008->m44 * lbl_804CC008->f64),
                (int)-(8.0f * (1.0f - lbl_804CC008->f68) - (lbl_804CC008->m2C * lbl_804CC008->f60 - lbl_804CC008->m46 * lbl_804CC008->f68)),
                1);
}
#pragma pop


}
