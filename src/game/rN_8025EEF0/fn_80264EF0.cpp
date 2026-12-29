#include "game/names.h"
/* Dictionary menu: name caption */
#include "game/rN_8025EEF0/dict.h"
#include "game/rN_8025EEF0/calls.h"

#pragma use_lmw_stmw on

extern "C" {

void gfxDepthAddInState(f32 v);
void gfxSelectScreenMatrix(void);
void* residentSymbolFind(const char* s);
const char* personDisplayName(void* p);
int textWidthEscaped(const char* s, int a, f32 v);
void textDrawPulsedAt(int a, const char* s, f32 x, f32 y);

void glossaryEntryNameDraw(int x, int y) {
    DictState* pg;
    const char* text;
    const char* msg;
#if TARGET_PC   /* left unset for other modes: clang puts a trap on that path */
    msg = 0;
#endif
    pg = DICT_PAGE(lbl_804CC004, lbl_804CC004->page);
    gfxDepthAddInState(-3.0f);
    switch (lbl_804CC004->mode) {
    case 0:
        msg = 0;
        break;
    case 1:
        switch (lbl_804CC004->page) {
        case 0: {
#if TARGET_PC   /* entries of dictionary.bin: big-endian name pointer at +0 */
            void* u = residentSymbolFind(((const char*)fe10_p32(fe10_ld32((const void*)lbl_804CC004->list[pg->cur]))));
#else
            void* u = residentSymbolFind(*(const char**)lbl_804CC004->list[pg->cur]);
#endif
            if (u != 0) {
                msg = personDisplayName(u);
            } else {
                msg = lbl_80372C90 + 0x213;
            }
            break;
        }
        case 1:
#if TARGET_PC   /* entries of dictionary.bin: big-endian name pointer at +0 */
            msg = ((const char*)fe10_p32(fe10_ld32((const void*)lbl_804CC004->list[pg->cur])));
#else
            msg = *(const char**)lbl_804CC004->list[pg->cur];
#endif
            break;
        }
        break;
    }
    gfxSelectScreenMatrix();
    if (msg != 0) {
        text = messageTextResolve(msg);
        textDrawPulsedAt(8, text, x - textWidthEscaped(messageTextResolve(msg), -1, 1.0f) / 2, y);
    }
    gfxDepthAddInState(3.0f);
}

}
