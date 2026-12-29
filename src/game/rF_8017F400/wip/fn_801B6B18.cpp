#include "game/names.h"
/* near miss: first case wants `li r4,0; ...; srawi r0,r4,31; rlwinm r3,r3,0,27,27; or. r0,r3,r0` for the flag test, an s64 mask whose high word is an unfolded zero; plus decl order of d and n. Declarations in ../fn_801B7644.cpp */
static inline void Count(int d, int n, const char* full, const char* rest) {
    gfxStateBegin();
    gfxDepthAdd(5.0f);
    gfxStateLoadTexture(0, 0x13);
    gfxStateEnd();
    if (d == n) {
        textDrawFormattedSimple(0x2C, 0x17, 0x33, messageTextResolve(full));
        textDrawFormattedSimple(0xE8, 0x17, 1, STR(0x12), d, n);
    } else {
        messageArgSetInt(0, n - d);
        textDrawFormattedSimple(0x2C, 0x17, 0x33, messageTextResolve(rest));
        textDrawFormattedSimple(0xE8, 0x17, 1, STR(0x2F), d, n);
    }
}
void unitListDrawSortieCaption(LView* p) {
    switch (p->x6C) {
    case 1: {
        s16 d = 0;
        u8* u;
        gfxStateBegin();
        gfxClearStateCallback();
        gfxSetAlphaScale(0xFF);
        gfxStateEnd();
        for (u = lbl_804CB814[0].head; u != 0; ) {
            u64 f = *(u64*)(u + 0x108);
            u = *(u8**)(u + 0xE8);
            if ((f & 0x10) == 0) d++;
        }
        Count(d, (s16)lbl_803E7320[0], STR(0), STR(0x1F));
        break;
    }
    case 2: {
        s16 d = 0;
        u8* u;
        gfxStateBegin();
        gfxClearStateCallback();
        gfxSetAlphaScale(0xFF);
        gfxStateEnd();
        for (u = lbl_804CB814[5].head; u != 0; ) {
            u64 f = *(u64*)(u + 0x108);
            u = *(u8**)(u + 0xE8);
            if (f & 0x400000) d++;
        }
        Count(d, (s16)lbl_803E7320[0], STR(0x40), STR(0x56));
        break;
    }
    default:
        p->pages[p->x63]->draw(p->tex, 0.0f, 0.0f);
        break;
    }
}

