#include "game/names.h"
/* trialMenuSetHelpText and procTrialMenuStep (mode title sprintf): all but the register of the string base match.
   The original keeps lbl_8036D68C in r26 and the messageTextResolve results in r27..r31; ours always gives the base r31,
   whichever declaration order or inline is used. */
void procTrialMenuStep(CProc* p) {
    const char* e;
    int c;
    const char* b;
    int a;
    const char* t;
    CData* d = p->d;
    d->x88 = 1;
    d->x5 = 0;
    d->x16 = 1;
    d->x17 = 1;
    d->x18 = 0;
    d->x1A = 0x1C2;
    d->x1C = 0x3D;
    trialMenuBuildEntryRows(d);
    soundSfxStart(lbl_8036D68C + 0x15A, 0.0f);
    t = messageTextResolve(lbl_8036D68C + 0x173);
    a = controlGlyphB(t);
    b = messageTextResolve(lbl_8036D68C + 0x108);
    c = controlGlyphA(b);
    e = messageTextResolve(lbl_8036D68C + 0xFD);
    fn_80290DDC(d->title, lbl_8036D68C + 0xEE, controlGlyphMinus(e), e, c, b, a, t);
}

