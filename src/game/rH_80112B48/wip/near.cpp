#include "game/names.h"
/* Near misses in region rH. Not compiled by anything; each comment says what is left.
 * They use the structs in map.h / unit.h and extern lists from their neighbours. */

/* supportEntryAddFromFe8: register swap only: count/e/found allocation */
void supportEntryAddFromFe8(void* a, void* b, u8 c) {

    int r = 0;
    int i;
    SupEnt* e = lbl_80412C18;
    int n = lbl_804CB80C;

    for (i = 0; i < n; i++, e++) {
        if ((a == e->a && b == e->b) || (a == e->b && b == e->a)) {
            r = 1;
            break;
        }
    }
    if (!r && n < 0x60) {
        e = &lbl_80412C18[n];
        e->a = a;
        e->b = b;
        e->c = c;
        lbl_804CB80C++;
    }
}

/* supportBonusIndexForPartner: v in r30 across subf; ours splits the live range */
int supportBonusIndexForPartner(SupData* p, int i) {
    int v = (s8)p->e[i].val;
    u8* a = personRecordByName(p->pid);
    v -= SupGet(a, p->e[i].pid);
    if ((s8)v > 4) {
        v = 4;
    }
    if ((s8)v < 0) {
        v = 0;
    }
    return v;
}

/* mapGridFlagOrWithNeighbours: add/lhz register swap only */
void mapGridFlagOrWithNeighbours(Map* m, s8 x, s8 y, u32 f) {
    FlagOr(m, x, y, f);
    if (x > 0) {
        FlagOr(m, x - 1, y, f & 0x222);
    }
    if (x < m->w - 1) {
        FlagOr(m, x + 1, y, f & 0x111);
    }
    if (y > 0) {
        FlagOr(m, x, y - 1, f & 0x444);
    }
    if (y < m->h - 1) {
        FlagOr(m, x, y + 1, f & 0x888);
    }
}

/* mapGridFlagClearWithNeighbours: add/lhz register swap only */
void mapGridFlagClearWithNeighbours(Map* m, s8 x, s8 y, u32 f) {
    FlagClr(m, x, y, f);
    if (x > 0) {
        FlagClr(m, x - 1, y, f & 0x222);
    }
    if (x < m->w - 1) {
        FlagClr(m, x + 1, y, f & 0x111);
    }
    if (y > 0) {
        FlagClr(m, x, y - 1, f & 0x444);
    }
    if (y < m->h - 1) {
        FlagClr(m, x, y + 1, f & 0x888);
    }
}

/* mapGridRangeBorderFlagsSet: second loop registers, row temp */
void mapGridRangeBorderFlagsSet(Map* m) {
    int i;
    int j;
    for (i = m->x0; i < m->x1; i++) {
        m->flags[(s8)i + (m->y0 << 6)] = (m->flags[(s8)i + (m->y0 << 6)] & ~0x808) | 0x80;
        m->flags[(s8)i + ((s8)(m->y1 - 1) << 6)] = (m->flags[(s8)i + ((s8)(m->y1 - 1) << 6)] & ~0x404) | 0x40;
    }
    for (j = m->y0; j < m->y1; j++) {
        int t = (s8)j << 6;
        m->flags[m->x0 + t] = (m->flags[m->x0 + t] & ~0x101) | 0x10;
        m->flags[(s8)(m->x1 - 1) + t] = (m->flags[(s8)(m->x1 - 1) + t] & ~0x202) | 0x20;
    }
}

/* mapGridEdgeFlagsInit: v register (r7, reused from m->w) */
void mapGridEdgeFlagsInit(Map* m) {
    int x;
    int y;
    for (y = 0; y < m->h; y++) {
        for (x = 0; x < m->w; x++) {
            u16 v;
            int a = x == 0 ? 0x10 : 1;
            int b = y == 0 ? 0x80 : 8;
            v = a | b;
            v = v | (x == m->w - 1 ? 0x20 : 2);
            v = v | (y == m->h - 1 ? 0x40 : 4);
            m->flags[(s8)x + ((s8)y << 6)] = v;
        }
    }
    wordFill8(m->border, 0xF000F0, 0x80);
}

