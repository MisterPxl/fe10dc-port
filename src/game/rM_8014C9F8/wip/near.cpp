#include "game/names.h"
/* from fn_8014C9F8.cpp */
void faceNameRemoveNow(void) {
    u32 w;
    u16 h;
    w = lbl_804CB878.w;
    h = ((Saved*)&lbl_804CB878)->h;
    Proc* p;
    lbl_804CB700 |= 2;
    if (!(lbl_804CB878.w & 0x40)) {
        p = procFindByScript(lbl_80386C80);
        if (p != NULL) {
            if (lbl_804CB700 & 3) {
                nodeDestroy(p);
            } else {
                nodeUnblock(p);
            }
        }
    }
    lbl_804CB878.w = w;
    lbl_804CB878.h = h;
}

/* from fn_8014D370.cpp */
void procS2DUpdate(Snow* s) {
    while (1) {
        if (s->acc < 0.0f) {
            s->acc += s->rate;
            return;
        }
        if (0x100 - nodeUsedCount() < 1) {
            return;
        }
        int i;
        FlakeProc* p = (FlakeProc*)procCreate(lbl_80386CD0, s);
        for (i = 0; i < 3; i++) {
            p->f[i].x = randStir() % 0x2600000;
            p->f[i].y = -(randStir() & 0x3FFFFF);
            FlakeInitRest(p, i, s);
        }
        s->acc -= 1.0f;
    }
}

/* from fn_8014D370.cpp */
void procS2DSpawn(void* parent, u8* tint) {
    Snow* s = (Snow*)procCreate(lbl_80386CE0, parent);
    if (s != NULL) {
        lbl_804CB898 = 0x2000;
        lbl_804CB890 = 0x4000;
        lbl_804CB894 = 0xC000;
        lbl_804CB89C = 0x1000;
        lbl_804CB8A0 = 0x28;
        lbl_804CB8A1 = 0x80;
        s->rate = 0.2f;
        s->acc = 0.0f;
        s->tint = tint;
        while (1) {
            if (0x80 - nodeUsedCount() < 1) {
                return;
            }
            int i;
            FlakeProc* p = (FlakeProc*)procCreate(lbl_80386CD0, s);
            for (i = 0; i < 3; i++) {
                p->f[i].x = randStir() % 0x25F0000;
                p->f[i].y = randStir() % 0x1F40000 - 0xC80000;
                FlakeInitRest(p, i, s);
            }
        }
    }
}

/* from fn_8014EABC.cpp */
void procSandUpdate(Fog* p) {
    int i;
    for (i = 0; i < 2; i++) {
        p->l[i].x += p->l[i].vx;
        p->l[i].y += p->l[i].vy;
        f32 z = p->z - (f32)i;
        gfxStateBegin();
        transformSetTranslateScale(0.0f, 0.0f, z, 1.0f);
        gfxStateLoadSheetTexture(lbl_804CB888, 5, 0x11);
        gfxStateEnd();
        gfxDrawBegin(3);
        gfxSetQuadRect(0.0f, 0.0f, 608.0f, 448.0f);
        gfxSetQuadUvRect(p->l[i].x / 8, p->l[i].y / 8, 304.0f, 224.0f);
        {
            Color c3 = {0xFF, 0xFF, 0xFF, p->l[i].a1};
            Color c2 = {0xFF, 0xFF, 0xFF, p->l[i].a1};
            Color c1 = {0xFF, 0xFF, 0xFF, p->l[i].a0};
            Color c0 = {0xFF, 0xFF, 0xFF, p->l[i].a0};
            gfxSetVertexColours(c0, c1, c2, c3);
        }
        drawStateQuadFinish(0);
        gfxDrawEnd();
    }
}

/* from fn_8014EABC.cpp */
void messageLogChapterHeaderAdd(void) {
    char buf[0x50];
    gameDataCurrentChapterRecord(lbl_803CAB38);
    fn_80290DDC(buf, lbl_80369FE8 + 0x27, nameStringOrBlank());
    MsgPutc(&lbl_80413F10, ' ');
    MsgEol(&lbl_80413F10);
    MsgPuts(&lbl_80413F10, buf);
}

/* from fn_80150AC0.cpp */
void talkWindowSetColour(Win* w, Color* c) {
    u8 a, b, g, r;
    r = c->r;
    a = c->a;
    g = c->g;
    b = c->b;
    w->col.r = r;
    w->col.g = g;
    w->col.b = b;
    w->col.a = a;
    c->a = 0xFF;
}

/* from fn_80150AC0.cpp */
void talkTextScrollUpdate(WinFade* f) {
    messageSkipReadyUpdate(&lbl_804CB878);
    if ((lbl_804CB700.has(3)) || (lbl_804CB878.has(0x400))) {
        if (f->c != 0) {
            WinClear(f->win);
        } else {
            WinNext(f->win);
        }
        nodeDestroy(f);
    } else {
        f->win->reveal = easeValue(0, f->a, 0.0f, f->sleep, f->b);
    }
}

/* from fn_80150AC0.cpp */
void procMessWaitSpawn(void* a, void* parent, int t) {
    Proc* p;
    if (lbl_804CB878.has(0x200)) {
        return;
    }
    if (lbl_804CB700.has(3)) {
        return;
    }
    if (!(lbl_804CB700.has(0x6000)) && !(lbl_804CB878.has(0x40000))) {
        if ((*gameDataSettingsPtr(lbl_803CAB38) >> 27 & 3) == 3) {
            return;
        }
    }
    if (((s8*)gameDataSettingsPtr(lbl_803CAB38))[0x23] != 0) {
        t = t * ((s8*)gameDataSettingsPtr(lbl_803CAB38))[0x23] / 4;
        if (t == 0) {
            t = 1;
        }
    }
    p = spriteCreateActive(lbl_80386E68, parent);
    p->sleep = t;
}

