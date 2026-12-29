#include "game/names.h"
#include "game/rA_800068A0/types.h"
/* DVD error loop: polls the drive status, shows the error text and halts on a fatal error. */
extern "C" {
typedef long long s64;
typedef f32 Mtx[3][4];
typedef f32 Mtx44[4][4];
struct C4 { u8 r, g, b, a; };
#if TARGET_PC
struct DBlock { u8 x0[0x2C]; FE10_P32(void) user; };   /* Wii DVDCommandBlock layout */
#else
struct DBlock { u8 x0[0x2C]; void* user; };
#endif
extern u8 lbl_804CB0F0;
extern void* lbl_804CB0F4;
extern u32 lbl_804CB700;
extern int fn_802FAA84(void);
extern void fn_802FB1C4(DBlock*, void (*)(int, DBlock*));
extern void discErrorRequestComplete(int, DBlock*);
extern void fn_80320978(s64);
extern int soundFlagBitTestLocked(int);
extern void soundFadeTablesBeginMode2(f32);
extern void soundFadeTablesEndMode2(f32);
extern int fn_8031F6A8(void*);
extern void fn_803202B0(void*);
extern int widescreenFlagGet(void);
extern void fn_80320548(void*);
extern void fn_8033111C(int);
#if TARGET_PC
extern FE10_PROTO struct PadV * homeButtonFindPressedController(void);
#else
extern int homeButtonFindPressedController(void);
#endif
extern void homeButtonMenuBanOpen(void);
#if TARGET_PC
extern FE10_PROTO p32ret languageStringPtrGet(int);
#else
extern int languageStringPtrGet(int);
#endif
#if TARGET_PC
extern FE10_PROTO int textWidestLine(p32arg);
extern FE10_PROTO int textBlockHeight(p32arg);
#else
extern int textWidestLine(int);
extern int textBlockHeight(int);
#endif
extern void displayFrameBegin(void);
extern void gfxStateCachesReset(void);
extern void fn_80307298(int, f32, f32, f32, f32, C4);
extern void gfxSetColourUpdateThunk(int);
extern void gfxSetAlphaUpdateThunk(int);
extern void gfxSetDepthModeCached(int, int, u8);
extern void gfxSetZCompLocCached(int);
extern void gfxSetAlphaCompareCached(int, u8, int, int, u8);
extern void fn_80312F48(Mtx44, f32, f32, f32, f32, f32, f32);
extern void fn_80307D98(Mtx44, int);
extern void gfxSetCullModeCached(int);
extern void fn_80312318(Mtx);
extern void fn_80307E48(Mtx, int);
extern void fn_80307E98(Mtx, int);
extern void gfxSetCurrentMatrixCached(int);
extern void gfxSetBlendModeCached(int, int, int, int);
extern void discErrorBackdropDraw(s16, s16, s16);
extern const C4* textColourGet(int);
extern void dvdErrorTextBlit(C4, int, f32, f32, f32, f32);
extern void taskRootUpdate(int);
extern void displayFrameEnd(void);
extern void discErrorInputSlotsUpdate(void);
extern void fn_8032F774(int);
extern void fn_80330018(void);
extern void frameTimeStamp(void);
extern void resetSequencePollAndRun(void);
#if TARGET_PC
class Snd { public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); }
    void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); }
    void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } void v3C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); } void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); } void v48() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x48); } void v4C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x4C); }
    void v50() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x50); } void v54() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x54); } void v58() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x58); } void v5C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x5C); } void v60() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x60); } void v64() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x64); }
    void v68() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x68); } void v6C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x6C); } void v70() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x70); } void v74() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x74); } void v78() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x78); } void v7C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x7C); }
    void v80() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x80); } void v84() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x84); } void v88() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x88); } void v8C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x8C); } void v90() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x90); } void v94() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x94); }
    void v98() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x98); } void v9C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x9C); } void vA0() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0xA0); } void vA4() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0xA4); } void vA8() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0xA8); } void vAC() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0xAC); }
};
#else
class Snd { public:
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4C();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5C(); virtual void v60(); virtual void v64();
    virtual void v68(); virtual void v6C(); virtual void v70(); virtual void v74(); virtual void v78(); virtual void v7C();
    virtual void v80(); virtual void v84(); virtual void v88(); virtual void v8C(); virtual void v90(); virtual void v94();
    virtual void v98(); virtual void v9C(); virtual void vA0(); virtual void vA4(); virtual void vA8(); virtual void vAC();
};
#endif
extern Snd* lbl_804CB5B8;
void discErrorMonitorThread(void) {
    Mtx44 pr;
    Mtx m;
    DBlock b0;
    DBlock b1;
    volatile u8 d0;
    volatile u8 d1;
    int cnt;
    int th;
    int code;
    int st;
    int tw;
    int txt;
    cnt = 0;
    while (1) {
        code = -1;
        st = fn_802FAA84();
        switch (st) {
        case 4: code = 1; break;
        case 6: code = 2; break;
        case 11: code = 3; break;
        case -1: code = 4; break;
        case 7: code = 5; break;
        }
        if (code < 0) {
            if (--cnt < 0) cnt = 0;
        } else {
            if (++cnt > 3) cnt = 3;
        }
        if (code >= 0) {
            d0 = 0;
            b0.user = (void*)&d0;
            fn_802FB1C4(&b0, discErrorRequestComplete);
            while (d0 == 0) {
#if TARGET_PC
                fn_80320978(5LL * (*(u32*)FE10_ABS(0x800000F8) / 4 / 1000));
#else
                fn_80320978(5LL * (*(u32*)0x800000F8 / 4 / 1000));
#endif
            }
            if (b0.user == 0) {
                lbl_804CB0F0 = 1;
                goto chk;
            }
        }
        if (code < 0) {
            d1 = 0;
            b1.user = (void*)&d1;
            fn_802FB1C4(&b1, discErrorRequestComplete);
            while (d1 == 0) {
#if TARGET_PC
                fn_80320978(5LL * (*(u32*)FE10_ABS(0x800000F8) / 4 / 1000));
#else
                fn_80320978(5LL * (*(u32*)0x800000F8 / 4 / 1000));
#endif
            }
            if (b1.user != 0 && cnt == 0) {
                lbl_804CB0F0 = 0;
            }
        }
    chk:
        if (lbl_804CB700 & 0x100) {
            lbl_804CB0F0 = 0;
        }
        if (lbl_804CB0F0 != 0 && soundFlagBitTestLocked(1) == 0) {
            lbl_804CB5B8->vAC();
            soundFadeTablesBeginMode2(0.0f);
        } else if (lbl_804CB0F0 == 0 && soundFlagBitTestLocked(1) != 0) {
            if (fn_8031F6A8(lbl_804CB0F4) != 0) {
                fn_803202B0(lbl_804CB0F4);
            }
            soundFadeTablesEndMode2(0.0f);
        }
        f32 w = widescreenFlagGet() ? 0x31C : 0x260;
        f32 h = widescreenFlagGet() ? 0x1C0 : 0x1C0;
        if (lbl_804CB0F0 != 0 && code >= 0 && cnt > 2) {
            if (st == -1) {
                fn_80320548(lbl_804CB0F4);
            }
            fn_8033111C(0);
            if (st != -1 && homeButtonFindPressedController() != 0) {
                homeButtonMenuBanOpen();
            }
            txt = languageStringPtrGet(code);
            tw = textWidestLine(txt);
            th = textBlockHeight(txt);
            displayFrameBegin();
            gfxStateCachesReset();
            C4 fog;
            *(u32*)&fog = 0;
            fn_80307298(0, 0.0f, 0.0f, 0.0f, 0.0f, fog);
            gfxSetColourUpdateThunk(1);
            gfxSetAlphaUpdateThunk(1);
            gfxSetDepthModeCached(0, 3, 0);
            gfxSetZCompLocCached(1);
            gfxSetAlphaCompareCached(7, 0, 1, 7, 0);
            fn_80312F48(pr, -(h / 2.0f), h / 2.0f, -(w / 2.0f), w / 2.0f, 0.0f, -100.0f);
            fn_80307D98(pr, 1);
            gfxSetCullModeCached(0);
            fn_80312318(m);
            fn_80307E48(m, 0);
            fn_80307E98(m, 0);
            gfxSetCurrentMatrixCached(0);
            gfxSetBlendModeCached(1, 4, 5, 0);
            discErrorBackdropDraw(0, w, h);
            const C4* c = textColourGet(1);
            dvdErrorTextBlit(*c, txt, -((f32)tw / 2.0f), -((f32)th / 2.0f), 10.0f, 1.0f);
            if (st != -1) {
                taskRootUpdate(7);
            }
            displayFrameEnd();
            if (st != -1) {
                discErrorInputSlotsUpdate();
            }
            if (st == -1) {
                fn_8032F774(0);
                while (1) {
                    fn_80330018();
                }
            }
            frameTimeStamp();
            resetSequencePollAndRun();
        } else {
            fn_80330018();
        }
    }
}
}
