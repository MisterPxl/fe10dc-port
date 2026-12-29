#include "game/names.h"
#include "game/rG_800A3D88/types.h"

// Talk/portrait windows: lbl_803E50D0 holds up to 8 face objects.

#pragma auto_inline off

extern "C" {

extern char lbl_80365E0C[];
extern u8 lbl_80382898[];
extern void* lbl_803E50D0[8];
extern const f32 lbl_804CD564;
extern const f32 lbl_804CD588;

int widescreenFlagGet();
void tplLoadAndBindFlags(void*, const char*, int);
void tplRelease(void*);
void facePreloadForId(void*, int);
void faceFileIsReadyForId(void*);
void* sheetCacheAcquire(void*, void*);
void sheetCacheRelease(void*);
void faceImageDraw(void*, int, int, int, int, f32);
#if TARGET_PC
FE10_PROTO void* faceCreateInSlot(int, void*, ptr32<const void>, ptr32<const void>, ptr32<const void>, int, int);
#else
void* faceCreateInSlot(int, void*, void*, void*, void*, int, int);
#endif
void portraitEyeStep(void*, int, int);
void procScriptGotoState(void*, int);
void nodeUnblock(void*);
u32 randStir();
f32 easeValue(int, f32, f32, f32, f32);
void* procChildSpawnByPriority(void*, void*);
void nodeDestroy(void*);
void nodeSetDestroyHook(void*, void (*)(void*));

void faceTplLoadForAspect(void* p) {
    int w = widescreenFlagGet();
    const char* b = lbl_80365E0C;
    const char* s = b + 0x62;
    if (w != 0) {
        s = b + 0x4B;
    }
    tplLoadAndBindFlags(p, s, 0x80);
}

void faceTplRelease(void* p) {
    tplRelease(p);
}

#if TARGET_PC
struct FaceRes {   /* face data record (resource file: big-endian, relocated) */
    FE10_BP32(void) m0;
    u8 pad4[0x25 - 4];
    u8 m25;
};
#else
struct FaceRes {
    void* m0;
    u8 pad4[0x25 - 4];
    u8 m25;
};
#endif

#if TARGET_PC
struct Face {
    u8 pad[0x30];
    FE10_P32(void) m30;
    FE10_P32(FaceRes) m34;
    f32 x;
    f32 y;
    u8 m40;
    u8 pad41;
    u8 m42;
    u8 m43;
    u8 pad44[4];
    u32 flags;
    FE10_P32(struct FaceAnim) m4c;
    FE10_P32(struct FaceAnim) m50;
    u8 pad54[0x60 - 0x54];
    int m60;
    u8 pad64[4];
    FE10_P32(void) m68;
};
#else
struct Face {
    u8 pad[0x30];
    void* m30;
    FaceRes* m34;
    f32 x;
    f32 y;
    u8 m40;
    u8 pad41;
    u8 m42;
    u8 m43;
    u8 pad44[4];
    u32 flags;
    struct FaceAnim* m4c;
    struct FaceAnim* m50;
    u8 pad54[0x60 - 0x54];
    int m60;
    u8 pad64[4];
    void* m68;
};
#endif

void faceProcPreload(Face* f) {
    facePreloadForId(f->m34->m0, 0);
}

void faceProcIsLoaded(Face* f) {
    faceFileIsReadyForId(f->m34->m0);
}

void faceProcSheetAcquire(Face* f) {
    f->m30 = sheetCacheAcquire(f->m34->m0, f->m34);
}

void faceProcUpdate(Face* f) {
    f32 s = f->m34->m25 / lbl_804CD588;
    u32 fl = f->flags;
    if (fl & 0x80) {
        s += f->m40;
    }
    if (fl & 0x20000) {
        s -= lbl_804CD564;
    }
    if (fl & 0x40000) {
        s += lbl_804CD564;
    }
    faceImageDraw(f, (int)f->x, (int)f->y, f->m42, 1, s);
}

void faceProcEnd(Face* f) {
    void* r = f->m34->m0;
    if (f->m30 != NULL) {
        sheetCacheRelease(r);
        f->m30 = NULL;
    }
    lbl_803E50D0[f->m40] = NULL;
}

#if TARGET_PC
struct FaceAnim {
    u8 pad[0x18];
    FE10_P32(void) m18;
    u8 pad1c[0x30 - 0x1C];
    FE10_P32(void) m30;
    s16 m34, m36;
    int m38;
    s16 m3c;
    u8 pad3e[2];
    s16 m40;
};
#else
struct FaceAnim {
    u8 pad[0x18];
    void* m18;
    u8 pad1c[0x30 - 0x1C];
    void* m30;
    s16 m34, m36;
    int m38;
    s16 m3c;
    u8 pad3e[2];
    s16 m40;
};
#endif

void faceMouthSetMode(Face* f, u32 m) {
    FaceAnim* a = f->m4c;
    if (a != NULL) {
        f->flags &= ~0x38;
        if (a->m36 != -1) {
            a->m36 = 1;
        }
        f->flags |= m;
    }
}

void faceMouthClose(Face* f) {
    FaceAnim* a = f->m4c;
    if (a != NULL) {
        f->flags &= ~0x38;
        a->m36 = 1;
    }
}

void portraitMouthInit(FaceAnim* a) {
    void* x = a->m18;
    a->m36 = 1;
    a->m30 = x;
    a->m34 = 1;
}

void portraitSetBlinkParam(Face* f, s16 x, s16 y) {
    FaceAnim* a = f->m50;
    if (a != NULL) {
        if (x > 0) {
            a->m34 = x;
        }
        if (y > 0) {
            a->m36 = y;
        }
    }
}

void faceEyeCtrlRestWait(FaceAnim* a) {
    portraitEyeStep(a, 0, 0);
    portraitEyeStep(a, 1, 0);
    if (a->m36 != 1) {
        procScriptGotoState(a, (u8)a->m36);
        return;
    }
    if (--a->m38 < 0) {
        int r = randStir() >> 16;
        switch (a->m34) {
        case 3:
            r = (r >> 7) + 0x12C;
            break;
        case 1:
            r = (r >> 7) + 0x3C;
            break;
        case 2:
            r = (r >> 10) + 1;
            break;
        case 4:
            r = 1;
            break;
        case 5:
            r = 0x7FFFFFFF;
            break;
        default:
            r = 1;
            break;
        }
        a->m38 = r;
        a->m36 = 2;
        procScriptGotoState(a, 2);
    }
}

#define STEP_HEAD(a, m0, m1, want, onMismatch)  \
    portraitEyeStep(a, 0, m0);                      \
    portraitEyeStep(a, 1, m1);                      \
    if (a->m36 != want) {                       \
        procScriptGotoState(a, (u8)a->m36);             \
    }

void faceEyeCtrlState2Enter(FaceAnim* a) {
    portraitEyeStep(a, 0, 2);
    portraitEyeStep(a, 1, 2);
    if (a->m36 != 2) {
        procScriptGotoState(a, (u8)a->m36);
    } else if (a->m3c == 2 && a->m40 == 2) {
        nodeUnblock(a);
    }
}

void faceEyeCtrlState2Hold(FaceAnim* a) {
    portraitEyeStep(a, 0, 0);
    portraitEyeStep(a, 1, 0);
    if (a->m36 != 2) {
        procScriptGotoState(a, (u8)a->m36);
    } else if (a->m3c == 0 && a->m40 == 0) {
        a->m36 = 1;
        procScriptGotoState(a, 1);
    }
}

void faceEyeCtrlState3Hold(FaceAnim* a) {
    portraitEyeStep(a, 0, 2);
    portraitEyeStep(a, 1, 2);
    if (a->m36 != 3) {
        procScriptGotoState(a, (u8)a->m36);
    }
}

void faceEyeCtrlState4Hold(FaceAnim* a) {
    portraitEyeStep(a, 0, 1);
    portraitEyeStep(a, 1, 1);
    if (a->m36 != 4) {
        procScriptGotoState(a, (u8)a->m36);
    }
}

void faceEyeCtrlState5Hold(FaceAnim* a) {
    portraitEyeStep(a, 0, 0);
    portraitEyeStep(a, 1, 0);
    if (a->m36 != 5) {
        procScriptGotoState(a, (u8)a->m36);
    }
}

void faceEyeCtrlState6Enter(FaceAnim* a) {
    portraitEyeStep(a, 0, 2);
    portraitEyeStep(a, 1, 0);
    if (a->m36 != 6) {
        procScriptGotoState(a, (u8)a->m36);
    } else if (a->m3c == 2 && a->m40 == 0) {
        nodeUnblock(a);
    }
}

void faceEyeCtrlState6Hold(FaceAnim* a) {
    portraitEyeStep(a, 0, 0);
    portraitEyeStep(a, 1, 0);
    if (a->m36 != 6) {
        procScriptGotoState(a, (u8)a->m36);
    } else if (a->m3c == 0 && a->m40 == 0) {
        a->m36 = 1;
        procScriptGotoState(a, 1);
    }
}

void faceEyeCtrlState7Enter(FaceAnim* a) {
    portraitEyeStep(a, 0, 0);
    portraitEyeStep(a, 1, 2);
    if (a->m36 != 7) {
        procScriptGotoState(a, (u8)a->m36);
    } else if (a->m3c == 0 && a->m40 == 2) {
        nodeUnblock(a);
    }
}

void faceEyeCtrlState7Hold(FaceAnim* a) {
    portraitEyeStep(a, 0, 0);
    portraitEyeStep(a, 1, 0);
    if (a->m36 != 7) {
        procScriptGotoState(a, (u8)a->m36);
    } else if (a->m3c == 0 && a->m40 == 0) {
        a->m36 = 1;
        procScriptGotoState(a, 1);
    }
}

#if TARGET_PC
struct AlphaP {
    u8 pad[0x28];
    s16 m28;
    u8 pad2a[6];
    FE10_P32(Face) face;
    int t, n, from, to;
};
#else
struct AlphaP {
    u8 pad[0x28];
    s16 m28;
    u8 pad2a[6];
    Face* face;
    int t, n, from, to;
};
#endif

void faceOpacityEaseUpdate(AlphaP* p) {
    Face* f;
    p->t = p->t + 1;
    int v = easeValue(0, p->from, p->to, p->t, p->n);
    f = p->face;
    f->m42 = v;
}

void faceFadeIn(Face* f, void* parent) {
    AlphaP* p = (AlphaP*)procChildSpawnByPriority(lbl_80382898, parent);
    p->face = f;
    p->t = 0;
    p->n = 8;
    p->m28 = 8;
    p->from = 0;
    p->to = 0xFF;
}

void faceFadeOut(Face* f, void* parent) {
    AlphaP* p = (AlphaP*)procChildSpawnByPriority(lbl_80382898, parent);
    p->face = f;
    p->t = 0;
    p->n = 8;
    p->m28 = 8;
    p->from = f->m42;
    p->to = 0;
}

#if TARGET_PC   /* Wii layout: 32-bit slot */
struct Slot40 { u8 pad[0x40]; u8 id; };
struct Holder30 {
    u8 pad[0x30];
    FE10_P32(Slot40) s;
};
#else
struct Holder30 {
    u8 pad[0x30];
    struct { u8 pad[0x40]; u8 id; }* s;
};
#endif

void faceDelayDeleteRelease(Holder30* h) {
    if (h->s != NULL) {
        void** p = &lbl_803E50D0[h->s->id];
        if (*p != NULL) {
            nodeDestroy(*p);
        }
        *p = NULL;
    }
}

void faceFadeOutAndRelease(Face* f, void* parent) {
    AlphaP* p = (AlphaP*)procChildSpawnByPriority(lbl_80382898, parent);
    p->face = f;
    p->t = 0;
    p->n = 8;
    p->m28 = 8;
    p->from = f->m42;
    p->to = 0;
    nodeSetDestroyHook(p, (void (*)(void*))faceDelayDeleteRelease);
}

void faceFadeInInit(Face* f) {
    Face* o = (Face*)lbl_803E50D0[f->m60];
    if (o != NULL) {
        f->m68 = NULL;
        o->m42 = 0;
    }
}

} // extern "C"
