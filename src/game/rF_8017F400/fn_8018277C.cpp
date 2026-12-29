#include "game/names.h"
#include "game/rF_8017F400/gmap.h"

#pragma auto_inline off

extern "C" {

/* load gmap/curve/<name>.bin into a free curve slot */
void worldMapLoadCurve(GMap* g, const char* name)
{
    char path[0x80];
    GMapCurve* c = g->curves;
    for (int i = 0; i < 8; i++, c++) {
        if (!(c->flags & 1)) {
            c->pos = 0;
            c->unk2 = 0;
            c->flags = 1;
            c->unk6 = 0;
            c->unk8 = 0xAA;
            c->unkA = 100;
            fn_80290DDC(path, lbl_8036BA4C + 0x7B /* "gmap/curve/%s.bin" */, name);
            c->data = (GMapCurveData*)fileLoadByName(path, 0);
#if TARGET_PC
            {   /* host: the curve file is big-endian (count/width/kind ints at 0x1C, then count
                   keys of 6 floats at 0x30); convert once to native, marked in the unused
                   word at 0 (zero on disc) because the resource may be shared */
                u8* b = (u8*)(GMapCurveData*)c->data;
                if (*(u32*)b != 0x4E415456u) {
                    u32 n = fe10_ld32(b + 0x20);
                    u32 off;
                    for (off = 0x1C; off < 0x2C; off += 4) *(u32*)(b + off) = fe10_ld32(b + off);
                    for (off = 0x30; off < 0x30 + n * 0x18; off += 4) *(u32*)(b + off) = fe10_ld32(b + off);
                    *(u32*)b = 0x4E415456u;   /* 'NATV' */
                }
            }
#endif
            c->data->points = (u8*)c->data + 0x30;
            return;
        }
    }
}

static inline GMapCurve* GMap_FindCurve(GMap* g, const char* name)
{
    GMapCurve* c = g->curves;
    for (int i = 0; i < 8; i++, c++) {
        if ((c->flags & 1) && fn_80291188(name, c->data->name) == 0) {
            return c;
        }
    }
    return NULL;
}

void worldMapCurveStartDraw(GMap* g, const char* name)
{
    GMapCurve* c = GMap_FindCurve(g, name);
    c->flags |= 2;
    c->pos = 1;
    c->unk8 = 0xAA;
}

void worldMapCurveShowInstant(GMap* g, const char* name)
{
    GMapCurve* c = GMap_FindCurve(g, name);
    c->flags |= 2;
    c->pos = 0;
    c->unk6 = c->data->count;
    c->unk8 = 0xAA;
}

void worldMapCurveReset(GMap* g, const char* name)
{
    GMapCurve* c = GMap_FindCurve(g, name);
    c->flags &= ~2;
    c->pos = 0;
    c->unk6 = 0;
}

void worldMapCurveSetVisible(GMap* g, const char* name, BOOL on)
{
    GMapCurve* c = GMap_FindCurve(g, name);
    if (on) {
        c->flags |= 2;
    } else {
        c->flags &= ~2;
    }
}

void worldMapCurveSetDark(GMap* g, const char* name, BOOL on)
{
    GMapCurve* c = GMap_FindCurve(g, name);
    if (on) {
        c->flags |= 4;
    } else {
        c->flags &= ~4;
    }
}

}
