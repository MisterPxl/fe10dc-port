#include "game/names.h"
#include "game/rL_80133EB4/talk.h"
#pragma auto_inline off
extern "C" {
static inline void B4(Talk* t) {
    t->x1f2 = 2;
    if (fadeOverlayGetStateBits() & 4) {
        t->x1f2 = 2;
    } else if (fadeOverlayGetStateBits() & 8) {
        t->x1f2 = 5;
    } else {
        if (!(lbl_804CB878 & 0x80)) t->x1f2 = 0;
        fadeOverlayStartMapped(3, lbl_804181AC.x204);
    }
}
void talkFadeModeStart(void) { B4(&lbl_804181AC); }
static inline void Adv(Talk* t) { lbl_804CB878 &= ~0x30; t->cur = t->cur + 2; }
static inline void Adv2(Talk* t) { char* c = t->cur; lbl_804CB878 &= ~0x30; t->cur = c + 2; }
void talkResume(void) {
    if (lbl_804181AC.proc == 0 || procFindByScript(lbl_80386A98) == 0) return;
    talkStateFlagsClearBits130(&lbl_804CB878);
    nodeHoldParent(lbl_804181AC.proc);
    {
        Talk* t = &lbl_804181AC;
        t->cur += 2; lbl_804CB878 &= ~0x30;
        procScriptGotoState(lbl_804181AC.proc, 0);
    }
    messageSkipReadyUpdate(&lbl_804CB878);
    if (lbl_804CB700 & 1) {
        talkMessageScriptRun(lbl_804181AC.proc);
    } else {
        u8* q = scriptVmGetCurrent();
        q[0x1C] = 1;
    }
}
void talkAwayUpdate(PT* p) {
/*P*/
    Talk* q1;
    Talk* t;
    Talk* q2;
    int i1;
    int i2;
/*E*/
    t = p->t;
    if (t->x1e9 != 0 || (lbl_804CB878 & 0x8000)) {
        forceFadeStart(3, 0x85);
        nodeUnblock(p);
    } else {
        {
            q1=t;
            for (i1 = 0; i1 < 5; i1++, q1=(Talk*)((u8*)q1+4)) {
                if (q1->actor[0]) faceFadeOut(q1->actor[0], p);
            }
        }
        {
            q2=t;
            for (i2 = 0; i2 < 9; i2++, q2=(Talk*)((u8*)q2+4)) {
                if (q2->x21c[0]) talkWindowFadeOut(q2->x21c[0], p);
            }
        }
        faceNameClose();
        if (t->x18) rectFadeOut(rectNodeFindByName(t->x18), 8);
        nodeUnblock(p);
    }
}

}