/* bondCountForUnit: second loop e/temp registers swapped */
int bondCountForUnit(UnitH* u) {
    int n = 0;
    {
        PairEnt* e;
        for (e = lbl_804CB7E4; e->a; e++) {
            if (e->c == 1 && (u->ec == e->a || u->ec == e->b)) {
                n++;
            }
        }
    }
    {
        PairEnt* e = lbl_803EC418;
        int i;
        for (i = 0; i < lbl_804CB800; i++, e++) {
            if (e->c == 1 && (u->ec == e->a || u->ec == e->b)) {
                n++;
            }
        }
    }
    return n;
}

/* bondPartnerAt: second loop e/temp registers swapped */
void* bondPartnerAt(UnitH* u, int k) {
    int n = 0;
    {
        PairEnt* e;
        for (e = lbl_804CB7E4; e->a; e++) {
            if (e->c == 1 && (u->ec == e->a || u->ec == e->b)) {
                if (k == n++) {
                    if (u->ec == e->a) {
                        return e->b;
                    }
                    return e->a;
                }
            }
        }
    }
    {
        PairEnt* e = lbl_803EC418;
        int i;
        for (i = 0; i < lbl_804CB800; i++, e++) {
            if (e->c == 1 && (u->ec == e->a || u->ec == e->b)) {
                if (k == n++) {
                    if (u->ec == e->a) {
                        return e->b;
                    }
                    return e->a;
                }
            }
        }
    }
    return 0;
}

/* bondRecordAdd: second loop e/temp registers swapped */
void bondRecordAdd(void* a, void* b, u32 c, u8 d) {
    int n;
    int found = 0;
    {
        PairEnt* e;
        for (e = lbl_804CB7E4; e->a; e++) {
            if (e->c == c) {
                if ((a == e->a && b == e->b) || (a == e->b && b == e->a)) {
                    found = 1;
                    break;
                }
            }
        }
    }
    n = lbl_804CB800;
    {
        PairEnt* e = lbl_803EC418;
        int i;
        for (i = 0; !found && i < n; i++, e++) {
            if (e->c == c) {
                if ((a == e->a && b == e->b) || (a == e->b && b == e->a)) {
                    found = 1;
                    break;
                }
            }
        }
    }
    if (!found && n < 0x60) {
        PairEnt* e = &lbl_803EC418[n];
        e->a = a;
        e->b = b;
        e->c = c;
        e->d = d;
        lbl_804CB800++;
    }
}

/* mapRangeFillStep: register colouring only; same instructions */
void mapRangeFillStep(Map* m, u32 dir, int dx, int dy) {
    int t = (dir & 0xf) << 4;
    MapNode* n = m->head;
    u8 y0 = n->y;
    u8 x0 = n->x;
    int ny = dy + y0;
    int nx = dx + x0;
    int i = (s8)x0 + ((s8)y0 << 6);
    u16 f = m->flags[i];
    u16 c;
    int j;
    if (t & f) {
        return;
    }
    if (!(dir & f)) {
        return;
    }
    j = (s8)nx + ((s8)ny << 6);
    c = *(s16*)&m->cur[i] + 1;
    if (c >= m->cur[j]) {
        return;
    }
    if (c > m->limit) {
        return;
    }
    m->tail->x = nx;
    m->tail->y = ny;
    m->tail->dir = dir;
    m->tail->cost = c;
    m->tail++;
    m->count++;
    m->cur[j] = c;
    if (c >= m->unk2623C) {
        m->g4[j] = 1;
    }
}

/* unitGetExperience: TeamIs || chain is 3 words off; ours folds the contiguous compares */
u8 unitGetExperience(Unit* u) {
    if (*(u32*)gameDataSettingsPtr(lbl_803CAB38) & 3) {
        return 0xff;
    }
    if (u->team[8] == 1 || u->team[8] == 2 || u->team[8] == 3) {
        return 0xff;
    }
    return u->ff;
}

