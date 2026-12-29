#include "game/names.h"
/* EXACT (round 23a): glossaryTextSplitLines and glossaryTextSplitLinesRaw, from equiv/fn_80263D18.cpp (fn_80263D18.cpp is an unrelated earlier file of this TU); declaration order ofs, c, n, col, l in both, found by a grid over declaration x initialisation orders. */
/* symcheck: r21 review. Fixed in both functions: the parameter is `char* s`, not `const char* s`. With const the compiler
   read `*s` for the end test BEFORE the `l[col] = 0` store, the original reads it AFTER (same block, so `sched` accepted
   it); the two differ if the text being split lies in the line buffer being written. Now both are class `regs` (same
   instruction order as the original; 16 and 14 words) and symcheck is clean. Declare them `char*` in callers. */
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

/* ---- from rN_8025EEF0/wip/fn_80263D18.cpp ---- */
extern "C" {
/* glossaryTextSplitLines (12 words) and glossaryTextSplitLinesRaw (10 words): loop-register colours and load of *s after the store. */
/* copies text into lines, skipping the 02 'm' 'c' and 02 'm' 'd' control sequences */
void glossaryTextSplitLines(char* s) {
/*P*/
    int ofs;
    int c;
    int n;
    int col;
    char* l;
/*E*/
    col = 0;
    n = 0;
    ofs = 0;
    for (;;) {
        c = *(u8*)s;
        if ((c == 2 && s[1] == 'm' && s[2] == 'c') || ((s8)c == 2 && s[1] == 'm' && s[2] == 'd')) {
            s += 3;
        } else if ((s8)c == 0 || (s8)c == '\n') {
            n++;
#if TARGET_PC
            l = ((char*)fe10_p32(*(u32*)((u8*)lbl_804CC004->lines + ofs)));
#else
            l = *(char**)((u8*)lbl_804CC004->lines + ofs);
#endif
            ofs += 4;
            l[col] = 0;
            if (*s == 0) {
                break;
            }
            col = 0;
            s++;
        } else {
            s++;
#if TARGET_PC
            (((char*)fe10_p32(*(u32*)((u8*)lbl_804CC004->lines + ofs))))[col] = c;
#else
            (*(char**)((u8*)lbl_804CC004->lines + ofs))[col] = c;
#endif
            col++;
        }
    }
    lbl_804CC004->nlines = n;
}

void glossaryTextSplitLinesRaw(char* s) {
/*P*/
    int ofs;
    int c;
    int n;
    int col;
    char* l;
/*E*/
    col = 0;
    n = 0;
    ofs = 0;
    for (;;) {
        c = *(u8*)s;
        if ((s8)c == 0 || (s8)c == '\n') {
            n++;
#if TARGET_PC
            l = ((char*)fe10_p32(*(u32*)((u8*)lbl_804CC008->lines + ofs)));
#else
            l = *(char**)((u8*)lbl_804CC008->lines + ofs);
#endif
            ofs += 4;
            l[col] = 0;
            if (*s == 0) {
                break;
            }
            col = 0;
            s++;
        } else {
            s++;
#if TARGET_PC
            (((char*)fe10_p32(*(u32*)((u8*)lbl_804CC008->lines + ofs))))[col] = c;
#else
            (*(char**)((u8*)lbl_804CC008->lines + ofs))[col] = c;
#endif
            col++;
        }
    }
    lbl_804CC008->nlines = n;
}
}