/* from fn_80150AC0.cpp */
void talkTextDissolveStart(Win* w, void* parent) {
    if (!(lbl_804CB700.has(3))) {
        int i;
        w->col.a = 0xFF;
        w->alpha = 0xFF;
        Dissolve* d = (Dissolve*)spriteCreateActive(lbl_80386E8C, parent);
        lbl_804CB8A8 = d;
        d->left = 0x40;
        d->pos = 0;
        d->tex = (u8*)heapAllocMain(0x200);
        d->order = (s16*)heapAllocMain(0x400);
        for (i = 0; i < 0x200; i++) {
            d->order[i] = i;
            d->tex[i] = 0;
        }
        for (i = 0; i < 0x200; i++) {
            int j = scriptGetRnd(0x200 - i) + i;
            s16 t = d->order[i];
            d->order[i] = d->order[j];
            d->order[j] = t;
        }
    }
}

/* from fn_80160728.cpp */
int aiSpecialIzcaSmnDudLaguz(Unit* u, AiCmd* c) {
    u8* p;
    int n = 0;
    FOR_SIDE0(n);
    if (n > 0x46) {
        return 0;
    }
    p = residentSymbolFind(c->y);
    aiStartMove(0x5A, u->x, (s8)*(u8*)&u->y, NULL, 0, 0, -1, 0, 0);
    ((AiActX*)&lbl_803CA870)->arg[0] = p[0];
    return 0;
}

/* from fn_80152C20.cpp */
int aiTileScoreWithSurroundings(Unit* u, int x, int y) {
    u8* t = mapCellTerrainRecord(&lbl_803EC898, (s8)x, (s8)y);
    int b = Terrain(u, t) >> 1;
    b += surroundingsScore(u, x, y, 0);
    return b - ((aiThreatValueAtTile((s8)x, (s8)y) >> 4) & 0xFFF);
}

/* from fn_80152C20.cpp */
int aiSimulateDuelOutcome(Unit* a, Unit* d, int* pa, int* pd, void* w) {
    /*P*/
    int da;
    int dd;
    u32 r;
    int sa;
    int sd;
    BOOL ka;
    BOOL kd;
    /*E*/
    dd = 0;
    r = 0;
    sa = *(s16*)((u8*)a + 0x44C);
    sd = *(s16*)((u8*)d + 0x44C);
    ka = sa >= sd + 4;
    kd = sd >= sa + 4;
    da = aiExpectedDamage(a, d, w, 1);
    if (d->hp <= da) {
        r |= 2;
    } else {
        dd = aiExpectedDamage(d, a, w, 0);
        if (a->hp <= dd) {
            r |= 1;
        } else {
            if (ka) {
                da += aiExpectedDamage(a, d, w, 1);
                if (d->hp <= da) {
                    r |= 2;
                    goto end;
                }
            }
            if (kd) {
                dd += aiExpectedDamage(d, a, w, 0);
                if (a->hp <= dd) {
                    r |= 1;
                }
            }
        }
    }
end:
    if (da < 1) {
        r |= 8;
    }
    if (dd < 1) {
        r |= 4;
    }
    *pa = da;
    *pd = dd;
    return r;
}

/* from fn_80152C20.cpp */
int aiNeighbourThreatScore(s8* w) {
    /*P*/
    Map* m = &lbl_803EC898;
    u8* b = lbl_803C8E80;
    int r = 0;
    s8* p = lbl_8036A0DC;
/*E*/
    for (; *p != 0x7F; p += 3) {
        s16 ty;
        s16 tx;
        BOOL out;
        tx = p[0] + *(s8*)(b + 0x102);
        out = 0;
        ty = p[1] + *(s8*)(b + 0x103);
        if (tx < m->x0 || m->x1 - 1 < tx || ty < m->y0 || m->y1 - 1 < ty) {
            out = 1;
        }
        if (!out && m->ter[0][(s8)tx + (s8)ty * 0x40] != 0) {
            if (IsFoeT(*(Unit**)(b + 0x3F0), UnitGet(m->ter[0][(s8)tx + (s8)ty * 0x40])) == 0) {
                r += p[2];
            }
        }
    }
    return 0.03125f * ((f32)r * (f32)w[7]);
}

/* from fn_80158C8C.cpp */
u8 aiSeqRunDefaultAttack(Unit* u) {
    lbl_804CB8B4 = 0;
    lbl_804CB8B8 = (AiCmd*)lbl_8036A128;
    lbl_804CB8B8 += unitAiSeqGetPos(u, 0);
    lbl_804CB8B0 = 0;
    lbl_804183F0.op = lbl_804CB8B8->b;
    RunCmd(u);
    return lbl_804CB8B0;
}

/* from fn_80158C8C.cpp */
u8 aiSeqRunDefaultMove(Unit* u) {
    lbl_804CB8B4 = 1;
    lbl_804CB8B8 = (AiCmd*)lbl_8036A178;
    lbl_804CB8B8 += unitAiSeqGetPos(u, 1);
    lbl_804CB8B0 = 0;
    *((u8*)u + 0x3D0) = 0x40;
    lbl_804183F0.op = lbl_804CB8B8->b;
    RunCmd(u);
    return lbl_804CB8B0;
}

