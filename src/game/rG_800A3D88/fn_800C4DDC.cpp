#include "game/names.h"
/* Face portrait: draws the frame, then the mouth and both eyes when the
   portrait resource has them (names guessed). */
#include "game/rG_800A3D88/types.h"

extern "C" {
#if TARGET_PC   /* face data record: big-endian file data */
struct FR { u8 p[0x20]; FE10_BE16 m20; };
#else
struct FR { u8 p[0x20]; u16 m20; };
#endif
#if TARGET_PC
struct Face {
    u8 p[0x30];
    FE10_P32(void) m30;
    FE10_P32(FR) m34;
    u8 p38[0x10];
    u32 m48;
};
#else
struct Face {
    u8 p[0x30];
    void* m30;
    FR* m34;
    u8 p38[0x10];
    u32 m48;
};
#endif
void faceImageDraw(Face* f, int x, int y, int a, int flag, f32 z);
void faceMouthDraw(Face* f, int x, int y, int a, int k, int flag, f32 z);
void faceEyeDraw(f32 z, Face* f, int x, int y, int a, int which, int k, int flag);

void faceDrawWithMouthAndEyes(int x, int y, int a, Face* f) {
    faceImageDraw(f, x, y, a, 0, 0.0f);
    if (f->m34->m20 & 2) {
        faceMouthDraw(f, x, y, a, (f->m48 & 0x800) ? 7 : 4, 0, 0.0f);
    }
    if (f->m34->m20 & 1) {
        faceEyeDraw(0.0f, f, x, y, a, 0, 0, 0);
        faceEyeDraw(0.0f, f, x, y, a, 1, 0, 0);
    }
}
}
