#include "game/names.h"
/* Dictionary menu: relation chart draw and teardown */
#include "game/rN_8025EEF0/dict.h"
#include "game/rN_8025EEF0/prim2d.h"

#pragma use_lmw_stmw on

extern "C" {

void transformApply2D(f32 x, f32 y, f32 z, f32 a, f32 b, f32 sx, f32 sy, f32 c);
void tiledFrameDraw(void);
void relationChartPersonBoxDraw(void* e, int a);
void relationChartLinkDraw(void* e);
void relationChartGroupFrameDraw(void* a, void* b, int c);
void relationChartCornersDraw(void);
void relationChartPersonCardDraw(void);
void relationChartHintLineDraw(void);
void cursorArrowBounceDraw(int x, int y, int a);
void faceTplRelease(void* p);
void faceRelease(void* p);
void glossaryNodesDestroy(void);
void fileEntryReleaseInternal(const char* s);
void pathBuildLanguage(const char* a, const char* b, char* out);
void mapVisualizeHoldDrop(void);
extern int* lbl_804CC00C;


#if TARGET_PC
class DtorObj28 {
public:
    u8 pad[0x28];
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); }
    void dtor(int del) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14, del); }
};
#else
class DtorObj28 {
public:
    u8 pad[0x28];
    virtual void v08(); virtual void v0C(); virtual void v10();
    virtual void dtor(int del);
};
#endif

void procDictionaryDtor(void) {
    char buf[0x84];
    int ofs;
    int ofs2;
    int i2;
    int i;

    u8* save = saveSystemBlockAddress();
    *(s16*)(save + 0x18EE) = lbl_804CC008->m2A;
    *(s16*)(save + 0x18F0) = lbl_804CC008->m2C;
    *(s16*)(save + 0x18EE) = lbl_804CC008->m44;
    *(s16*)(save + 0x18F0) = lbl_804CC008->m46;
    *(s16*)(save + 0x18F6) = lbl_804CC008->m8A;
    *(s16*)(save + 0x18E8) = lbl_804CC004->page;
    DtorObj28* o = (DtorObj28*)lbl_804CC004->m78;
    if (o != 0) {
        o->dtor(1);
    }
    tplRelease(lbl_804CC004);
    tplRelease(lbl_804CC008->m20);
    faceTplRelease(lbl_804CC008->m24);
    i = 0;
    ofs = 0;
    do {
#if TARGET_PC
        if (((void*)fe10_p32(*(u32*)((u8*)lbl_804CC004->lines + ofs))) != 0)
#else
        if (*(void**)((u8*)lbl_804CC004->lines + ofs) != 0)
#endif
        {
#if TARGET_PC
            gameHeapFree(((void*)fe10_p32(*(u32*)((u8*)lbl_804CC004->lines + ofs))));
#else
            gameHeapFree(*(void**)((u8*)lbl_804CC004->lines + ofs));
#endif
#if TARGET_PC
            *(u32*)((u8*)lbl_804CC004->lines + ofs) = fe10_c32((const void*)(0));
#else
            *(void**)((u8*)lbl_804CC004->lines + ofs) = 0;
#endif
#if TARGET_PC
            *(u32*)((u8*)lbl_804CC004->lines + ofs) = fe10_c32((const void*)(0));
#else
            *(void**)((u8*)lbl_804CC004->lines + ofs) = 0;
#endif
        }
        i++;
        ofs += 4;
    } while (i < 0xF);
    FREE_FIELD(lbl_804CC004, lines);
    i2 = 0;
    ofs2 = 0;
    do {
#if TARGET_PC
        if (((void*)fe10_p32(*(u32*)((u8*)lbl_804CC008->lines + ofs2))) != 0)
#else
        if (*(void**)((u8*)lbl_804CC008->lines + ofs2) != 0)
#endif
        {
#if TARGET_PC
            gameHeapFree(((void*)fe10_p32(*(u32*)((u8*)lbl_804CC008->lines + ofs2))));
#else
            gameHeapFree(*(void**)((u8*)lbl_804CC008->lines + ofs2));
#endif
#if TARGET_PC
            *(u32*)((u8*)lbl_804CC008->lines + ofs2) = fe10_c32((const void*)(0));
#else
            *(void**)((u8*)lbl_804CC008->lines + ofs2) = 0;
#endif
#if TARGET_PC
            *(u32*)((u8*)lbl_804CC008->lines + ofs2) = fe10_c32((const void*)(0));
#else
            *(void**)((u8*)lbl_804CC008->lines + ofs2) = 0;
#endif
        }
        i2++;
        ofs2 += 4;
    } while (i2 < 4);
    FREE_FIELD(lbl_804CC008, lines);
    gameHeapFree(lbl_804CC008->m6C);
    lbl_804CC008->m6C = 0;
    gameHeapFree(lbl_804CC008->m70);
    lbl_804CC008->m70 = 0;
    gameHeapFree(lbl_804CC008->m74);
    lbl_804CC008->m74 = 0;
    glossaryNodesDestroy();
    if (lbl_804CC00C != 0) {
        residentFileReleaseRef(lbl_804CC00C);
        lbl_804CC00C = 0;
    }
    fileEntryReleaseInternal(lbl_80372C90 + 0x58);
    pathBuildLanguage(lbl_80372C90 + 0x65, lbl_80372C90 + 0x8A, buf);
    fileEntryReleaseInternal(buf);
    pathBuildLanguage(lbl_80372C90 + 0x8F, lbl_80372C90 + 0x8A, buf);
    fileEntryReleaseInternal(buf);
    fileEntryReleaseInternal(lbl_80372C90 + 0xBC);
    fileEntryReleaseInternal(lbl_80372C90 + 0xDC);
    fileEntryReleaseInternal(lbl_80372C90 + 0xFD);
    if (lbl_804CC004->m74 != 0) {
        faceRelease(lbl_804CC004->m74);
        lbl_804CC004->m74 = 0;
    }
    FREE_FIELD(lbl_804CC004, list);
    gameHeapFree(lbl_804CC000->m34);
    lbl_804CC000->m34 = 0;
    gameHeapFree(lbl_804CC000->m38);
    lbl_804CC000->m38 = 0;
    lbl_804CC000 = 0;
    lbl_804CC004 = 0;
    lbl_804CC008 = 0;
    mapVisualizeHoldDrop();
}

}