/* unitLevelForExpCalc: add into r3 then addi back to r31; ours adds in place */
u8 unitLevelForExpCalc(Unit* u) {
    int r = u->gauge;
    if (skillTableHasName(u->skills, lbl_804CA4E8)) {
        s8 v = u->gauge;
        if (v >= 30) {
            r += difficultyExpLevelBonusUpper();
        } else {
            BOOL m = 0;
            if (v >= 15 && v < 30) {
                m = 1;
            }
            if (m) {
                r += difficultyExpLevelBonusLower();
            }
        }
    } else if (skillTableHasName(u->skills, lbl_804CA4E4)) {
        int t = difficultyExpLevelBonusUpper();
        r = t + r + 0x28;
    } else if (skillTableHasName(u->skills, lbl_804CA4E0)) {
        int t = difficultyExpLevelBonusLower();
        r = t + r + 0x14;
    }
    if (r > 0xff) {
        r = 0xff;
    }
    if (r < 0) {
        r = 0;
    }
    return r;
}

/* unitTileDistance: abs: register order */
u8 unitTileDistance(Unit* a, Unit* b) {
    int dy = __abs(a->y - b->y);
    int dx = __abs(a->x - b->x);
    return dx + dy;
}

/* unitHeronBlissEffectId: r3/r4 swap in the inlined gauge check */
int unitHeronBlissEffectId(Unit* u) {
    if (!fn_80120CAC_i(u)) {
        return -1;
    }
    return HeroId(u, 0x42, 0x44, 0x43, 0x44);
}

/* unitHeronSorrowEffectId: r3/r4 swap in the inlined gauge check */
int unitHeronSorrowEffectId(Unit* u) {
    if (!fn_80120CAC_i(u)) {
        return -1;
    }
    return HeroId(u, 0x45, 0x47, 0x46, 0x47);
}

/* unitMeetsRequirement: only u (r29 vs r28) and promo swapped; u is reused as r */
BOOL unitMeetsRequirement(Unit* u, void* x) {
    u8* promo;
    promo = 0;
    if (skillTableHasName(u->skills, lbl_804CA4E8)) {
        promo = (u8*)u->job->promoted;
    }
    switch ((u8)idPrefixKindFromString(x)) {
    case 1: {
        Person* p = u->person;
        return p == personRecordByName(x);
    }
    case 2: {
        Job* j = u->job;
        BOOL r = 1;
        if (j != jobRecordByName(x)) {
            BOOL t = 0;
            if (promo && promo == jobRecordByName(x)) {
                t = 1;
            }
            if (!t) {
                r = 0;
            }
        }
        return r;
    }
    case 3: {
        u8 tbl[0x18];
        int i;
        if (convoyListForCurrentArmy() && itemListFindItemByName(convoyListForCurrentArmy(), x) >= 0) {
            return 1;
        }
        armyRelationTableBuild(tbl, 4);
        for (i = 1; i <= 0xfe; i++) {
            Unit* v = UnitGet(i);
            if (v->person && tbl[v->team[8]]) {
                if ((s8)unitIndexOfItem(v, itemRecordByName(x)) >= 0) {
                    return 1;
                }
            }
        }
        return 0;
    }
    case 9:
        return skillTableHasName(u->skills, x);
    case 10: {
        BOOL r = 0;
        if (classTagsHaveByName((u8*)u->job + 0xee, x) || (promo && classTagsHaveByName(promo + 0xee, x))) {
            r = 1;
        }
        return r;
    }
    }
    return 0;
}

/* unitFindGroupLeader: loop index / flags registers swapped */
Unit* unitFindGroupLeader(Unit* u) {
    u8 tbl[5];
    u32 f;
    int i;
    armyRelationTableBuild(tbl, 5);
    for (i = 1; i <= 0xfe; i++) {
        Unit* v = UnitGet(i);
        if (v->person) {
            u8* t = v->team;
            if (tbl[t[8]]) {
                f = v->flags10C;
                if ((f & 0x100) && !(f & 8) && t == u->team && u->fd == v->fd) {
                    return v;
                }
            }
        }
    }
    return 0;
}

