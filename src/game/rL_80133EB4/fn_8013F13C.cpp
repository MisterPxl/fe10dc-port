#include "game/names.h"
/* Assorted callbacks: scroll fade, unit path buffer, marking effects, phase banner start, block switches. */
#include "game/rL_80133EB4/map3d.h"
#pragma auto_inline off
#pragma use_lmw_stmw on

extern "C" {

extern u8 lbl_803CAB38[];
extern u8 lbl_803698F0[];
extern void* lbl_804CB868;
extern void* lbl_804CB86C;
extern char lbl_80369B30[];

extern f32 easeValue(f32, f32, f32, f32, int);
extern void sceneCallbackRegister(int, int, void*, void*);
extern void mapMoveRangeOverlayDraw(void*);
extern void copyWords(void*, void*, int);
extern void mapTileQuadDraw(int, int, void*, f32);
extern int gameDataChapterNotMainStory(void*);
extern void* effectNodeCreateByNameFlagged(void*, void*);
extern Mesh* sceneryNthEntryByFlags(MapModel*, int, u32, u32);
extern void sceneryEntrySetLampLevel(Mesh*, int, int);
extern void sceneryEntrySoundVolumeSet(MapEntry18*, f32);

struct FadeP { u8 pad0[0x30]; int t; f32 v; };

void moveLimitViewTick(FadeP* p) {
    p->t++;
    if (p->t <= 8) p->v = easeValue(0.0f, 1.0f, p->t, 8.0f, 6);
    sceneCallbackRegister(3, 0x91, mapMoveRangeOverlayDraw, p);
}

void mapTileQuadDrawUniform(
#if TARGET_PC
int a, int b, fe10_rgba srcv
#else
int a, int b, void* src
#endif
) {
#if TARGET_PC
    void* src = &srcv;
#endif
    u32 buf[4];
    int i;
    for (i = 0; i < 4; i++) copyWords(&buf[i], src, 4);
    mapTileQuadDraw((s8)a, (s8)b, buf, 1.0f);
}

void cursorPathToDirections(s8* p, u8* out) {
    int i;
    for (i = 0; i < p[0x100]; i++) {
        s8 dx = (p + i)[1] - p[i];
        s8 dy = (p + i)[0x41] - (p + i)[0x40];
        if (dx < 0) {
            *out++ = 1;
        } else if (dx > 0) {
            *out++ = 2;
        } else if (dy < 0) {
            *out++ = 8;
        } else if (dy > 0) {
            *out++ = 4;
        }
    }
    *out = 0x40;
}

void markingEffectsCreate(void* parent) {
    if (gameDataChapterNotMainStory(lbl_803CAB38)) {
        lbl_804CB868 = effectNodeCreateByNameFlagged(lbl_803698F0, parent);
        lbl_804CB86C = effectNodeCreateByNameFlagged(lbl_803698F0 + 0xD, parent);
#if TARGET_PC
        *(u32*)(((u8*)fe10_p32(*(u32*)((u8*)lbl_804CB868 + 0x30))) + 0x18) |= 100;
#else
        *(u32*)(*(u8**)((u8*)lbl_804CB868 + 0x30) + 0x18) |= 100;
#endif
#if TARGET_PC
        *(u32*)(((u8*)fe10_p32(*(u32*)((u8*)lbl_804CB86C + 0x30))) + 0x18) |= 100;
#else
        *(u32*)(*(u8**)((u8*)lbl_804CB86C + 0x30) + 0x18) |= 100;
#endif
    }
}

static inline MapEntry18* FindEntry(MapModel* mm, Mesh* key) {
    u8* e;
    int i;
    if (key) {
        e = (u8*)mm->lights;
        for (i = 0; i < 16; i++) {
#if TARGET_PC
            if (((Mesh*)fe10_p32(*(u32*)(e + 0x14))) == key) return &mm->lights[i];
#else
            if (*(Mesh**)(e + 0x14) == key) return &mm->lights[i];
#endif
            e += 0x18;
        }
    }
    return 0;
}

#pragma use_lmw_stmw off
} /* extern "C" */
