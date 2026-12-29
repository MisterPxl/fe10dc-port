#include "game/names.h"
// Near misses, see NOTES.md. Needs declarations from ../fn_800AADBC.cpp.
void faceDrawWithMouthAndEyes(int a, int b, int d, FW* w) {
    faceImageDraw(lbl_804CD560, w, a, b, d, 0);
    if (w->m34->m20 & 2) {
        int k = (w->m48 & 0x800) ? 7 : 4;
 faceMouthDraw(lbl_804CD560, w, a, b, d, k, 0);
    }
    if (w->m34->m20 & 1) {
        faceEyeDraw(lbl_804CD560, w, a, b, d, 0, 0, 0);
        faceEyeDraw(lbl_804CD560, w, a, b, d, 1, 0, 0);
    }
}
