#include "game/names.h"
#include "game/rF_8017F400/types.h"

extern "C" {

#if TARGET_PC
typedef struct TrackOwner {
    u8 pad[0x30];
    FE10_P32(Track) tracks; /* 0x30, new Track[8] */
} TrackOwner;
#else
typedef struct TrackOwner {
    u8 pad[0x30];
    Track* tracks; /* 0x30, new Track[8] */
} TrackOwner;
#endif

extern u32 lbl_804CB700;
extern void* heapAllocMain(u32 size);  /* operator new[] */
extern void heapFreeMainTwin(void* p);    /* operator delete[] */
extern void* fn_8028BE18(void* mem, void* ctor, void* dtor, u32 size, u32 n); /* __construct_new_array */
extern void eventArrowReset(Track* t);   /* Track ctor */
extern void eventArrowUpdate(Track* t);
extern void eventArrowDraw(void* arg);
extern void gCameraRenderCommandAppend(int a, void (*cb)(void*), void* arg);

void eventArrowSetFocus(Track* t, u8 v)
{
    t->unk4 = v;
}

void eventArrowSetColour(Track* t, const GXColor& c)
{
    t->color = c;
}

void eventArrowManagerInit(TrackOwner* o)
{
    o->tracks = (Track*)fn_8028BE18(heapAllocMain(sizeof(Track) * 8 + 0x10), (void*)eventArrowReset, NULL, sizeof(Track), 8);
}

void procEventArrowManagerDtor(TrackOwner* o)
{
    if (o->tracks != NULL) {
        heapFreeMainTwin((u8*)o->tracks - 0x10);
    }
}

void eventArrowManagerUpdate(TrackOwner* o)
{
    int i;
    if (lbl_804CB700 & 0x8001) {
        for (i = 0; i < 8; i++) {
            Track* t = &o->tracks[i];
            t->unk10 = t->unk14 = t->unk18;
        }
    }
    for (i = 0; i < 8; i++) {
        eventArrowUpdate(&o->tracks[i]);
        gCameraRenderCommandAppend(3, eventArrowDraw, &o->tracks[i]);
    }
}

}
