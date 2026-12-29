#include "game/names.h"
/* Dictionary menu: description text */
#include "game/rN_8025EEF0/dict.h"
#include "game/rN_8025EEF0/prim2d.h"

extern "C" {

f32 easeValue(f32 a, f32 b, f32 c, f32 d, int e);
void gfxDepthAddInState(f32 v);
void gfxSelectScreenMatrix(void);
void glossaryTextSplitLines(const char* s);
void drawStateTextRecordInit(void);
void gfxSetQuadPos(f32 x, f32 y);
void gfxSetColour(int r, int g, int b, int a);
void gfxAppendText(const char* s);

void glossaryEntryTextDraw(int x, int y) {
        int i;
    u8* m;
    DictState* pg;
    int off;
    int yy;
    u8 alpha;
    int msg;

    msg = (int)easeValue(0.0f, 255.0f, 12 - *(s8*)((u8*)lbl_804CC004 + 0x70), 12.0f, 0);
    pg = DICT_PAGE(lbl_804CC004, lbl_804CC004->page);
    gfxDepthAddInState(-1.0f);
    alpha = (u8)msg < 0x5A ? 0 : (u8)msg;
    switch (lbl_804CC004->mode) {
    case 0:
        msg = 0;
        break;
    case 1:
        switch (lbl_804CC004->page) {
        case 0:
#if TARGET_PC   /* dictionary.bin entry: big-endian message pointer at +8 */
            msg = (int)fe10_ld32((u8*)(void*)lbl_804CC004->list[pg->cur] + 8);
#else
            msg = *(int*)((u8*)lbl_804CC004->list[pg->cur] + 8);
#endif
            break;
        case 1:
#if TARGET_PC   /* dictionary.bin entry: big-endian message pointer at +8 */
            msg = (int)fe10_ld32((u8*)(void*)lbl_804CC004->list[pg->cur] + 8);
#else
            msg = *(int*)((u8*)lbl_804CC004->list[pg->cur] + 8);
#endif
            break;
        }
        break;
    }
    if (msg != 0) {
        gfxSelectScreenMatrix();
#if TARGET_PC
        glossaryTextSplitLines(messageTextResolve((const char*)fe10_i2p(msg)));
#else
        glossaryTextSplitLines(messageTextResolve((const char*)msg));
#endif
        gfxSelectScreenMatrix();
        yy = y + 0x28; i = 0; off = 0;
        for (; i < lbl_804CC004->nlines; off += 4, yy += 0x1C, i++) {
#if TARGET_PC
            if (((char*)fe10_p32(*(u32*)((u8*)lbl_804CC004->lines + off))) != 0)
#else
            if (*(char**)((u8*)lbl_804CC004->lines + off) != 0)
#endif
            {
                gfxDrawBegin(5);
                drawStateTextRecordInit();
                gfxSetQuadPos(x + 0xE, yy);
                gfxSetColour(0xE4, 0xC3, 0xA0, alpha);
#if TARGET_PC
                gfxAppendText(((char*)fe10_p32(*(u32*)((u8*)lbl_804CC004->lines + off))));
#else
                gfxAppendText(*(char**)((u8*)lbl_804CC004->lines + off));
#endif
                gfxDrawEnd();
            }
        }
    }
    if (lbl_804CC004->page == 0 && (m = (u8*)lbl_804CC004->m74) != 0) {
        f32 fx = x + 0xB5;
        f32 fy = y + 0x146;
        *(f32*)(m + 0x38) = fx;
        *(f32*)(m + 0x3C) = fy;
        if (lbl_804CC004->nlines < 7) {
            *((u8*)lbl_804CC004->m74 + 0x42) = alpha;
        } else {
            *((u8*)lbl_804CC004->m74 + 0x42) = 0;
        }
    }
    if (lbl_804CC004->m7C != 0) {
        *((u8*)lbl_804CC004->m7C + 0x64) = alpha;
    }
    gfxDepthAddInState(1.0f);
}

}
