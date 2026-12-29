#include "game/names.h"
#include "game/rB_8002E1C4/types.h"

/* notice frame (fading on-screen notice) */
typedef struct Notice {
    u8 pad[0x3a];
    s8 alpha;  /* 0x3a */
    s8 target; /* 0x3b */
    s8 step;   /* 0x3c */
    s8 slot;   /* 0x3d */
} Notice;

extern u8 lbl_804CB184[8]; /* slot-in-use flags */
void nodeUnblock(Notice* n); /* destroy */

void popupDestroy(Notice* n)
{
    lbl_804CB184[n->slot] = 0;
}

/* fade in */
void popupSlideInStart(Notice* n)
{
    n->alpha = 0;
    n->target = 0x10;
    n->step = 1;
}

/* fade out */
void popupSlideOutStart(Notice* n)
{
    n->alpha = 0x10;
    n->target = 0;
    n->step = -1;
}

void popupUpdate(Notice* n)
{
    n->alpha += n->step;
    if (n->alpha == n->target) nodeUnblock(n);
}
