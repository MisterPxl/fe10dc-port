#include "game/names.h"
/* scriptUnitMovePos: ['DIFF scriptUnitMovePos: 15 of 110 words differ'] */
int scriptUnitMovePos(int id, int ax, int ay) {
    u16 fl;
    Unit* u = UnitId(id);
    void* path;
    s8 x;
    s8 y;
    if (u == 0 || u->person == 0) {
        return 0;
    }
    if (unitIsScriptMovable(u) == 0) {
        return 0;
    }
    fl = OptFlags();
    x = ax;
    y = ay;
    path = unitRouteToFreeTile(u, &x, &y, 0, 0);
    if (path) {
        unitSetTilePosition(u, (s8)*(u8*)&x, (s8)*(u8*)&y);
        if (lbl_804CB700 & 0x8001) {
            unitAnimModeApply(u, OptX38());
            unitTurnByDirection(u, fl & 0xF, 0, 0, 0);
            unitMapPositionRefresh(u);
        } else {
            muWalkSpawnForPath(u, path, fl, Get30());
        }
    }
    mapUnitsAndFogRefresh(&lbl_803EC898);
    return 1;
}

/* scriptUnitMoveParseInt: ['DIFF scriptUnitMoveParseInt: 2 of 26 words differ'] */
int scriptUnitMoveParseInt(const char** ps, int def) {
    const char* s = *ps;
    int v = 0;
    while (*s) {
        if (*s == ',') {
            s++;
            break;
        }
        if (*s == '*') {
            v = def;
        }
        if (*s >= '0' && *s <= '9') {
            v *= 10;
            v += *s;
            v -= '0';
        }
        s++;
    }
    *ps = s;
    return v;
}

/* scriptUnitMoveRoute: ['DIFF scriptUnitMoveRoute: 15 of 116 words differ'] */
int scriptUnitMoveRoute(int id, const char* s) {
    int fl;
    Unit* u = UnitId(id);
    u8* o;
    int x;
    int y;
    u8 buf[0x100];
    if (u == 0 || u->person == 0) {
        return 0;
    }
    if (unitIsScriptMovable(u) == 0) {
        return 0;
    }
    fl = OptFlags() | 0x400;
    {
        x = u->x;
        y = u->y;
        o = buf + 2;
        buf[0] = x;
        buf[1] = y;
        while (*s) {
            x = scriptUnitMoveParseInt(&s, x);
            y = scriptUnitMoveParseInt(&s, y);
            o[0] = x;
            o[1] = y;
            o += 2;
        }
        *o = 0x40;
        unitSetTilePosition(u, (s8)x, (s8)y);
    }
    if (lbl_804CB700 & 0x8001) {
        unitAnimModeApply(u, OptX38());
        unitTurnByDirection(u, fl & 0xF, 0, 0, 0);
        unitMapPositionRefresh(u);
    } else {
        muWalkSpawnForPath(u, buf, fl, Get30());
    }
    mapUnitsAndFogRefresh(&lbl_803EC898);
    return 1;
}

/* scriptUnitRotate: ['DIFF scriptUnitRotate: 37 of 149 words differ'] */
int scriptUnitRotate(int id, int dir, int dur) {
    Unit* u = UnitId(id);
    int a;
    UNIT_CHECK(u)
    switch ((u8)dir) {
    case 4:
        a = 0;
        break;
    case 6:
        a = 0x2D;
        break;
    case 2:
        a = 0x5A;
        break;
    case 10:
        a = 0x87;
        break;
    case 8:
        a = 0xB4;
        break;
    case 9:
        a = 0xE1;
        break;
    case 1:
        a = 0x10E;
        break;
    case 5:
        a = 0x13B;
        break;
    default:
        a = 0;
        break;
    }
    dur = TurnFrames(u, a, dur);
    dir = 0;
    if (TurnSnap(u)) {
        dir |= 1;
    }
    if ((lbl_804CB700 & 0x8001) || dur == 0) {
        unitTurnAnimStart(u, 0, dir, 0, a);
    } else {
        unitTurnAnimStart(u, dur, dir, Get30(), a);
    }
    return 1;
}