/* unitFindTeamCommander: loop index / flags registers swapped */
Unit* unitFindTeamCommander(Unit* u) {
    u8 tbl[5];
    u32 f;
    int i;
    if (u->u117 == 0) {
        return 0;
    }
    armyRelationTableBuild(tbl, 0);
    for (i = 1; i <= 0xfe; i++) {
        Unit* v = UnitGet(i);
        if (v->person) {
            u8* t = v->team;
            if (tbl[t[8]]) {
                f = v->flags10C;
                if ((f & 0x4000000) && !(f & 8) && t == u->team && u->u117 == v->u117) {
                    return v;
                }
            }
        }
    }
    return 0;
}

/* databaseTerrainHashAll: hash char register order */
void databaseTerrainHashAll(void) {
    u8* t = terrainRecordById(0);
    u32* d = lbl_80413098;
    int i;
    for (i = 0; i < 0xc7; i++) {
        *d = StrHash(*(char**)t);
        d++;
        t += 0x10;
    }
}

/* databaseTerrainIdFind: hash char register order */
u8 databaseTerrainIdFind(const char* s) {
    return TerrainId(StrHash(s));
}

/* unitIsFasterThan: less-than idiom operands */
BOOL unitIsFasterThan(Unit* a, Unit* b) {
    int y = unitEffectiveSpeed(b);
    int x = unitEffectiveSpeed(a);
    return y > x;
}

/* unitCanJoinParty: name / table walker registers swapped (7 words) */
BOOL unitCanJoinParty(Unit* u) {
    u8* cfg = gameDataCurrentChapterRecord(&lbl_803CAB38);
    const char* name = lbl_80369010 + 0xa;
    if (flagGet(&lbl_803CAB38, name)) {
        return 0;
    }
    {
        BOOL r;
        switch (u->b380) {
        case 5:
        case 7:
        case 8:
        case 9:
        case 10:
            r = 1;
            break;
        default:
            r = 0;
            break;
        }
        if (r) {
            return 1;
        }
    }
    if (skillTableHasName(u->skills, lbl_804CA598)) {
        return 1;
    }
    return (((u8*)u->person)[0xe0] & (cfg[0x8e] & 0x1f)) != 0;
}

/* mapRouteCharToDirection: while(1) keeps a dead blr at the end; all other words equal */
void mapRouteCharToDirection(const char* s, u8* d) {
    while (1) {
        switch (*s) {
        case 0:
            *d = 0x40;
            return;
        case '4':
            *d = 1;
            break;
        case '8':
            *d = 8;
            break;
        case '6':
            *d = 2;
            break;
        case '2':
            *d = 4;
            break;
        }
        s++;
        d++;
    }
}

/* mapGridDiamondMask: loop index registers; hand abs for dy, __abs for dx */
void mapGridDiamondMask(Map* m, s8 cx, s8 cy, s8 r) {
    int y;
    int x;
    for (y = 0; (s8)y < m->h; y++) {
        int dy = (s8)y - cy;
        for (x = 0; (s8)x < m->w; x++) {
            int a = dy < 0 ? -dy : dy;
            if (__abs((s8)x - cx) + a <= r) {
                m->ter[2][x + (y << 6)] = 1;
            }
        }
    }
}

