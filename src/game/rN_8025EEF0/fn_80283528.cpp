#include "game/names.h"
/* EXACT (round 23a): procSysMessWinStep and sysMessWinInput, from equiv/fn_80283528.cpp; the setPos coordinates are read into y then x locals before the inline call (load order) */
/* (older header, kept for history)  r19: copied from wip/fn_80283528.cpp; `sched` level (same instructions per basic block, order differs). */
/* (older header, kept for history)  procSysMessWinStep 12 words, sysMessWinInput 4 words: scheduling only, the loads of the x position and the duration constant come out in the other order. */
/* Confirm dialog (lbl_80430920): open and input */
#include "game/rN_8025EEF0/calls.h"

struct Cursor {
    s16 m0, m2, m4, m6, m8, mA, mC, mE, m10;
    u8 pad12[2];
    s16 m14;
    u8 pad16[0xA];
    s16 m20, m22, m24, m26;
};

extern "C" {

extern Cursor lbl_80430920;
extern u8 lbl_804CC0B0[8];
extern const char* lbl_804CC0B8;
extern const char* lbl_804CC0BC;
extern const char* lbl_804CC0C0;
extern int lbl_804CC0C4;
extern u8 lbl_804CC0C8;
extern s16 lbl_804CC0CA;
extern s16 lbl_804CC0CC;
extern char lbl_80373AA0[];
void sysMessWinInit(Cursor* c, void* a, int b, int d);
void soundSfxStart(const char* s, f32 v);

static inline void setPos(Cursor* c, int y, int d, int x) {
    c->m6 = c->m2;
    c->m8 = c->m4;
    c->mA = x;
    c->mC = y;
    c->m10 = d;
    c->mE = d;
    if (d == 0) {
        c->m2 = x;
        c->m4 = y;
    }
    c->m0 |= 1;
}
static inline void setPos1(Cursor* c, int x, int y, int d) {
    c->m6 = c->m2;
    c->m8 = c->m4;
    c->mA = x;
    c->mC = y;
    c->m10 = d;
    c->mE = d;
    if (d == 0) {
        c->m2 = x;
        c->m4 = y;
    }
    c->m0 |= 1;
}
static inline void setPos2(Cursor* c, int x, int d, int y) {
    c->m6 = c->m2;
    c->m8 = c->m4;
    c->mA = x;
    c->mC = y;
    c->m10 = d;
    c->mE = d;
    if (d == 0) {
        c->m2 = x;
        c->m4 = y;
    }
    c->m0 |= 1;
}
static inline void setPos3(Cursor* c, int d, int x, int y) {
    c->m6 = c->m2;
    c->m8 = c->m4;
    c->mA = x;
    c->mC = y;
    c->m10 = d;
    c->mE = d;
    if (d == 0) {
        c->m2 = x;
        c->m4 = y;
    }
    c->m0 |= 1;
}

void procSysMessWinStep(void) {
    int z = 0;
    lbl_804CC0CC = z;
    switch (lbl_804CC0CA) {
    case 0:
    case 1:
        sysMessWinInit(&lbl_80430920, lbl_804CC0B0, lbl_804CC0C8, 0);
        break;
    case 2:
    case 3:
        sysMessWinInit(&lbl_80430920, lbl_804CC0B0, lbl_804CC0C8, 1);
        if (lbl_804CC0C4 == 0) {
            { int y = lbl_80430920.m22; int x = lbl_80430920.m20; setPos(&lbl_80430920, y, z, x); }
        } else if (lbl_804CC0C4 == 1) {
            { int y = lbl_80430920.m26; int x = lbl_80430920.m24; setPos(&lbl_80430920, y, z, x); }
        }
        break;
    }
    if (lbl_804CC0C8 != 0) {
        soundSfxStart(lbl_80373AA0 + 0xD, 0.0f);
    }
}

void sysMessWinInput(void* p) {
#if TARGET_PC   /* mouse pointing (port/rvl-extra/mouse.cpp): Yes / No under the mouse. The dialog is
                   centred (304, 244); Yes label at m20, No at m24 (x, screen space); the choice is the
                   side of the mouse from the middle between the end of Yes and the start of No */
    if (lbl_804CC0CA == 2 || lbl_804CC0CA == 3) {
        extern int fe10_mouse_point(float* x, float* y, const float* m60);
        extern void fe10_mouse_confirm(void);
        extern int textWidthEscaped(const char* s, int a, f32 v);
        float mx, my;
        int mr = fe10_mouse_point(&mx, &my, 0);
        extern int fe10_mouse_hand_pos(float* x, float* y);
        float hx, hy;
        /* the gauntlet (drawn at the cursor m2, m4) ties the dialog's space to the screen */
        if (mr && fe10_mouse_hand_pos(&hx, &hy) && my >= hy - 24 && my < hy + 24) {
            int a = textWidthEscaped(messageTextResolve(lbl_80373AA0), -1, 1.0f);
            int c = (lbl_80430920.m20 + a + lbl_80430920.m24) / 2;
            int ch = mx - hx + lbl_80430920.m2 < c ? 0 : 1;
            if (ch != lbl_804CC0C4) {
                soundSfxStart(lbl_80373AA0 + 0x31, 0.0f);
                lbl_804CC0C4 = ch;
                if (ch == 0) { int y = lbl_80430920.m22; int x = lbl_80430920.m20; setPos(&lbl_80430920, y, 4, x); }
                else { int y = lbl_80430920.m26; int x = lbl_80430920.m24; setPos(&lbl_80430920, y, 4, x); }
            }
            if (mr == 2) fe10_mouse_confirm();
        }
    }
#endif
    u32 k = lbl_804CB5B8->v48();
    switch (lbl_804CC0CA) {
    case 0:
        if (k & 0x400) {
            soundSfxStart(lbl_80373AA0 + 0x21, 0.0f);
            lbl_804CC0CC = 3;
            lbl_80430920.m14 = 300;
            lbl_80430920.m0 = 0;
            nodeUnblock(p);
        }
        break;
    case 1:
        break;
    case 2:
    case 3:
        if (k & 0x400) {
            if (lbl_804CC0C4 == 0) {
                if (lbl_804CC0B8 != 0) {
                    soundSfxStart(lbl_804CC0B8, 0.0f);
                }
                lbl_804CC0CC = 1;
            } else if (lbl_804CC0C4 == 1) {
                if (lbl_804CC0BC != 0) {
                    soundSfxStart(lbl_804CC0BC, 0.0f);
                }
                lbl_804CC0CC = 2;
            }
            lbl_80430920.m14 = 300;
            lbl_80430920.m0 = 0;
            nodeUnblock(p);
        } else if ((k & 0x800) && lbl_804CC0CA == 2) {
            if (lbl_804CC0C0 != 0) {
                soundSfxStart(lbl_804CC0C0, 0.0f);
            }
            lbl_804CC0CC = 4;
            lbl_80430920.m14 = 300;
            lbl_80430920.m0 = 0;
            nodeUnblock(p);
        } else {
            if (k & 0x100001) {
                if (lbl_804CC0C4 == 1) {
                    soundSfxStart(lbl_80373AA0 + 0x31, 0.0f);
                }
                lbl_804CC0C4 = 0;
                { int y = lbl_80430920.m22; int x = lbl_80430920.m20; setPos(&lbl_80430920, y, 4, x); }
            }
            if (k & 0x200002) {
                if (lbl_804CC0C4 == 0) {
                    soundSfxStart(lbl_80373AA0 + 0x31, 0.0f);
                }
                lbl_804CC0C4 = 1;
                { int y = lbl_80430920.m26; int x = lbl_80430920.m24; setPos(&lbl_80430920, y, 4, x); }
            }
        }
        break;
    }
}

}
