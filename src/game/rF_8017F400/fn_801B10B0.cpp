#include "game/names.h"
#include "game/rF_8017F400/types.h"
#pragma auto_inline off
extern "C" {
/* picture list input: moves between tabs, thumbnails and columns */
#if TARGET_PC
typedef struct LData {
    FE10_P32(void) res;
    FE10_P32(void) x4;
    u8 pad8[0xC];
    FE10_P32(void) x14;
    FE10_P32(void) x18;
    int x1C;
    int x20;
    int x24;
    int x28;
    int x2C;
    int x30;
    int x34;
    int x38;
    int x3C;
    int x40;
    int x44;
    int x48;
    int x4C;
    int x50;
    int x54;
    int x58;
    int x5C;
    int x60;
} LData;
#else
typedef struct LData {
    void* res;
    void* x4;
    u8 pad8[0xC];
    void* x14;
    void* x18;
    int x1C;
    int x20;
    int x24;
    int x28;
    int x2C;
    int x30;
    int x34;
    int x38;
    int x3C;
    int x40;
    int x44;
    int x48;
    int x4C;
    int x50;
    int x54;
    int x58;
    int x5C;
    int x60;
} LData;
#endif
#if TARGET_PC
class Pad { public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); }
    void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); }
    void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); }
    u32 trig() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x3C); }
    void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); }
    u32 held() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x48); }
};
#else
class Pad { public:
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38();
    virtual u32 trig();
    virtual void v40(); virtual void v44();
    virtual u32 held();
};
#endif
extern LData* lbl_804CB9BC;
extern void* lbl_804CB9B8;
extern Pad* lbl_804CB5B8;
extern u8 lbl_8041EB20[];
extern char lbl_8036DCE0[];
#if TARGET_PC
extern FE10_PROTO p32ret gameListSize(void*);
#else
extern int gameListSize(void*);
#endif
extern f32 easeValue(f32, f32, f32, f32, int);
extern void scrollbarSetScrollRow(void*, int);
extern int inputSuspendedOnly(void);
extern int helpWindowIsOpen(void*);
extern void* tutorialMenuTabCaption(void);
extern void helpWindowOpenFromList(void*, void*, void*, f32, f32);
extern void helpWindowHideArrow(void*);
extern void helpWindowClose(void*);
extern void procScriptGotoState(void*, int);
extern void soundSfxStart(const char*, f32);
extern void tutorialMenuHighlightMove(int);
extern void tutorialMenuSortEntries(void);
extern void tutorialMenuCursorUp(void);
extern void tutorialMenuCursorDown(void);
extern void listIterBegin(void**, void*);
extern void listAdvanceSigned(void**, int);
extern void listAdvanceNodes(void**, int);
extern void** listIterCopy(void**, void**);
extern int tutorialMenuGroupFirstIndex(void**, int);
extern s8 tutorialMenuGroupLastIndex(void**, int);
extern int fn_8028DB44(int);
#if TARGET_PC   /* float width of the definition: PowerPC registers hold both, host registers do not */
extern double mathSqrtOfUnsigned(int);
#else
extern f32 mathSqrtOfUnsigned(int);
#endif

