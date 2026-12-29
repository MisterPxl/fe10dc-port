#include "game/names.h"
/* menuNodeDrawSelectedRow: ['DIFF menuNodeDrawSelectedRow: 19 of 107 words differ'] */
void menuNodeDrawSelectedRow(MenuDef*, MenuProc* p) {
    s16 y = Cur(p)->y;
    if (p->curY < 0) {
        p->curY = y;
    } else {
        p->curY = (p->curY + y) / 2;
    }
    gfxStateBegin();
    transformSetTranslateScale(p->x, p->y, p->def->v70() - 1.0f, 1.0f);
    gfxStateLoadTexture(0, 0x12);
    gfxStateEnd();
    gfxDrawBegin(3);
    {
        f32 h = (s16)p->def->v5C();
        gfxSetQuadRect(0.0f, p->curY, p->w, h);
    }
    drawStateQuadFinish(0);
    {
        Color z;
        *(u32*)&z = 0;
        gfxSetVertexColours(z, z, k1a, k1b);
    }
    gfxDrawEnd();
}

/* menuNodeCreate: ['DIFF menuNodeCreate: 1 of 143 words differ'] */
MenuProc* menuNodeCreate(MenuDef* m, void* parent, int layer) {
    MenuProc* p = procChildSpawnByPriority(lbl_80383ED0, parent);
    if (layer) {
        p->layer = layer;
    }
    menuNodeRowsBuild(p, m);
    p->def = m;
    p->x = m->v60();
    p->y = m->v64();
    p->w = m->v50();
    if ((s16)m->v54() != 0) {
        p->h = m->v54();
    } else {
p->h = MenuH(m, p->n);
    }
    p->prev = p->cur;
    p->a38 = -1;
    p->curY = -1;
    p->vis = 1;
    m->v14(p);
    m->v1C(p);
    {
        ItemProc* it = Cur(p);
        Cur(p)->item->v44(p, it);
    }
    p->sleep = m->v68();
    p->state = 1;
    if (m->v74()) {
        soundSfxStart(m->v74(), 0.0f);
    }
    if (m->v0C()) {
        p->cur = -1;
    }
    return p;
}

/* menuNodeRowsBuild: ['DIFF menuNodeRowsBuild: 33 of 89 words differ'] */
void menuNodeRowsBuild(MenuProc* p, MenuDef* m) {
    int y = 0;
    int i = 0;
    p->n = 0;
    p->cur = -1;
    for (;;) {
        MenuItem* it = m->v44(i);
        int st;
        if (it == 0) {
            break;
        }
        st = it->v28(it, i);
        if ((u8)st != 3) {
            ItemProc* q;
            if ((u8)st == 1) {
                if (p->cur < 0) {
                    p->cur = p->n;
                }
                st = 0;
            }
            q = (ItemProc*)procCreate(lbl_80383F10, p);
            q->item = it;
            q->idx = i;
            q->vis = p->n;
            q->state = st;
            q->x = m->v48();
            q->y = y + m->v4C();
            q->o3C = 0;
            y += m->v5C();
            p->items[p->n++] = nodeTableIndexOf(q);
        }
        i++;
    }
    if (p->cur < 0) {
        p->cur = 0;
    }
}