/* scriptUnitPosRotate: ['DIFF scriptUnitPosRotate: 19 of 141 words differ'] */
int scriptUnitPosRotate(int id, int x, int y, int dur) {
    Unit* u = UnitId(id);
    UNIT_CHECK(u)
    y = unitHeadingToPoint(u, 0.5f + x, 0.5f + y);
    dur = TurnFrames(u, y, dur);
    x = 0;
    if (TurnSnap(u)) {
        x |= 1;
    }
    if ((lbl_804CB700 & 0x8001) || dur == 0) {
        unitTurnAnimStart(u, 0, x, 0, y);
    } else {
        unitTurnAnimStart(u, dur, x, Get30(), y);
    }
    return 1;
}

/* scriptUnitAngleRotate: ['DIFF scriptUnitAngleRotate: 17 of 123 words differ'] */
int scriptUnitAngleRotate(int id, int a, int dur) {
    int fl;
    Unit* u = UnitId(id);
    UNIT_CHECK(u)
    dur = TurnFrames(u, a, dur);
    fl = 0;
    if (TurnSnap(u)) {
        fl |= 1;
    }
    if ((lbl_804CB700 & 0x8001) || dur == 0) {
        unitTurnAnimStart(u, 0, fl, 0, a);
    } else {
        unitTurnAnimStart(u, dur, fl, Get30(), a);
    }
    return 1;
}

/* scriptUnitAnimEx: ['DIFF scriptUnitAnimEx: 10 of 117 words differ'] */
int scriptUnitAnimEx(int id, int s, int scale, int dur, int x) {
    int k;
    Unit* u = UnitId(id);
    f32 f;
    void* q;
    UNIT_CHECK(u)
    if (s) {
        if ((u32)s < 0x64) {
            return 0;
        }
        k = animModeIndexByName((const char*)s);
    } else {
        k = unitAnimLowHpModeCheck(u);
    }
    if (unitAnimRecordHasSlot(u, k) == 0) {
        return 0;
    }
    if (scale < 0) {
        scale = 100;
    }
    f = scale / 100.0f;
    if (lbl_804CB700 & 0x8001) {
        dur = 0;
    } else if (dur < 0) {
        dur = 0x10;
    } else {
        dur = dur / 16.666666f;
    }
    q = 0;
    if (dur) {
        q = Get30();
    }
    unitAnimRecordSpawn(u, k, dur, x, q, f);
    return 1;
}

/* scriptSetFog: ['DIFF scriptSetFog: 7 of 39 words differ'] */
int scriptSetFog(int a, int b, int c, u8 r, u8 g, u8 bl) {
    void* m = sceneryRootGet();
    if (m == 0) {
        return 0;
    }
    {
        UColor col = {r, g, bl, 0xFF};
        MapTint(a, b, c, col);
    }
    sceneryFogApply(m);
    SceneDirty();
    return 1;
}

/* scriptInstantSetMapCamera: ['DIFF scriptInstantSetMapCamera: 4 of 60 words differ'] */
int scriptInstantSetMapCamera(int a, int b, int c) {
    FCam* m = cameraGetActive();
    if (m == 0) {
        return 0;
    }
    if (a <= -10000) {
        a = 0;
    }
    if (b <= -10000) {
        b = 0x28;
    }
    if (c <= -10000) {
        c = 0x10;
    }
    {
        m->f4 = m->f10 = a;
        m->f8 = m->f14 = b;
    }
    cameraSnapDistance(m, c);
    cameraClassifyZoomTier(m);
    cameraSnapFocusAndEye();
    return 1;
}

/* scriptRoofOpen: ['DIFF scriptRoofOpen: 16 of 93 words differ'] */
int scriptRoofOpen(int x, int y) {
    void* m = sceneryRootGet();
    if (m == 0) {
        return 0;
    }
    if (lbl_804CB700 & 0x8001) {
        void* mm = sceneryRootGet();
        if (mm) {
            void* e = sceneryFindEntryByFlags(mm, x, y, 0x800, 0x10);
            if (e) {
                mapObjFindOrInsert(lbl_803CB770, (s8)x, (s8)y, 0x22, 0);
                NotifyOpen(e);
                sceneryRefreshTerrainAfterChange(mm, 1);
                unitsRefreshMapPositionsActiveArmies();
            }
        }
        return 0;
    }
    {
        TileEv* e = (TileEv*)sceneryFindEntryByFlags(m, x, y, 0x800, 0x10);
        if (e == 0) {
            return 0;
        }
        buildRoofOpenStart(e, eventParentGet());
        mapObjFindOrInsert(lbl_803CB770, e->x, (s8)*(u8*)&e->y, 0x22, 0);
    }
    SceneDirty();
    return 1;
}