/* unitCompactItems: second loop registers, first loop uses add of an offset */
void unitCompactItems(Unit* u) {
    Inv t[7];
    itemSlotClearReturnSelf(&t[0]);
    itemSlotClearReturnSelf(&t[1]);
    itemSlotClearReturnSelf(&t[2]);
    itemSlotClearReturnSelf(&t[3]);
    itemSlotClearReturnSelf(&t[4]);
    itemSlotClearReturnSelf(&t[5]);
    itemSlotClearReturnSelf(&t[6]);
    {
        int n = 0;
        Inv* it = u->inv;
        int i;
        for (i = 0; i < 7; i++) {
            if (it->item) {
                itemSlotAssign(&t[n], it);
                n++;
                itemSlotClear(it);
            }
            it++;
        }
    }
    {
        Inv* it = t;
        int i;
        for (i = 0; i < 7; i++) {
            if (it->item == 0) {
                break;
            }
            itemSlotAttrsPtr(it);
            itemSlotAssign(&u->inv[(u8)i], it);
            it++;
        }
    }
    itemSlotDtor(&t[6], -1);
    itemSlotDtor(&t[5], -1);
    itemSlotDtor(&t[4], -1);
    itemSlotDtor(&t[3], -1);
    itemSlotDtor(&t[2], -1);
    itemSlotDtor(&t[1], -1);
    itemSlotDtor(&t[0], -1);
}

/* unitHasDropMarkedItem: needs lwzu: the source walks a pointer */
BOOL unitHasDropMarkedItem(Unit* u) {
    Inv* it;
    if (u->inv[0].item && u->inv[0].bit40) {
        return 1;
    }
    it = &u->inv[1];
    if (it[0].item && it[0].bit40) {
        return 1;
    }
    if (it[1].item && it[1].bit40) {
        return 1;
    }
    if (it[2].item && it[2].bit40) {
        return 1;
    }
    if (it[3].item && it[3].bit40) {
        return 1;
    }
    if (it[4].item && it[4].bit40) {
        return 1;
    }
    if (it[5].item && it[5].bit40) {
        return 1;
    }
    return 0;
}

/* unitRaiseWeaponRank: uses index*2 temp; needs mr r0,r3 argument copy */
BOOL unitRaiseWeaponRank(Unit* u, u8 i) {
    s16 old = unitWeaponRankAdjust(u, i, u->s2D4[i]);
    s16 now = unitWeaponRankAdjust(u, i, (s16)weaponExpNextRankThreshold(old));
    int a;
    int b;
    u->s2D4[i] = now;
    a = (s16)weaponExpToRankFloor(old);
    b = (s16)weaponExpToRankFloor(now);
    return a != b;
}

/* unitsLoadAll: loop index / off register order, g vs r */
void unitsLoadAll(void* r) {
    u8* g = saveGameBlockAddress();
    int n;
    {
        int off = 0;
        int i;
        for (i = 0; i < 0xb; i++) {
            armyListInit((u8*)lbl_804CB814 + off, (u8)i);
            off += 0xc;
        }
    }
    {
        int off = 0;
        int i;
        for (i = 0; i < 0xfe; i++) {
            unitRecordReset((Unit*)((u8*)lbl_804CB810 + off), i + 1);
            armyListAddBack(&lbl_804CB814[4], (Unit*)((u8*)lbl_804CB810 + off));
            off += 0x3f0;
        }
    }
    n = 0xfe;
    if (*(u32*)(g + 0xc) < 0xb) {
        n = 0x9f;
    }
    {
        int i;
        for (i = 0; i < n; i++) {
            armyListRemove(&lbl_804CB814[4], &lbl_804CB810[i]);
            if (!unitLoadFromStream(&lbl_804CB810[i], r)) {
                armyListAddBack(&lbl_804CB814[4], &lbl_804CB810[i]);
            }
        }
    }
    {
        int i;
        for (i = 0; i < 0xb; i++) {
            if (i != 4) {
                armyListBuildFromUnits(&lbl_804CB814[i]);
            }
        }
    }
    {
        int i;
        for (i = 0; i < n; i++) {
            Unit* u = &lbl_804CB810[i];
            if (u->prev == 0 && u->next == 0) {
                armyListAddBack(&lbl_804CB814[u->team[8]], u);
            }
        }
    }
}

