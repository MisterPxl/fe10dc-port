#include "game/names.h"
#include "game/rG_800A3D88/types.h"

// Font setup: creates the secondary fonts and loads the two ruby resources.
extern "C" {
extern void* lbl_803E7260[6];
void tplLoadAndBind(void*, const char*);
void tplRelease(void*);
struct Res {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual char* v6();
    void* p;
};
extern u8 lbl_804CB6E0[8];
extern u8 lbl_804CB6E8[8];
extern Res* lbl_804CB6F0;
extern char* lbl_80382A20[6][2];
int widescreenFlagGet();
void* fn_80079150(int);
void* fontTplEntryClear(void*);
void gameFontLoad(void*, const char*, int, int);
void bufferHolderClear(void*);
#define RA ((Res*)lbl_804CB6E0)
#define RB ((Res*)lbl_804CB6E8)
#define LOAD(o, R) { o = R; if (o->p == NULL) { tplLoadAndBind(&o->p, R->v6()); } }
void fontTplsLoad() {
Res* o;
Res* o2;
void** h;
char** s;
int i;
    h = lbl_803E7260 + 1;
    s = lbl_80382A20[1];
    for (i = 1; i < 6; i++, s += 2) {
        void* m = fn_80079150(0x10);
        if (m != NULL) m = fontTplEntryClear(m);
        *h = m;
        gameFontLoad(*h, s[widescreenFlagGet()], 0x880, 0);
        h++;
    }
    LOAD(o, RA);
    LOAD(o2, RB);
    lbl_804CB6F0 = RA;
}
}
