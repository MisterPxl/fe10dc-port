#ifndef RS_8023FD30_SNDLIT_H
#define RS_8023FD30_SNDLIT_H
#include "game/rS_8023FD30/types.h"

/* The sound manager TU's .sdata2 literal pool (lbl_804D0028 .. lbl_804D0088), in the original
   order. MWCC creates a literal when it parses it and a conversion constant (0x43300000...)
   when it compiles the function that needs it, so the original order (127.0f, the unsigned
   conversion constant, 12.0f, ..., the signed one, 2.0f, ...) comes from three functions in a
   row. A generated TU that merges the files of the sound manager (link unit 0x8024CF54) gets
   this header before every function, so their literals land where the original has them; the
   helpers are referenced by nothing and dead-stripped (not in symbols.txt). The pool's tail
   (lbl_804D006C..lbl_804D0084, only soundSystemInit's, and 16.666666f at lbl_804D0088, first used by
   soundFadeTablesBegin) is left to the functions themselves: a literal only the dead helpers use would
   be dead-stripped with them while soundSystemInit is linked as asm (its literals then come from the
   generator's asmdata items at its own position). */
void sndlit_order1(volatile f32* o, u32 u) {
    o[0] = 127.0f;   /* lbl_804D0028 */
    o[1] = (f32)u;   /* lbl_804D0030 */
}
void sndlit_order2(volatile f32* o, volatile f64* d, s32 s) {
    o[2] = 12.0f;    /* lbl_804D0038 */
    o[3] = 8191.0f;  /* lbl_804D003C */
    d[0] = 2.0;      /* lbl_804D0040 */
    o[4] = 8192.0f;  /* lbl_804D0048 */
    o[5] = (f32)s;   /* lbl_804D0050 */
}
void sndlit_order3(volatile f32* o) {
    o[6] = 2.0f;        /* lbl_804D0058 */
    o[7] = 1.0f;        /* lbl_804D005C */
    o[8] = 0.0078125f;  /* lbl_804D0060 */
    o[9] = 32767.0f;    /* lbl_804D0064 */
    o[10] = 0.0f;       /* lbl_804D0068 */
}

#endif