/* unitsResetForChapter: only register order around the second loop */
void unitsResetForChapter(void) {
    Unit* u = lbl_804CB814[0].tail;
    int i;
    int off;
    while (u) {
        Unit* p = u->prev;
        unitChangeArmy(u, 5);
        u = p;
    }
    off = 0;
    for (i = 0; i < 0xfe; i++) {
        Unit* v = (Unit*)((u8*)lbl_804CB810 + off);
        if (v->person) {
            switch (v->team[8]) {
            case 0:
                break;
            case 1:
            case 2:
            case 3:
                armyListRemove(&lbl_804CB814[v->team[8]], v);
                unitRecordReset(v, -1);
                armyListAddBack(&lbl_804CB814[4], v);
            }
        }
        off += 0x3f0;
    }
    {
        u8 a[] = {5, 7, 8, 9, 10, 0xff};
        u8 tbl[0xb];
        memset(tbl, (u8)lbl_804CA710, 0xb);
        SideSet(tbl, a);
        for (i = 1; i <= 0xfe; i++) {
            Unit* v = UnitGet(i);
            if (v->person && tbl[v->team[8]]) {
                unitSetTilePosition(v, 0, 0);
            }
        }
    }
    armyListInit(&lbl_804CB814[0], 0);
    armyListInit(&lbl_804CB814[1], 1);
    armyListInit(&lbl_804CB814[2], 2);
    armyListInit(&lbl_804CB814[3], 3);
}

/* unitSupportIndexOfPerson: person->dc reloaded in the loop by the original; ours hoists it */
s8 unitSupportIndexOfPerson(Unit* u, void* pid) {
    Person* p = u->person;
    int r = -1;
    int i;
    for (i = 0; i < SupCount(p); i++) {
        if (SupAt(p, i) == pid) {
            return (s8)i;
        }
    }
    return r;
}

/* unitSupportIndexOfUnit: person->dc reloaded in the loop by the original; ours hoists it */
s8 unitSupportIndexOfUnit(Unit* a, Unit* b) {
    return SupIdx(a->person, b->person);
}

/* unitSupportAtThreshold: registers and return layout of the inlined support check */
BOOL unitSupportAtThreshold(Unit* u, int i) {
    SupCfg* c;
    SupData* d;
    SupItem* e;
    u8 v;
    if (i < 0) {
        return 0;
    }
    d = SupOf(u->person);
    if (d == 0) {
        return 0;
    }
    c = lbl_804CB808;
    e = &d->e[i];
    if (e == 0) {
        return 0;
    }
    v = SupVal(u, i);
    if (v == c->lv[0] || v == c->lv[1] || v == c->lv[2]) {
        return 1;
    }
    return 0;
}

/* unitSupportPartnerAt: all words equal; ours has a dead blr after the tail call */
Unit* unitSupportPartnerAt(Unit* u, int i) {
    if (i < 0) {
        return 0;
    }
    return unitFindByPersonId(SupPid(u, i));
}

/* cameraSetZoomTier: clrlwi r4,r4 in place */
void cameraSetZoomTier(Cam* c, int m) {
    c->mode = m = m & 3;
    c->a.z = c->v4();
}

/* unitExpUntilLevelCap: second switch comparison order (8 words) */
int unitExpUntilLevelCap(Unit* u) {
    switch (*(u32*)gameDataSettingsPtr(&lbl_803CAB38) & 3) {
    case 1:
        return 0;
    case 2:
        return 0x64;
    }
    if (u->hp == 0) {
        return 0;
    }
    switch (u->team[8]) {
    case 0:
        break;
    case 1:
        return 0;
    case 2:
    case 3:
        return 0x64;
    case 4:
        break;
    }
    if (unitGetExperience(u) == 0xff) {
        return 0;
    }
    {
        s8 g;
        int m = (u->job->fb - 1) * 100;
        int v;
        if (CanPromote(u)) {
            m += 100;
        }
        {
            int e;
            g = u->gauge;
            e = unitGetExperience(u);
            v = m - (e + (g - 1) * 100);
        }
        if (v < 0) {
            v = 0;
        }
        return v;
    }
}