/* from fn_80158C8C.cpp */
u8 aiSeqRunDefaultTwiceMove(Unit* u) {
    lbl_804CB8B4 = 2;
    lbl_804CB8B8 = (AiCmd*)lbl_8036A1C8;
    lbl_804CB8B8 += unitAiSeqGetPos(u, 2);
    lbl_804CB8B0 = 0;
    *((u8*)u + 0x3D0) = 0x40;
    lbl_804183F0.op = lbl_804CB8B8->b;
    RunCmd(u);
    return lbl_804CB8B0;
}

/* from fn_80158C8C.cpp */
u8 aiSeqRunUnitAttack(Unit* u) {
    lbl_804CB8B4 = 0;
    lbl_804CB8B8 = residentSymbolFind(*(u32*)((u8*)u + 0x394));
    lbl_804CB8B8 += unitAiSeqGetPos(u, lbl_804CB8B4);
    lbl_804CB8B0 = 0;
    lbl_804183F0.op = lbl_804CB8B8->b;
    RunCmd(u);
    return lbl_804CB8B0;
}

/* from fn_80158C8C.cpp */
u8 aiSeqRunUnitMove(Unit* u) {
    lbl_804CB8B4 = 1;
    lbl_804CB8B8 = residentSymbolFind(*(u32*)((u8*)u + 0x398));
    lbl_804CB8B8 += unitAiSeqGetPos(u, lbl_804CB8B4);
    lbl_804CB8B0 = 0;
    lbl_804183F0.op = lbl_804CB8B8->b;
    RunCmd(u);
    return lbl_804CB8B0;
}

/* from fn_80158C8C.cpp */
u8 aiSeqRunUnitTwiceMove(Unit* u) {
    lbl_804CB8B4 = 2;
    lbl_804CB8B8 = residentSymbolFind(*(u32*)((u8*)u + 0x39C));
    lbl_804CB8B8 += unitAiSeqGetPos(u, lbl_804CB8B4);
    lbl_804CB8B0 = 0;
    lbl_804183F0.op = lbl_804CB8B8->b;
    RunCmd(u);
    return lbl_804CB8B0;
}

