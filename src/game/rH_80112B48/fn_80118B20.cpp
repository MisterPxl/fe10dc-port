#include "game/names.h"
/* Map-position helpers and PersonData-style getters, 80118B20..80118F00. */
#include "game/rH_80112B48/types.h"
#pragma auto_inline off

extern "C" {

extern char* messageTextResolve(void*);
extern char* portraitNameForKey(void*);
#if TARGET_PC
extern FE10_PROTO void * residentSymbolFind(void*);
extern FE10_PROTO void mapTriangleAtPoint(void*, Vec*, Vec*, ptr32<const void>, ptr32<const void>, f32, f32);
#else
extern int residentSymbolFind(void*);
extern void mapTriangleAtPoint(void*, Vec*, Vec*, void*, void*, f32, f32);
#endif
extern void fn_8031356C(Vec*, Vec*, Vec*);
extern void matrixRotationBetweenVectors(Vec*, Vec*, Vec*);
extern f32 mapHeightAt(void*, f32, f32);
extern void* memset(void*, int, u32);
extern f32 lbl_804CDCB8;
extern f32 lbl_804CDCC0;

Vec* mapNormalAtPoint(void* o, Vec* ret, void* x, void* y, f32 fx, f32 fy) {
    Vec a;
    Vec b;
    Vec c;
    Vec k;
    mapTriangleAtPoint(o, &a, &b, x, y, fx, fy);
    fn_8031356C(&a, &b, &c);
    k.x = lbl_804CDCB8;
    k.y = lbl_804CDCB8;
    k.z = lbl_804CDCC0;
    matrixRotationBetweenVectors(&k, &c, ret);
    return ret;
}

Vec mapCellCentrePoint(void* o, s8 x, s8 y) {
    Vec v;
    v.x = 0.5f + (f32)x;
    v.y = 0.5f + (f32)y;
    v.z = mapHeightAt(o, (f32)x, (f32)y);
    return v;
}

#if TARGET_PC
struct Info {
    FE10_P32(char) name;
    FE10_P32(void) unk4;
    FE10_P32(void) unk8;
    FE10_P32(void) unkC;
    FE10_P32(void) unk10;
};
#else
struct Info {
    char* name;
    void* unk4;
    void* unk8;
    void* unkC;
    void* unk10;
};
#endif

char* personDisplayName(Info* p) {
    if (p->unk4) {
        return messageTextResolve(p->unk4);
    }
    if (residentSymbolFind(p->unk10)) {
        return portraitNameForKey(p->unk10);
    }
    return p->name;
}

char* personRecordTextByField(Info* p) {
    if (p->unk8) {
        return messageTextResolve(p->unk8);
    }
    if (p->unk4) {
        return messageTextResolve(p->unk4);
    }
    if (residentSymbolFind(p->unk10)) {
        return portraitNameForKey(p->unk10);
    }
    return p->name;
}

char* personDescriptionText(Info* p) {
    return messageTextResolve(p->unkC);
}

#if TARGET_PC
struct Slot {
    FE10_P32(u8) item;
    u8 uses;
    u8 flags;
};
#else
struct Slot {
    u8* item;
    u8 uses;
    u8 flags;
};
#endif

static inline void SlotInit(Slot* s, u8* item, u8 uses, u8 flags) {
    s->item = item;
    s->uses = uses;
    s->flags = flags;
    if (item) {
        s->flags |= (item[0x20] == 0);
    }
}

struct JobA {
    u8 pad0[0x22];
    u8 a[8];
    u8 b[8];
    u8 pad32[0x4C - 0x32];
    Slot slots[18];
    u8 padDC[0xFC - 0xDC];
};

u8* personRecordNameStringPtr(Info* p) {
    return (u8*)p->name + 4;
}

char* recordDisplayName(Info* p) {
    if (residentSymbolFind(p->unk4)) {
        return messageTextResolve(p->unk4);
    }
    return p->name;
}

}