/* unitFindNearbyDaunters: abs sum operand order, same as unitTileDistance */
int unitFindNearbyDaunters(Unit* u, Unit** out) {
    u8 tbl[0xb];
    Unit* v;
    Unit** w = out;
    int n = 0;
    int i;
    armyRelationTableBuild(tbl, 3);
    for (i = 1; i <= 0xfe; i++) {
        v = UnitGet(i);
        if (v->person && tbl[v->team[8]]) {
            u8 d = __abs(u->y - v->y) + __abs(u->x - v->x);
            if (d <= 3 && d >= 1 && HAS(v, lbl_804CA6B8) && armyRelation(u->team, v->team) == 1) {
                if (out) {
                    *w = v;
                }
                w++;
                n++;
            }
        }
    }
    return n;
}

/* unitGetFaceId: pool r31 / person r30 registers swapped; instructions otherwise equal */
char* unitGetFaceId(Unit* u) {
    char* pool;
    char* r;
    Person* p;
    pool = lbl_80369088;
    r = 0;
    p = u->person;
    if (p == personRecordByName(pool + 0xa)) {
        if (HAS(u, lbl_804CA4E4)) {
            r = pool + 0x12;
        } else if (HAS(u, lbl_804CA4E0)) {
            r = *(char**)((u8*)u->person + 0x10);
        }
    } else {
        p = u->person;
        if (p == personRecordByName(pool + 0x1b)) {
            if (HAS(u, lbl_804CA4E4)) {
                r = pool + 0x27;
            } else if (HAS(u, lbl_804CA4E0)) {
                r = pool + 0x34;
            } else {
                r = *(char**)((u8*)u->person + 0x10);
            }
        } else {
            p = u->person;
            if (p == personRecordByName(pool + 0x41)) {
                if (HAS(u, lbl_804CA4E4)) {
                    r = pool + 0x4b;
                } else if (HAS(u, lbl_804CA4E0)) {
                    r = *(char**)((u8*)u->person + 0x10);
                }
            } else {
                p = u->person;
                if (p == personRecordByName(pool + 0x56)) {
                    if (HAS(u, lbl_804CA5A8)) {
                        r = pool + 0x62;
                    } else {
                        r = *(char**)((u8*)u->person + 0x10);
                    }
                } else {
                    p = u->person;
                    if (p == personRecordByName(pool + 0x6f)) {
                        if (HAS(u, lbl_804CA5A8)) {
                            r = pool + 0x77;
                        } else {
                            r = *(char**)((u8*)u->person + 0x10);
                        }
                    } else {
                        r = *(char**)((u8*)u->person + 0x10);
                    }
                }
            }
        }
    }
    return r;
}

/* mapGridFlagOrWithNeighbours: add/lhz register swap only (5 places); statement forms tried: 7 */
void mapGridFlagOrWithNeighbours(Map* m, s8 x, s8 y, u32 f) {
    FlagOr(m, x, y, f);
    if (x > 0) {
        FlagOr(m, x - 1, y, f & 0x222);
    }
    if (x < m->w - 1) {
        FlagOr(m, x + 1, y, f & 0x111);
    }
    if (y > 0) {
        FlagOr(m, x, y - 1, f & 0x444);
    }
    if (y < m->h - 1) {
        FlagOr(m, x, y + 1, f & 0x888);
    }
}

/* mapGridFlagClearWithNeighbours: add/lhz register swap only (5 places); statement forms tried: 7 */
void mapGridFlagClearWithNeighbours(Map* m, s8 x, s8 y, u32 f) {
    FlagClr(m, x, y, f);
    if (x > 0) {
        FlagClr(m, x - 1, y, f & 0x222);
    }
    if (x < m->w - 1) {
        FlagClr(m, x + 1, y, f & 0x111);
    }
    if (y > 0) {
        FlagClr(m, x, y - 1, f & 0x444);
    }
    if (y < m->h - 1) {
        FlagClr(m, x, y + 1, f & 0x888);
    }
}

