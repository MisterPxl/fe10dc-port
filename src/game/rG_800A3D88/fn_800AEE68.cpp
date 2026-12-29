#include "game/names.h"
#include "game/rG_800A3D88/types.h"

#pragma auto_inline off

extern "C" {

extern char lbl_803656F8[];
extern const f32 lbl_804CD3B0;
extern const f32 lbl_804CD3B8;

struct Vec {
    f32 x, y, z;
};

#if TARGET_PC
struct NameRec {
    u8 pad[4];
    FE10_P32(const char) name;
};
#else
struct NameRec {
    u8 pad[4];
    const char* name;
};
#endif

int battleSkyIndexByName(const char*);
NameRec* battleSkyAt(int);
void fn_80290DDC(char*, const char*, ...);
u32 fileTableFlagsOfName(char*);
void filePreloadByName(char*, s32);
struct Cam { u8 pad[0xD4]; f32 d4; u8 pad2[4]; f32 dc; };
Cam* gCameraGetActive();
void fn_8031292C(void*, f32, f32, f32);
void fn_803128AC(void*, f32, f32, f32);
void fn_80312378(void*, void*, void*);
void fn_80312344(void*, void*);
void gAnimClockAdvance(void*);
void gActorPoseUpdate(void*);
void gModelQueueLayers(void*);
void gModelCaptureMaterialsQueue(void*);
int gActorFindBoneByName(void*, const char*);
Vec gActorBoneWorldPosition(void*, int);
void procBParticleGroundFxStep(void*);
void gfxSetAlphaUpdateThunk(int);
void effectFileEntryRelease(void*, void*);
void gameHeapFree(void*);
int gAnimChainPrevEventTime(void*, int, int);
int gAnimChainNextEventTime(void*, int, int);

struct Sub40 {
    u8 pad[0x30];
    u8 m30;
    u8 pad31[3];
    Vec m34;
};

#if TARGET_PC
struct PicP {
    u8 pad[0x30];
    u8 m30;
    u8 pad31[3];
    f32 m34;
    FE10_P32(void) m38;
    FE10_P32(u8) m3c;
    FE10_P32(Sub40) m40;
    FE10_P32(void) m44;
};
#else
struct PicP {
    u8 pad[0x30];
    u8 m30;
    u8 pad31[3];
    f32 m34;
    void* m38;
    u8* m3c;
    Sub40* m40;
    void* m44;
};
#endif

void battleSkySunFaceLight(PicP*);

BOOL battleSkyPreloadByKey(void* p, const char* name) {
    char buf[0x40];
    if (name == NULL) {
        return 0;
    }
    NameRec* r = battleSkyAt(battleSkyIndexByName(name));
    if (r->name == NULL) {
        return 0;
    }
#if TARGET_PC
    fn_80290DDC(buf, lbl_803656F8 + 0x35, (const char*)(r->name), (const char*)(r->name));
#else
    fn_80290DDC(buf, lbl_803656F8 + 0x35, r->name, r->name);
#endif
    if (fileTableFlagsOfName(buf) == 0x40000) {
        return 0;
    }
    filePreloadByName(buf, 0x2040);
    return 1;
}

static inline int FindNode(u8* m) {
    if (m != NULL) {
        int i = gActorFindBoneByName(m, lbl_803656F8 + 0x31);
        if (i >= 0) {
            return i;
        }
    }
    return -1;
}

static inline void SetPos(Sub40* o, Vec v) {
    o->m34 = v;
}

void battleSkyUpdate(PicP* p) {
    f32 m3[12], m2[12], m1[12];
    if (p->m3c != NULL && p->m30 != 0) {
        Cam* c = gCameraGetActive();
        fn_8031292C(m2, p->m34, p->m34, p->m34);
        fn_803128AC(m3, c->d4, lbl_804CD3B0, c->dc);
        fn_80312378(m3, m2, m1);
        fn_80312344(m1, p->m3c + 0x10);
        gAnimClockAdvance(p->m3c);
        gActorPoseUpdate(p->m3c);
        gModelQueueLayers(p->m3c);
        gModelCaptureMaterialsQueue(p->m3c);
        battleSkySunFaceLight(p);
        int i = FindNode(p->m3c);
        if (i >= 0) {
            Vec v = gActorBoneWorldPosition(p->m3c, i);
            if (p->m40 != NULL) {
                SetPos(p->m40, v);
                p->m40->m30 = 1;
            }
        }
    }
}

#if TARGET_PC
struct Anim2 {
    u8 pad[0x30];
    FE10_P32(void) m30;
    FE10_P32(void) m34;
    FE10_P32(void) m38;
    f32 m3c_unused;
    f32 m40, m44, m48, m4c;
    u16 m50, m52, m54;
    s16 m56;
    FE10_P32(void*) m58;
};
#else
struct Anim2 {
    u8 pad[0x30];
    void* m30;
    void* m34;
    void* m38;
    f32 m3c_unused;
    f32 m40, m44, m48, m4c;
    u16 m50, m52, m54;
    s16 m56;
    void** m58;
};
#endif

void procBParticleInit(Anim2* a) {
    a->m30 = NULL;
    a->m34 = NULL;
    a->m40 = lbl_804CD3B8;
    a->m44 = lbl_804CD3B8;
    a->m48 = lbl_804CD3B8;
    a->m50 = 0;
    a->m52 = 0;
    a->m4c = lbl_804CD3B8;
    a->m56 = -1;
    a->m58 = NULL;
}

void procBParticleEnd(Anim2* a) {
    if (a->m58 != NULL) {
        int i = 0;
        int off = 0;
#if TARGET_PC   /* m58 points at two 32-bit slots */
        u32* t = (u32*)(void*)a->m58;
        for (; i < a->m54; off += 0xA4, i++) {
            effectFileEntryRelease(a->m38, (u8*)fe10_p32(t[0]) + off + 8);
        }
        gameHeapFree(fe10_p32(t[0]));
        t[0] = 0;
        gameHeapFree(fe10_p32(t[1]));
        t[1] = 0;
        gameHeapFree(t);
        a->m58 = NULL;
#else
        for (; i < a->m54; off += 0xA4, i++) {
            effectFileEntryRelease(a->m38, (u8*)a->m58[0] + off + 8);
        }
        void** t = a->m58;
        if (t != NULL) {
            if (t != NULL) {
                gameHeapFree(t[0]);
                t[0] = NULL;
                gameHeapFree(t[1]);
                t[1] = NULL;
                gameHeapFree(t);
            }
            a->m58 = NULL;
        }
#endif
        a->m38 = NULL;
    }
}

void procBParticleUpdate(void* p) {
    procBParticleGroundFxStep(p);
}

struct Flag8 {
    u8 pad[8];
    u16 f;
};

void fxAlphaUpdateOnIfFlag2000(void* a, Flag8* b) {
    if (b->f & 0x2000) {
        gfxSetAlphaUpdateThunk(1);
    }
}

void fxAlphaUpdateOffIfFlag2000(void* a, Flag8* b) {
    if (b->f & 0x2000) {
        gfxSetAlphaUpdateThunk(0);
    }
}

struct Mdl {
    u32 flags;
    u8 pad[0x54];
    f32 m58;
};

#if TARGET_PC
struct Chr {
    u8 pad[0x30];
    FE10_P32(Mdl) m;
};
#else
struct Chr {
    u8 pad[0x30];
    Mdl* m;
};
#endif

void fxEntitySetFlag8(Chr* c, int on) {
    Mdl* m = c->m;
    if (m != NULL) {
        if (on) {
            m->flags |= 8;
            return;
        }
        m->flags &= ~8;
    }
}

BOOL fxActorAnimNearEnd(Chr* c) {
    Mdl* m = c->m;
    if (m == NULL) {
        return 0;
    }
    if (!(m->flags & 8)) {
        return 0;
    }
    int f = m->m58;
    int a = gAnimChainPrevEventTime(m, f, 3);
    int b = gAnimChainNextEventTime(c->m, f, 4);
    if (a < 0) {
        return 0;
    }
    return b >= 0;
}

} // extern "C"