/* scriptRoofClose: ['DIFF scriptRoofClose: 16 of 91 words differ'] */
int scriptRoofClose(int x, int y) {
    void* m = sceneryRootGet();
    if (m == 0) {
        return 0;
    }
    if (lbl_804CB700 & 0x8001) {
        void* mm = sceneryRootGet();
        if (mm) {
            void* e = sceneryFindEntryByFlags(mm, x, y, 0x800, 0x10);
            if (e) {
                mapObjRemoveAt(lbl_803CB770, (s8)x, (s8)y, 0x22);
                NotifyClose(e);
                sceneryRefreshTerrainAfterChange(mm, 1);
                unitsRefreshMapPositionsActiveArmies();
            }
        }
        return 0;
    }
    {
        TileEv* e = (TileEv*)sceneryFindEntryByFlags(m, x, y, 0x800, 0x10);
        if (e == 0) {
            return 0;
        }
        buildRoofCloseStart(e, eventParentGet());
        mapObjRemoveAt(lbl_803CB770, e->x, (s8)*(u8*)&e->y, 0x22);
    }
    SceneDirty();
    return 1;
}

/* scriptSetMapLamp: ['DIFF scriptSetMapLamp: 9 of 50 words differ'] */
int scriptSetMapLamp(int v) {
    int off;
    MapCtl2* m = (MapCtl2*)sceneryRootGet();
    int i;
    if (m == 0) {
        return 0;
    }
    i = 0;
    off = 0;
    v = (u8)((-v | v) >> 31);
    for (; i < m->n; off += 0xD0, i++) {
        u8* e = m->tiles + off;
        if (((u32*)*(u32**)(e + 0x10))[0xB8 / 4] & 0x10000000) {
            sceneryEntrySetLampLevel(e, v, 0);
        }
    }
    sceneryLampLightingUpdate(m);
    sceneryLightsInit(m);
    sceneryApplyWeather(m);
    return 1;
}

/* scriptBuildDestruction: ['DIFF scriptBuildDestruction: 13 of 48 words differ'] */
int scriptBuildDestruction(int x, int y) {
    void* m = sceneryRootGet();
    TileEv* e;
    if (m == 0) {
        return 0;
    }
    e = (TileEv*)sceneryFindAtFlagged(m, x, y, 0x40000, 0x10);
    if (e == 0) {
        return 0;
    }
    y = -1;
    x = e->x;
    {
        int ey = e->y;
        if (lbl_804CB700 & 0x8001) {
            y = 0;
        }
        buildDestructionProcSpawn(x, ey, y, eventParentGet());
    }
    SceneDirty();
    return 1;
}

/* scriptEffectUnit: ['DIFF scriptEffectUnit: 19 of 102 words differ'] */
int scriptEffectUnit(u32 id, int uid, int t, const char* s) {
    ObjH* o = (ObjH*)ObjGet(id);
    Unit* u;
    int k;
    if (o == 0) {
        return 0;
    }
    u = UnitId(uid);
    UNIT_CHECK(u)
    k = -1;
    if (s && s[0]) {
        k = unitModelFindBone(u, s);
        if (k < 0) {
            k = unitModelBoneIndex(u, s);
        }
    }
    if (k < 0) {
        effectAimAtUnit(o, u);
        effectSetAngleYOrRandom(o, 0.015625f * ((UX*)u)->hC4);
    } else {
        o->d->o9C = effectFollowUnitBoneStep;
        effectSetSlotAlt(o, 0, u);
        effectSetSlot(o, 1, k);
        effectSetSlot(o, 2, t);
    }
    return 1;
}

/* scriptEffectLoop: ['DIFF scriptEffectLoop: 15 of 52 words differ'] */
int scriptEffectLoop(u32 id, int v) {
    ObjH* o = (ObjH*)ObjGet(id);
    if (o == 0) {
        return 0;
    }
    {
        u32* q;
        u32* p;
        p = o->d->o0;
        q = &o->d->fl18;
        if (v) {
            if (q) {
                *q |= 4;
            }
            if (p) {
                *p |= 0x18;
            }
        } else {
            if (q) {
                *q &= ~4;
            }
            if (p) {
                *p &= ~0x18;
            }
        }
    }
    return 1;
}