/* from fn_80158C8C.cpp */
void aiCmdPokeEvent(Unit* u) {
    /*P*/
    AiCfg* cfg = &lbl_804183F0;
    AiCmd* c = lbl_804CB8B8;
    int v;
    s16 x = lbl_803CA870.x;
    s16 y = lbl_803CA870.y;
    /*E*/
    cfg->res[c->a] = 0;
    v = c->c;
    if (aiEventNodeAtOrAround(x, y, v, (c->fl >> 4) & 1) != 0) {
        if (c->fl & 0x10) {
            x = recordListCurrent(lbl_803E7320)[0];
            y = recordListCurrent(lbl_803E7320)[1];
        }
        aiStartAction(v, u, (s8)x, (s8)y, -1, 0, 0);
    } else {
        cfg->res[c->a] = 9;
    }
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

/* from fn_80158C8C.cpp */
void aiCmdPointMove(Unit* u) {
    AiCmd* c = lbl_804CB8B8;
    lbl_804183F0.res[0] = 0;
    if (!(lbl_804183F0.flags & 2) && !(u->w3B4 & 0x7000000)) {
        /*P*/
        u32 fl;
        int cx;
        int cy;
        int r;
        int x0;
        int x1;
        int y1;
        int x;
        int y;
        u32 p;
/*E*/
        fl = lbl_804CB8B8->fl;
        p = lbl_804CB8B8->c;
        cx = (s32)p >> 16;
        cy = (s16)(p & 0xFFFF);
        if (fl & 1) {
            aiBuildMoveRangeOwnArmy(u, 6, -1);
            r = (s16)c->a;
            x0 = cx - r;
            if (x0 < lbl_803EC898.x0) {
                x0 = lbl_803EC898.x0;
            }
            y = cy - r;
            if (y < lbl_803EC898.y0) {
                y = lbl_803EC898.y0;
            }
            x1 = cx + r;
            if (x1 > lbl_803EC898.x1 - 1) {
                x1 = lbl_803EC898.x1 - 1;
            }
            y1 = cy + r;
            if (y1 > lbl_803EC898.y1 - 1) {
                y1 = lbl_803EC898.y1 - 1;
            }
            for (; y <= y1; y++) {
                for (x = x0; x <= x1; x++) {
                    if (r >= ABS(cx - x) + ABS(cy - y)) {
                        if (lbl_803EC898.costS[(s8)x + (s8)y * 0x40] >= 0 &&
                            lbl_803EC898.b5S[(s8)x + (s8)y * 0x40] == 0 &&
                            aiTileClosedToArmy2Unit(u, x, y) == 0) {
                            lbl_803EC898.costS[(s8)x + (s8)y * 0x40] = -1;
                        }
                    }
                }
            }
            fl = c->fl;
            aiMoveTowardTileScored(u, cx, cy, 1, aiMoveLimitHpOrDefault(u), !(fl & 4), (fl >> 1) & 1, -1);
        } else {
            aiFillAndMoveToward(u, cx, cy, 1, aiMoveLimitHpOrDefault(u), !(fl & 4), (fl >> 1) & 1, -1);
        }
        if (lbl_804183F0.done != 0) {
            int dy = __abs(cy - lbl_803CA870.y);
            int dx = __abs(cx - lbl_803CA870.x);
            if (dx + dy <= c->a) {
                lbl_804183F0.res[0] = 8;
            } else if (tileSideOpen(cx, cy, lbl_803CA870.x, lbl_803CA870.y)) {
                lbl_804183F0.res[0] = 2;
            }
        }
    }
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

/* from fn_80158C8C.cpp */
void aiCmdRandomMove(Unit* u) {
    if (!(lbl_804183F0.flags & 2) && !(u->w3B4 & 0x7000000)) {
        /*P*/
u16 m;
        s16 bx;
        s16 by;
        s16 best;
        int x0;
        int cx;
        int cy;
        int r;
        int y;
        int x1;
        int y1;
        int y0;
        int x;
/*E*/
        aiBuildMoveRangeOwnArmy(u, 6, -1);
        best = -1;
        cx = u->x;
        cy = u->y;
        r = unitEffectiveMovement(u);
        x0 = cx - r;
        if (x0 < lbl_803EC898.x0) {
            x0 = lbl_803EC898.x0;
        }
        y0 = cy - r;
        if (y0 < lbl_803EC898.y0) {
            y0 = lbl_803EC898.y0;
        }
        x1 = cx + r;
        if (x1 > lbl_803EC898.x1 - 1) {
            x1 = lbl_803EC898.x1 - 1;
        }
        y1 = cy + r;
        if (y1 > lbl_803EC898.y1 - 1) {
            y1 = lbl_803EC898.y1 - 1;
        }
        for (y = y0; y <= y1; y++) {
            for (x = x0; x <= x1; x++) {
                if (r >= ABS(cx - x) + ABS(cy - y)) {
                    if (lbl_803EC898.costS[(s8)x + (s8)y * 0x40] >= 0 &&
                        lbl_803EC898.b5S[(s8)x + (s8)y * 0x40] == 0 &&
                        aiTileClosedToArmy2Unit(u, x, y) == 0 &&
                        lbl_803EC898.ter[0][(s8)x + (s8)y * 0x40] == 0) {
                        m = aiThreatValueAtTile((s8)x, (s8)y);
                        if (aiMoveLimitHpOrDefault(u) >= m) {
                            s16 v = scriptGetRnd(0x7FFF);
                            if (v >= best) {
                                bx = x;
                                by = y;
                                best = v;
                            }
                        }
                    }
                }
            }
        }
        if (best != -1) {
            aiStartMove(1, (s8)bx, (s8)by, NULL, (s8)bx, (s8)by, -1, 0, 0);
        }
    }
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

/* from fn_80158C8C.cpp */
void aiCmdRouteMove(Unit* u) {
    /*P*/
    u32 fl;
    AiCmd* c = lbl_804CB8B8;
    u8* path;
    s16* pts;
    BOOL moved;
    int x;
    int y;
    s16 mv;
    int tx;
    int ty;
/*E*/
    if (!(lbl_804183F0.flags & 2)) {
        if (!(u->w3B4 & 0x7000000)) {
            path = (u8*)u + 0x3D0;
            pts = (s16*)lbl_804CB8B8->x;
            int k = (s16)lbl_804CB8B8->c;
            if (k < 0) {
                k = unitEffectiveMovement(u);
            }
            mv = k;
            moved = 0;
            x = u->x;
            y = u->y;
            for (;;) {
                u16 i = *(u16*)((u8*)u + 0x3B8);
                fl = c->fl;
                tx = pts[i * 2];
                ty = pts[i * 2 + 1];
                aiDoRouteMove(x, y, u, tx, ty, 1, aiMoveLimitHpOrDefault(u), !(fl & 4), (fl >> 1) & 1, mv);
                if (lbl_804183F0.done == 0) {
                    break;
                }
                {
                    int ox = x;
                    int oy = y;
                    AiAct* act = &lbl_803CA870;
                    x = act->x;
                    y = act->y;
                    moved = 1;
                    if ((s16)ox == x && (s16)oy == y) {
                        break;
                    }
                }
                mapPathDownhillWalk(&lbl_803EC898, path, x, y, 0x20);
                while (*path != 0x40) {
                    path++;
                }
                int dy = __abs(ty - y);
                int dx = __abs(tx - x);
                if (dx + dy > c->a) {
                    break;
                }
                {
                    int n = *(u16*)((u8*)u + 0x3B8) + 1;
                    u16 v = n;
                    if (pts[(u16)n * 2] < 0) {
                        v = 0;
                    }
                    *(u16*)((u8*)u + 0x3B8) = v;
                }
                mv -= lbl_803EC898.costS[x + y * 0x40];
                if (mv <= 0) {
                    break;
                }
            }
            if (moved) {
                ActS(lbl_803CA870.action, x, y);
            }
        }
    }
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

/* from fn_80158C8C.cpp */
void aiCmdNearestUnitMoveIndirect(Unit* u) {
    /*P*/
    Inv* v;
    u32 fl;
    int best;
    int i;
    void* s;
/*E*/
    Fn4 g3;
    Fn4 g2;
    Fn4 f2;
    Fn4 f3;
    Fn2 g1;
    Fn2 f1;
    s16 x2;
    s16 y2;
    s16 y;
    s16 x;
    u32 w = u->w3B4;
    if (!(w & 0x1000)) {
        AiCmd* c = lbl_804CB8B8;
        if (!(lbl_804183F0.flags & 2) && !(w & 0x7000000)) {
            Fn2Set(&f1, lbl_80387308, u);
            Fn4Set(&f3, lbl_803872C8, u, lbl_804CB8B8->x, 3);
            Fn4Set(&f2, lbl_803872B8, u, lbl_804CB8B8->x, 1);
            if (lbl_804CB8B8->x == 0) {
                s = &f1;
            } else {
                s = &f3;
                if (lbl_804CB8B8->fl & 1) {
                    s = &f2;
                }
            }
            if (aiFindNearestUnitTile(s, u, &x, &y) == 1) {
                fl = c->fl;
                aiFillAndMoveToward(u, x, y, 1, aiMoveLimitHpOrDefault(u), !(fl & 4), (fl >> 1) & 1, -1);
            }
        }
        unitAiSeqAdvance(u, lbl_804CB8B4);
    } else {
        AiCmd* c = lbl_804CB8B8;
        if (!(lbl_804183F0.flags & 2) && !(w & 0x7000000)) {
            Fn2Set(&g1, lbl_80387308, u);
            Fn4Set(&g3, lbl_803872C8, u, lbl_804CB8B8->x, 3);
            Fn4Set(&g2, lbl_803872B8, u, lbl_804CB8B8->x, 1);
            if (lbl_804CB8B8->x == 0) {
                s = &g1;
            } else {
                s = &g3;
                if (lbl_804CB8B8->fl & 1) {
                    s = &g2;
                }
            }
            if (aiFindNearestUnitTile(s, u, &x2, &y2) == 1) {
                v = u->inv;
                best = 0x7FFF;
                i = 0;
                do {
                    if (v == NULL || v->item == NULL) {
                        break;
                    }
                    if (unitCanUseWeaponItem(u, v->item) != 0) {
                        if (InvRange(u, v) < (s16)best) {
                            best = InvRange(u, v);
                        }
                    }
                    i++;
                    v++;
                } while (i < 7);
                if ((s16)best < 0x7FFF && (s16)best > 1) {
                    aiBuildMoveRangeOwnArmy(u, 6, -1);
                    mapGridAddDiamond(&lbl_803EC898, (s8)x2, (s8)y2, (s8)(best - 1), (s16)-(unitEffectiveMovement(u) + 1));
                    fl = c->fl;
                    aiMoveTowardTileScored(u, x2, y2, 1, aiMoveLimitHpOrDefault(u), !(fl & 4), (fl >> 1) & 1, -1);
                }
            }
        }
        unitAiSeqAdvance(u, lbl_804CB8B4);
    }
}

/* from fn_80158C8C.cpp */
void aiCmdFlyingUnitMove(Unit* u) {
    AiCmd* c = lbl_804CB8B8;
    if (!(lbl_804183F0.flags & 2) && !(u->w3B4 & 0x7000000)) {
        Fn4 f3;
        Fn4 f2;
        Fn2 f1;
        Fn3x g;
        /*P*/
        int m;
        void* s;
        s16 d;
        s8 x;
        s8 y;
        u32 fl;
        /*E*/
        Fn2Set(&f1, lbl_80387308, u);
        Fn4Set(&f3, lbl_803872C8, u, lbl_804CB8B8->x, 3);
        Fn4Set(&f2, lbl_803872B8, u, lbl_804CB8B8->x, 1);
        if (lbl_804CB8B8->x == 0) {
            s = &f1;
        } else {
            s = &f3;
            if (lbl_804CB8B8->fl & 1) {
                s = &f2;
            }
        }
        d = 0;
        {
            AiAct* a = &lbl_803CA870;
        if (((s8*)a)[0x16] != 0) {
            m = ((s8*)u)[0x3BB];
            d = unitEffectiveMovement(u) - m;
            ((s8*)u)[0x116] = d + ((s8*)u)[0x116];
        }
        }
        Fn3Set(&g, lbl_80387208, u, c->c);
        aiSearchAttack(s, &g, 0xF);
        {
            AiAct* a = &lbl_803CA870;
        if (((s8*)a)[0x16] != 0) {
            ((s8*)u)[0x116] -= d;
        }
        }
        if (lbl_804183F0.done != 0) {
            fl = c->fl;
            Unit* t = *(Unit**)((u8*)&lbl_803CA870 + 4);
            x = t->x;
            y = t->y;
            aiFillAndMoveToward(u, x, y, 1, aiMoveLimitHpOrDefault(u), !(fl & 4), (fl >> 1) & 1, -1);
            if (lbl_803CA870.action != 1) {
                lbl_804183F0.done = 0;
            }
        }
    }
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

/* from fn_80158C8C.cpp */
void aiCmdReturnMove(Unit* u) {
    AiCfg* cfg = &lbl_804183F0;
    AiAct* act;
    u32 fl;
    AiCmd* c = lbl_804CB8B8;
    cfg->res[0] = 0;
    if (!(cfg->flags & 2) && !(u->w3B4 & 0x7000000)) {
        fl = c->fl;
        int x = ((s8*)&lbl_803CA870)[0xF];
        int y = ((s8*)&lbl_803CA870)[0x10];
        aiFillAndMoveToward(u, x, y, 1, aiMoveLimitHpOrDefault(u), !(fl & 4), (fl >> 1) & 1, -1);
        act = &lbl_803CA870;
        if (cfg->done != 0) {
            s8 ay = act->y;
            s8 ax = act->x;
            int dy = __abs(y - ay);
            int dx = __abs(x - ax);
            if (dx + dy <= c->a) {
                cfg->res[0] = 8;
            }
        }
    }
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

/* from fn_80158C8C.cpp */
void aiCmdNearestTorchMove(Unit* u) {
    /*P*/
    AiCmd* c = lbl_804CB8B8;
    int a;
    /*E*/
    s16 x;
    s16 y;
    s16 x2;
    s16 y2;
    lbl_804183F0.res[c->a] = 0;
    if (aiFindNearestTorchTile(u, 0, c->c, &x, &y) != 0) {
        if (aiFindNearestTorchTile(u, 1, c->c, &x2, &y2) != 0) {
            x = x2;
            y = y2;
        }
        u32 fl = c->fl;
        aiFillAndMoveToward(u, x, y, 1, aiMoveLimitHpOrDefault(u), !(fl & 4), (fl >> 1) & 1, -1);
        a = 0x3B;
        if (c->c != 0) {
            a = 0x37;
        }
        AiAct* act = &lbl_803CA870;
        if (x == act->x && y == act->y) {
            if (*(int*)lbl_803E7320 > 0) {
                lbl_804183F0.res[c->a] = 8;
                u8 b = recordListAt(lbl_803E7320, 0)[1];
                aiStartAction(a, *(Unit**)((u8*)act + 4), recordListAt(lbl_803E7320, 0)[0], (s8)b, -1, 0, 0);
            } else {
                lbl_804183F0.res[c->a] = 9;
            }
        } else {
            AiAct* b2 = &lbl_803CA870;
            if (b2->action == 1) {
                aiStealOrChooseActionByCode(u, a);
            }
        }
    } else {
        lbl_804183F0.res[c->a] = 9;
    }
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

/* from fn_80158C8C.cpp */
void aiCmdCheckHp(Unit* u) {
    int hp;
    AiCmd* c = lbl_804CB8B8;
    lbl_804183F0.res[c->c] = u->hp;
    int h = u->hp;
    lbl_804183F0.res[c->d] = h * 100 / unitEffectiveMaxHp(u);
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

/* from fn_80158C8C.cpp */
void aiCmdCheckDistance(Unit* u) {
    /*P*/
    s16 best;
    int cx;
    AiCmd* c = lbl_804CB8B8;
    int cy;
    u32 fm;
    int r;
    int x0;
    int x1;
    int y1;
    int y;
    int x;
    u32 f;
    u32 p;
/*E*/
    lbl_804183F0.res[c->b] = 0;
    f = u->w3B4;
    p = c->c;
    u->w3B4 = f & ~0x7000000;
    fm = f & 0x7000000;
    cx = (s32)p >> 16;
    cy = (s16)(p & 0xFFFF);
    if (c->fl & 4) {
        aiBuildMoveRangeOwnArmy(u, 6, lbl_803EC898.w * lbl_803EC898.h);
    } else {
        aiBuildMoveRangeAnyArmy(u, 6, lbl_803EC898.w * lbl_803EC898.h);
    }
    u->w3B4 |= fm;
    best = 0x7FFF;
    {
        r = (s16)c->a;
        x0 = cx - r;
        if (x0 < lbl_803EC898.x0) {
            x0 = lbl_803EC898.x0;
        }
        y = cy - r;
        if (y < lbl_803EC898.y0) {
            y = lbl_803EC898.y0;
        }
        x1 = cx + r;
        if (x1 > lbl_803EC898.x1 - 1) {
            x1 = lbl_803EC898.x1 - 1;
        }
        y1 = cy + r;
        if (y1 > lbl_803EC898.y1 - 1) {
            y1 = lbl_803EC898.y1 - 1;
        }
        for (; y <= y1; y++) {
            for (x = x0; x <= x1; x++) {
                if (r >= ABS(cx - x) + ABS(cy - y)) {
                    if (((s16*)lbl_803EC898.cur)[(s8)x + (s8)y * 0x40] >= 0 &&
                        lbl_803EC898.b5S[(s8)x + (s8)y * 0x40] == 0 &&
                        aiTileClosedToArmy2Unit(NULL, x, y) == 0) {
                        s16 t = ((s16*)lbl_803EC898.cur)[(s8)x + (s8)y * 0x40];
                        if (t < best) {
                            best = t;
                        }
                    }
                }
            }
        }
    }
    {
        int k = -1;
        if (best != 0x7FFF) {
            k = best;
        }
        lbl_804183F0.res[c->b] = k;
    }
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

/* from fn_8015F2DC.cpp */
void aiCmdAdjustIdo(Unit* u) {
    AiCmd* c = lbl_804CB8B8;
    int v;
    int t;
    lbl_804183F0.res[c->a] = 0;
    v = c->c;
    if (c->fl & 8) {
        if (unitEffectiveMovement(u) < v) {
            v = unitEffectiveMovement(u);
        } else if (v < 0) {
            v = 0;
        }
        v -= unitEffectiveMovement(u);
    }
    if (v + unitEffectiveMovement(u) < 0) {
        v = -unitEffectiveMovement(u);
    }
    {
        int o = (s8)*((u8*)u + 0x3BA);
        int mm = ((u8*)u)[0x116];
        t = v + o;
        ((s8*)u)[0x116] = v + mm;
    }
    if (t > 0x7F) {
        t = 0x7F;
    }
    if (t < -0x80) {
        t = -0x80;
    }
    ((s8*)u)[0x3BA] = t;
    lbl_804183F0.res[c->a] = unitEffectiveMovement(u);
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

/* from fn_8015F2DC.cpp */
void aiCmdAdjustTeamIdo(Unit* u) {
    /*P*/
    AiCmd* c = lbl_804CB8B8;
    int v;
    Unit* o;
    u32 b;
/*E*/
    lbl_804183F0.res[c->a] = 0;
    o = *(Unit**)((u8*)u + 0x3C0);
    b = (c->fl >> 7) & 1;
    if (o != NULL && (b != 0 || o == u)) {
        int t;
        v = unitEffectiveMovement(u) - aiTeamMinMovement(u);
        if (v + unitEffectiveMovement(u) < 0) {
            v = unitEffectiveMovement(u);
        }
        {
            int p = (s8)*((u8*)u + 0x3BA);
            int mm = ((u8*)u)[0x116];
            t = p - v;
            ((s8*)u)[0x116] = mm - v;
        }
        if (t > 0x7F) {
            t = 0x7F;
        }
        if (t < -0x80) {
            t = -0x80;
        }
        ((s8*)u)[0x3BA] = t;
    }
    lbl_804183F0.res[c->a] = unitEffectiveMovement(u);
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

/* from fn_8015F2DC.cpp */
void procCpSetupOrderRun(void* p) {
    if (PickUnit() == NULL) {
        switch (lbl_804183F0.res[0x86]) {
        case 0:
            lbl_804183F0.res[0x85] = (int)&lbl_804183F0.res[5];
            lbl_804183F0.res[0x86]++;
            procScriptGotoState(p, 0);
            break;
        default:
            procScriptGotoState(p, 4);
            break;
        }
    }
}

/* from fn_8015F2DC.cpp */
void aiCantoStartCheck(void* p) {
    AiAct* act = &lbl_803CA870;
    Unit* u = act->unit;
    if (u->hp == 0) {
        return;
    }
    if ((u->flags10C & 0x18) == 0) goto ok;
    return;
ok:
    if (u->flags10C & 1) {
        return;
    }
    if (lbl_803CAB38[0x11] != u->team[8]) {
        actionStateSet(act, 1);
        return;
    }
    switch (act->action) {
    case 6:
    case 7:
    case 0x1C:
    case 0x1D:
    case 0x29:
    case 0x3D:
        (*(Unit***)&lbl_804183F0.res[0x85]) -= 1;
        u->w3B4 |= 0x4010000;
        procScriptGotoState(p, 1);
        return;
    default:
        u->w3B4 &= ~0x4000000;
        return;
    }
}

/* from fn_8015F2DC.cpp */
void activeUnitMarkActedFlag(void) {
    AiAct* a = &lbl_803CA870;
    Unit* u = a->unit;
    u->flags10C |= 1;
}

/* from fn_8015F2DC.cpp */
void procCpTwiceMoveSequenceStep(void) {
    Unit* u = lbl_803CA870.unit;
    int d;
    u8 a;
    lbl_804183F0.done = 0;
    actionStateLockAndClearActed(&lbl_803CA870);
    moveSessionResetFromUnit(&lbl_803CA870);
    a = ((u8*)&lbl_803CA870)[0x15];
    d = a - unitEffectiveMovement(u);
    ((s8*)u)[0x116] = d + ((s8*)u)[0x116];
    ((s8*)u)[0x3BB] = d;
    if (!(lbl_804183F0.flags & 4)) {
        if (aiTeamIsAutomatic(u) != 0) {
            aiSeqRunDefaultTwiceMove(u);
        } else {
            int i = 0;
            for (;;) {
                if (aiSeqRunUnitTwiceMove(u) == 1) {
                    break;
                }
                if (i > 0xFF) {
                    aiSeqRunDefaultTwiceMove(u);
                    break;
                }
                i++;
            }
        }
    }
    ((s8*)u)[0x116] -= d;
    ((s8*)u)[0x3BB] = 0;
}

/* from fn_8015F2DC.cpp */
char aiRunAttackSequence(Unit* u) {
    AiCfg* cfg = &lbl_804183F0;
    int st = (s8)cfg->b1;
    aiStateSave(cfg, u);
    for (;;) {
        u8 d;
        if (cfg->flags & 4) {
            d = 0;
        } else {
            int i = 0;
            for (;;) {
                if (aiSeqRunUnitAttack(u) == 1) {
                    break;
                }
                if (i > 0xFF) {
                    aiSeqRunDefaultAttack(u);
                    break;
                }
                i++;
            }
            d = lbl_804183F0.done;
        }
        if (d != 0) {
            if (u->b3BC & 2) {
                aiStateRestore(cfg, NULL);
                return cfg->done;
            }
            cfg->done = 0;
            aiStateRestore(cfg, u);
            return cfg->done;
        }
        if (st == cfg->b1) {
            aiStateRestore(cfg, u);
            return cfg->done;
        }
        cfg->b1 = st;
    }
}

/* from fn_80161E04.cpp */
int aiIsTargetableByPhase(const F* f, Unit* v) {
    Unit* me = f->u;
    BOOL t = 0;
    int r;
    switch (lbl_803CAB38[me->team[8] + 0x14]) {
    case 0:
    case 1:
        t = 1;
        break;
    }
    r = 0;
    if (t && SameB(me, v)) {
        r = 1;
    }
    return r;
}

/* from fn_80161E04.cpp */
int aiSelectNearTarget(const H* f, Unit* v) {
    BOOL t = SideTest(f->u, f->k, v);
    int r = 0;
    if (t != 0) {
        Unit* me = f->u;
        BOOL n = 1;
        if (v != *(Unit**)((u8*)me + 0x3C4)) {
            int dy = __abs(((s8*)me)[0x3CF] - v->y);
            int dx = __abs(((s8*)me)[0x3CE] - v->x);
            if (dx + dy > f->r) {
                n = 0;
            }
        }
        if (n != 0) {
            r = 1;
        }
    }
    return r;
}

/* from fn_80161E04.cpp */
BOOL aiSelectPersonInListNearTarget(const J* f, Unit* v) {
    BOOL t = SideB(f->k, f->u, v);
    BOOL n = 0;
    BOOL r = 0;
    if (t != 0) {
        n = NameIn(*(char**)v->person, f->s);
    }
    if (n != 0) {
        r = NearT(f, v);
    }
    return r;
}

/* from fn_80161E04.cpp */
BOOL aiSelectPersonNotInListNearTarget(const J* f, Unit* v) {
    BOOL t = SideB(f->k, f->u, v);
    BOOL n = 0;
    BOOL r = 0;
    if (t != 0) {
        n = NameIn(*(char**)v->person, f->s) == 0;
    }
    if (n != 0) {
        r = NearT(f, v);
    }
    return r;
}

/* from fn_80161E04.cpp */
BOOL aiSelectDuelAdvantage(Fn3* f, Unit* v) {
    BOOL t = SideTest(f->u, f->b, v);
    if (t == 0) {
        return 0;
    }
    if (unitPairNotInRelationList(f->u, v) == 0) {
        return 0;
    }
    {
        BA b2 = {NULL, 0, 0, 0, 1, 0, 0};
        b2.u = v;
        b2.x = v->x;
        b2.y = v->y;
        b2.p = unitEquippedWeaponIndex(v);
        {
            BA b1 = {NULL, 0, 0, 0, 1, 0, 0};
            b1.u = f->u;
            b1.x = b1.u->x;
            b1.y = b1.u->y;
            b1.p = aiBestWeaponSlot(b1.u);
            battleInitFromBlocks(lbl_803C8E80, b1, b2);
        }
    }
    battleSequenceRunWithVantageRoll(lbl_803C8E80, 0xF);
    u8* b = lbl_803C8E80;
    return (*(s16*)(b + 0x448) - *(s16*)(b + 0x8EA)) * (*(s16*)(b + 0x452) != 0) > 0;
}

/* from fn_80161E04.cpp */
BOOL aiTileWithinLinkedUnitRange(H* f, Unit* unused, int x, int y) {
    Unit* o = *(Unit**)((u8*)f->u + 0x3C0);
    s8 ox;
    s8 oy;
    if (o == NULL) {
        return 1;
    }
    if (*(void**)((u8*)o + 0x3C4) != NULL) {
        ox = ((s8*)o)[0x3CC];
        oy = ((s8*)o)[0x3CD];
    } else {
        ox = o->x;
        oy = o->y;
    }
    int dy = __abs(oy - y);
    int dx = __abs(ox - x);
    return dx + dy <= f->r;
}

/* from fn_80161E04.cpp */
BOOL aiTileBeyondDistance(H* f, Unit* unused, int x, int y) {
    int dy = __abs(f->u->y - y);
    int dx = __abs(f->u->x - x);
    return dx + dy < f->r;
}

/* from fn_80150AC0.cpp: 9 words differ, only the stack slots of the first colour pair.
   Needs extern u8 lbl_804CA7A0..A6, a by-value windowBarGradientDraw and W1 from the attempt. */
static const Color kC0={0xe,0x12,0xe,0xff};static const Color kC1={0x1c,0x27,0x1c,0xff};
static inline void Back(Win* w){
if (w->b83 != 0) {
                u8 a = 0xB2;
                if (lbl_804CB878.has(0x1000)) {
                    a = 0xFF;
                }
                windowBarGradientDraw(w->bx, w->by, w->bw, W1(lbl_804CA7A0,lbl_804CA7A1,lbl_804CA7A2,a), W1(lbl_804CA7A4,lbl_804CA7A5,lbl_804CA7A6,a));
            } else {
                windowBarGradientDraw(w->bx, w->by, w->bw, kC0, kC1);
            }
}
void talkWindowDraw(Win* w) {
    int i;
    if (w->parentNo >= 0) {
        u8* o = (u8*)faceSlotFindById(w->parentNo);
        if (o != NULL) {
            w->bright = o[0x41] + talkBackgroundDimAmount();
        }
        if (w->alpha != 0) {
            gfxStateBegin();
            transformSetTranslateScale(0.0f, 0.0f, w->bz, 1.0f);
            if (lbl_804CB878.has(0x200000)) {
                drawStateWidescreenSqueeze(1);
            }
            gfxSetAlphaScale(w->alpha);
            gfxSetRgbScale(w->bright / 2);
            gfxStateEnd();
            Back(w);
        }
    }
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, 61.0f, 1.0f);
    if (lbl_804CB8A8 != NULL) {
        gfxSetStateCallbackAround(talkWindowCombinerSetup, NULL);
        gfxSetAlphaScale(w->alpha);
    } else {
        gfxStateLoadTexture(NULL, 0x13);
        gfxSetAlphaScale(w->alpha);
        if (w->reveal != 0) {
            gfxSetStateCallback(talkWindowSetScissor, w->scissor);
            Rect4(w->scissor, w->x, w->y, w->x + w->w, w->y + w->h);
        }
    }
    gfxStateEnd();
    for (i = 0; i < w->rows; i++) {
        int x;
        gfxDrawBegin(6);
        switch (w->style) {
        case 3:
            break;
        case 1:
            gfxTextSetOffsetX(1, 2.0f);
            gfxTextSetOffsetY(0, 1.0f);
            break;
        case 2:
            gfxTextSetOffsetX(0, 2.0f);
            gfxTextSetOffsetY(1, 1.0f);
            break;
        case 4:
            gfxTextSetOffsetXColour(1, textColourGet(0x2A), 1.0f);
            gfxTextSetOffsetY(0, 1.0f);
            break;
        }
        x = w->x;
        if (lbl_804CB878.has(0x200000)) {
            x = screenXWidescreenAdjust(x);
        }
        gfxSetQuadPos(x, w->y + i * w->lineH - w->reveal);
        gfxSetColour(w->bright * w->col.r / 0xFF, w->bright * w->col.g / 0xFF, w->bright * w->col.b / 0xFF, w->col.a);
        gfxAppendText(w->lines[(w->head + i) % w->rows]->text);
        gfxDrawEnd();
    }
    gfxResetState();
}