void tutorialMenuUpdate(void) {
    int last = gameListSize(lbl_804CB9BC->x18) - 1;
    u32 held;
    u32 trig;
    void* a1; void* a2; void* a3; void* a4; void* a5; void* a6;
    void* b1; void* b2; void* b3; void* b4; void* b5; void* b6;
    gameListSize(lbl_804CB9BC->x18);
    if (lbl_804CB9BC->x48 > 0) lbl_804CB9BC->x48--;
    lbl_804CB9BC->x4C = (int)easeValue(lbl_804CB9BC->x54, lbl_804CB9BC->x5C, 4 - lbl_804CB9BC->x48, 4.0f, 0);
    lbl_804CB9BC->x50 = (int)easeValue(lbl_804CB9BC->x58, lbl_804CB9BC->x60, 4 - lbl_804CB9BC->x48, 4.0f, 0);
    if (lbl_804CB9BC->x30 > 0) lbl_804CB9BC->x30--;
    lbl_804CB9BC->x3C = (int)easeValue(lbl_804CB9BC->x40, lbl_804CB9BC->x44, lbl_804CB9BC->x34 - lbl_804CB9BC->x30, lbl_804CB9BC->x34, 0);
    scrollbarSetScrollRow(lbl_804CB9BC->x14, lbl_804CB9BC->x3C);
    if (inputSuspendedOnly() != 0) return;
    if (lbl_804CB9BC->x30 > 0) return;
    held = lbl_804CB5B8->held();
    trig = lbl_804CB5B8->trig();
    if ((held & 0x2000) && helpWindowIsOpen(lbl_8041EB20) == 0) {
        LData* d = lbl_804CB9BC;
        void* s = tutorialMenuTabCaption();
        helpWindowOpenFromList(lbl_8041EB20, lbl_804CB9B8, s, d->x4C, d->x50);
        helpWindowHideArrow(lbl_8041EB20);
        return;
    }
    if ((held & 0x2800) && helpWindowIsOpen(lbl_8041EB20) != 0) {
        helpWindowClose(lbl_8041EB20);
        return;
    }
    if ((held & 0x800) && helpWindowIsOpen(lbl_8041EB20) == 0) {
        procScriptGotoState(lbl_804CB9B8, 5);
        soundSfxStart(lbl_8036DCE0 + 0x7F, 0.0f);
        return;
    }
    if ((held & 0x400) && lbl_804CB9BC->x28 == 2 && helpWindowIsOpen(lbl_8041EB20) == 0) {
        procScriptGotoState(lbl_804CB9B8, 2);
        return;
    }
    u32 m = held & 0x800008;
    if (m || (trig & 0x800008)) {
        switch (lbl_804CB9BC->x28) {
        case 0: {
            int o = lbl_804CB9BC->x24;
            lbl_804CB9BC->x24 = o - 1;
            if (lbl_804CB9BC->x24 < 0) lbl_804CB9BC->x24 = 0;
            if (o != lbl_804CB9BC->x24) {
                tutorialMenuSortEntries();
                lbl_804CB9BC->x3C = 0;
                lbl_804CB9BC->x44 = 0;
                lbl_804CB9BC->x40 = 0;
                lbl_804CB9BC->x38 = 0;
                lbl_804CB9BC->x34 = 0;
                lbl_804CB9BC->x30 = 0;
                lbl_804CB9BC->x2C = 0;
                tutorialMenuHighlightMove(0);
                soundSfxStart(lbl_8036DCE0 + 0x8F, 0.0f);
            }
            break;
        }
        case 1: {
            listIterBegin(&a1, lbl_804CB9BC->x18);
            listAdvanceSigned(&a1, lbl_804CB9BC->x2C);
            if (tutorialMenuGroupFirstIndex(listIterCopy(&b1, &a1), 0) == 0) {
                if (m) {
                    int k;
                    listIterBegin(&a2, lbl_804CB9BC->x18);
                    listAdvanceNodes(&a2, gameListSize(lbl_804CB9BC->x18) - 1);
                    k = tutorialMenuGroupFirstIndex(listIterCopy(&b2, &a2), 0);
                    lbl_804CB9BC->x40 = lbl_804CB9BC->x38;
                    while (lbl_804CB9BC->x2C != k) tutorialMenuCursorDown();
                    tutorialMenuHighlightMove((int)mathSqrtOfUnsigned(gameListSize(lbl_804CB9BC->x18) << 2));
                    soundSfxStart(lbl_8036DCE0 + 0x8F, 0.0f);
                }
            } else {
                int k;
                lbl_804CB9BC->x40 = lbl_804CB9BC->x38;
                tutorialMenuCursorUp();
                listIterBegin(&a3, lbl_804CB9BC->x18);
                listAdvanceSigned(&a3, lbl_804CB9BC->x2C);
                k = tutorialMenuGroupFirstIndex(listIterCopy(&b3, &a3), 0);
                while (lbl_804CB9BC->x2C != k) tutorialMenuCursorUp();
                tutorialMenuHighlightMove((fn_8028DB44(lbl_804CB9BC->x3C - lbl_804CB9BC->x38) * 4 / 32) / 2);
                soundSfxStart(lbl_8036DCE0 + 0x8F, 0.0f);
            }
            break;
        }
        case 2:
            if (lbl_804CB9BC->x2C == 0) {
                if (m) {
                    lbl_804CB9BC->x40 = lbl_804CB9BC->x38;
                    while (lbl_804CB9BC->x2C != last) tutorialMenuCursorDown();
                    tutorialMenuHighlightMove((int)mathSqrtOfUnsigned(gameListSize(lbl_804CB9BC->x18) << 2));
                    soundSfxStart(lbl_8036DCE0 + 0x8F, 0.0f);
                }
            } else {
                lbl_804CB9BC->x40 = lbl_804CB9BC->x38;
                tutorialMenuCursorUp();
                tutorialMenuHighlightMove(4);
                soundSfxStart(lbl_8036DCE0 + 0x8F, 0.0f);
            }
            break;
        }
        return;
    }
    m = held & 0x400004;
    if (m || (trig & 0x400004)) {
        switch (lbl_804CB9BC->x28) {
        case 0: {
            int o = lbl_804CB9BC->x24;
            lbl_804CB9BC->x24 = o + 1;
            if (lbl_804CB9BC->x24 >= 3) lbl_804CB9BC->x24 = 2;
            if (o != lbl_804CB9BC->x24) {
                tutorialMenuSortEntries();
                lbl_804CB9BC->x3C = 0;
                lbl_804CB9BC->x44 = 0;
                lbl_804CB9BC->x40 = 0;
                lbl_804CB9BC->x38 = 0;
                lbl_804CB9BC->x34 = 0;
                lbl_804CB9BC->x30 = 0;
                lbl_804CB9BC->x2C = 0;
                tutorialMenuHighlightMove(0);
                soundSfxStart(lbl_8036DCE0 + 0x8F, 0.0f);
            }
            break;
        }
        case 1: {
            listIterBegin(&a4, lbl_804CB9BC->x18);
            listAdvanceSigned(&a4, lbl_804CB9BC->x2C);
            s8 v = tutorialMenuGroupLastIndex(listIterCopy(&b4, &a4), 0);
            if (v == last) {
                if (m) {
                    lbl_804CB9BC->x40 = lbl_804CB9BC->x38;
                    while (lbl_804CB9BC->x2C != 0) tutorialMenuCursorUp();
                    tutorialMenuHighlightMove((int)mathSqrtOfUnsigned(gameListSize(lbl_804CB9BC->x18) << 2));
                    soundSfxStart(lbl_8036DCE0 + 0x8F, 0.0f);
                }
            } else {
                int k;
                lbl_804CB9BC->x40 = lbl_804CB9BC->x38;
                listIterBegin(&a5, lbl_804CB9BC->x18);
                listAdvanceSigned(&a5, lbl_804CB9BC->x2C);
                k = tutorialMenuGroupFirstIndex(listIterCopy(&b5, &a5), 1);
                while (k != lbl_804CB9BC->x2C) tutorialMenuCursorDown();
                tutorialMenuHighlightMove((fn_8028DB44(lbl_804CB9BC->x3C - lbl_804CB9BC->x38) * 4 / 32) / 2);
                soundSfxStart(lbl_8036DCE0 + 0x8F, 0.0f);
            }
            break;
        }
        case 2:
            if (lbl_804CB9BC->x2C == last) {
                if (m) {
                    lbl_804CB9BC->x40 = lbl_804CB9BC->x38;
                    while (lbl_804CB9BC->x2C != 0) tutorialMenuCursorUp();
                    tutorialMenuHighlightMove((int)mathSqrtOfUnsigned(gameListSize(lbl_804CB9BC->x18) << 2));
                    soundSfxStart(lbl_8036DCE0 + 0x8F, 0.0f);
                }
            } else {
                lbl_804CB9BC->x40 = lbl_804CB9BC->x38;
                tutorialMenuCursorDown();
                tutorialMenuHighlightMove(4);
                soundSfxStart(lbl_8036DCE0 + 0x8F, 0.0f);
            }
            break;
        }
        return;
    }
    if (trig & 0x100001) {
        switch (lbl_804CB9BC->x28) {
        case 1:
            lbl_804CB9BC->x28 = 0;
            tutorialMenuHighlightMove(0);
            soundSfxStart(lbl_8036DCE0 + 0x8F, 0.0f);
            break;
        case 2: {
            int k;
            listIterBegin(&a6, lbl_804CB9BC->x18);
            listAdvanceSigned(&a6, lbl_804CB9BC->x2C);
            k = tutorialMenuGroupFirstIndex(listIterCopy(&b6, &a6), 0);
            lbl_804CB9BC->x40 = lbl_804CB9BC->x38;
            while (lbl_804CB9BC->x2C != k) tutorialMenuCursorUp();
            lbl_804CB9BC->x28 = 1;
            tutorialMenuHighlightMove((fn_8028DB44(lbl_804CB9BC->x3C - lbl_804CB9BC->x38) * 4 / 32) / 2);
            soundSfxStart(lbl_8036DCE0 + 0x8F, 0.0f);
            break;
        }
        }
        return;
    }
    if (trig & 0x200002) {
        switch (lbl_804CB9BC->x28) {
        case 0:
            lbl_804CB9BC->x28 = 1;
            tutorialMenuHighlightMove(0);
            soundSfxStart(lbl_8036DCE0 + 0x8F, 0.0f);
            break;
        case 1:
            lbl_804CB9BC->x28 = 2;
            tutorialMenuHighlightMove(0);
            soundSfxStart(lbl_8036DCE0 + 0x8F, 0.0f);
            break;
        }
    }
}
}
