#include "game/names.h"
/* effectActorUnitCentrePos: ['DIFF effectActorUnitCentrePos: 33 of 46 words differ'] */
Vec effectActorUnitCentrePos(Sel* s) {
    Vec v = {0.0f, 0.0f, 0.0f};
    Actor* a = SelActor(s);
    if (a) {
        v = unitModelCentrePosition(a);
    } else {
        v = effectActorUnitPosition(s);
    }
    return v;
}

/* unitScreenCentre: ['DIFF unitScreenCentre: 33 of 56 words differ'] */
Vec unitScreenCentre(Sel* s) {
    Vec r = effectActorUnitCentrePos(s);
    gCameraProjectPoint(0, &r, &r);
    return r;
}

/* procOnBtCameraEnd: ['DIFF procOnBtCameraEnd: 7 of 36 words differ'] */
void procOnBtCameraEnd(CamProc* p) {
    Cam* c = cameraGetActive();
    c->f8 = p->f30;
    cameraSetZoomTier(c, p->o60);
    c->f68 = 3.0f;
    {
        Vec a = {0.0f, 0.0f, 0.0f};
        CamV(c, a);
    }
    cameraUnlock();
    lbl_804CB742 = 0x10;
}

/* onBtTileOverlayDraw: ['DIFF onBtTileOverlayDraw: 65 of 90 words differ'] */
void onBtTileOverlayDraw(RingProc* p) {
    int y;
    mapTileQuadDrawSetup();
    gfxSetBlendModeCached(1, 4, 5, 0);
    {
        Color c = p->col;
        c.a = lerpPingPongFloat(p->d, p->t, 0.0f, p->col.a);
        for (y = p->cy - p->r; y <= p->cy + p->r; y++) {
            int x;
            for (x = p->cx - p->r; x <= p->cx + p->r; x++) {
                if (fn_8028DB44(y - p->cy) + fn_8028DB44(x - p->cx) <= p->r) {
                    if (mapCellIsOutside(&lbl_803EC898, (s8)x, (s8)y) == 0) {
                        if (!(mapCellTerrainRecord(&lbl_803EC898, (s8)x, (s8)y)[2][7] & 1)) {
                            mapTileQuadDrawUniform(x, y, c);
                        }
                    }
                }
            }
        }
    }
    gSceneDrawPassSet(-1);
}

/* triangleAttackEffectStart: ['DIFF triangleAttackEffectStart: 8 of 86 words differ'] */
int triangleAttackEffectStart(void* p) {
    Glob* g = (Glob*)lbl_803C8E80;
    u32 u[4];
    int i;
    if (!(g->fl & 0x1000)) {
        return 0;
    }
    u[0] = g->u3F0;
    u[1] = g->u15F0;
    u[2] = g->u15F4;
    u[3] = g->u890;
    if (u[0] == 0) {
        return 0;
    }
    if (u[1] == 0) {
        return 0;
    }
    if (u[2] == 0) {
        return 0;
    }
    if (u[3] == 0) {
        return 0;
    }
    for (i = 0; i < 3; i++) {
        void* q;
        unitTurnTowardUnit(u[i], u[3], 0x18, 0, p);
        q = effectSpawnByName(lbl_8036651C + 0x3A, p);
        if (q) {
            effectAimAtPair(q, u[i], u[3]);
        }
    }
    ChatMsg((Glob*)lbl_803C8E80, messageTextResolve(lbl_8036651C + 0x47));
    triangleAttackTalkOpen(p);
    return 1;
}

