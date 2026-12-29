#include "game/names.h"
/* Near misses from round 12. Fragments: each needs the declarations of the file named. */

/* scriptGetTime (from ../fn_8009A720.cpp): 1 of 19 words: want fmuls f0,f1,f0 (same open puzzle as scriptFRAME2MSEC). Needs gameTimeCounterGet. */
int scriptGetTime(void)
{
    return (int)(16.666666f * gameTimeCounterGet());
}

/* kind1NodeFlagSpawn (from ../fn_8009E900.cpp): 22 of 175 words: volatile registers in the unit loop only (want unit r8, table r9, id r10). Uses clearUnitFlags and evAny from ../fn_8009E900.cpp history below. */
int kind1NodeFlagSpawn(void* parent)
{
    if (!evAny(1)) {
        return 0;
    }
    if (flagGet(&lbl_803CAB38, lbl_80364B30 + 0x23)) {
        return 0;
    }
    moveLimitViewStop();
    infoPanelsFadeOut();
    clearUnitFlags();
    mapUnitsAndFogRefresh(lbl_803EC898);
    armyTeamBytesSet((u8*)&lbl_803CAB38 + 0x134, 0);
    armyTeamBytesSet((u8*)&lbl_803CAB38 + 0x13c, 3);
    achievementListBuild();
    return evRun(parent, 1, eventFlagBitFromNodeName);
}

/* kind2NodeMatchSpawn (from ../fn_8009E900.cpp): 22 of 122 words: same unit loop as kind1NodeFlagSpawn. */
int kind2NodeMatchSpawn(void* parent)
{
    if (!evAny(2)) {
        return 0;
    }
    moveLimitViewStop();
    infoPanelsFadeOut();
    clearUnitFlags();
    mapUnitsAndFogRefresh(lbl_803EC898);
    armyTeamBytesSet((u8*)&lbl_803CAB38 + 0x134, 0);
    armyTeamBytesSet((u8*)&lbl_803CAB38 + 0x13c, 3);
    return evRun(parent, 2, eventFlagBitFromNodeName);
}

/* conversationNodeSpawn (from ../fn_800A04C8.cpp): 3 of 97 words: counter wants r29, ours r28. Inputs from ../fn_800A04C8.cpp. */
void conversationNodeSpawn(int n, void* parent)
{
    /*P*/
    u8* p;
    void* proc;
    u32 h;
    const char* name;
    int i;
    FlagTable* q;
/*E*/
    p = evNth(n);
    lbl_803E50B0.e = 0;
    proc = spriteCreateActive(lbl_80381B80, parent);
    flagClrBit(&lbl_803CAB38, flagFind(&lbl_803CAB38, lbl_80364B30));
    lbl_804CB700 &= ~1;
    ((RunBits*)&lbl_804CB700)->b4 = 0;
    *(void**)(scriptVmGetCurrent() + 0x20) = proc;
    scriptVmPushFrame(scriptVmGetCurrent(), p);
    scriptVmRunAndPop(scriptVmGetCurrent());
    if (scriptVmStatus() == 0) {
        u8* c = scriptVmGetCurrent();
        u8 z = 0;
        *(int*)(c + 0x20) = z;
        lbl_803C8DA0[0xa1] = z;
        nodeDestroy(proc);
    }
}

/* kind19NodeMatchTest (from ../fn_800A04C8.cpp): 2 of 149 words: id wants r28, ours r27. */
int kind19NodeMatchTest(u8* p)
{
    void* id;
    char* name = scriptNodeStringAt(p, *(u16*)(p + 0x1a));
    if (name != NULL && *name != 0) {
        if (flagHas(&lbl_803CAB38, (const char*)name)) {
            if (flagGet(&lbl_803CAB38, (const char*)name)) {
                return 0;
            }
        } else if (residentSymbolFind(name)) {
            scriptVmPushWord(scriptVmGetCurrent(), lbl_803E50B0.a);
            scriptVmPushWord(scriptVmGetCurrent(), lbl_803E50B0.b);
            if (!scriptVmLoadByName(scriptVmGetCurrent(), name)) {
                return 0;
            }
        } else {
            return 0;
        }
    }
    if (*(s16*)(p + 0x16) >= 0 && lbl_803E50B0.a != *(s16*)(p + 0x16)) {
        return 0;
    }
    if (*(s16*)(p + 0x18) >= 0 && lbl_803E50B0.b != *(s16*)(p + 0x18)) {
        return 0;
    }
    id = *(void**)(lbl_803CA870.a + 0xec);
    if (id != personRecordByName(scriptNodeStringAt(p, *(u16*)(p + 0x14)))) {
        return 0;
    }
    return 1;
}

/* kind19NodeSpawn (from ../fn_800A04C8.cpp): 6 of 67 words: volatile registers for the first three stores (want s8 value r6, base r7, zero r9). */
int kind19NodeSpawn(void* parent, int a, int b)
{
    EvProc* q;
    evSet13(a, b);
    if (!evAny13()) {
        return 0;
    }
    evSet13x(a, b);
    q = (EvProc*)spriteCreateActive(lbl_80381BD4, parent);
    q->kind = 0x13;
    q->cond = kind19NodeMatchTest;
    return 1;
}

/* inputIdleTimerUpdate (from ../fn_80089AA8.cpp): 6 of 32 words: volatile registers around the -(b == a) mask. */
void inputIdleTimerUpdate(void)
{
    int a = lbl_804CB5B8->v1C();
    int b = lbl_804CB5B8->v24();
    lbl_804CB5E0 = -(b == a) & (lbl_804CB5E0 + 1);
    if ((int)lbl_804CB5E0 >= 0x3c) {
        lbl_804CA3C8 = 0;
    }
}

/* streamReadU64 (from ../fn_80089AA8.cpp): 59 of 60 words, size 0xFC vs 0xF0: the u64 sum shape is not found yet (original starts addc rN,zero,zero). */
s64 streamReadU64(MemStream* s)
{
    s64 a = (s64)sGet(s) << 56;
    a += (s64)sGet(s) << 48;
    a += (s64)sGet(s) << 40;
    a += (s64)sGet(s) << 32;
    a += (s64)sGet(s) << 24;
    a += (s64)sGet(s) << 16;
    a += (s64)sGet(s) << 8;
    return a + sGet(s);
}

/* streamReadStringPtr (from ../fn_80089AA8.cpp): 2 instructions: want blt L; b M; L: for the n < 0 test, ours bge M. */
char* streamReadStringPtr(MemStream* s, int n)
{
    char* r = (char*)s->cur;
    if (n >= 0) {
    } else {
        n = strlen(r) + 1;
    }
    s->cur += n;
    return r;
}

/* textWidestLine (from ../fn_80089AA8.cpp): 8 to 13 of 106 words: glyph table wants r8 and mid r4. */
int textWidestLine(const char* s)
{
    /*P*/
    SysFont* f;
    int max;
    int cur;
    const char* p;
    int d;
    int n;
    Glyph* tbl;
    int half;
    Glyph* first;
    Glyph* end;
    u32 code;
/*E*/
    max = 0;
    cur = 0;
    f = &lbl_804CB5E8;
    p = s;
    while (*p != 0) {
        if (*p == 10) {
            if (max < cur) {
                max = cur;
            }
            cur = 0;
            p++;
            continue;
        }
        if ((u16)fn_8031C044() != 1) {
            code = *(u8*)p;
            p++;
        } else {
            d = 0;
            if ((u16)fn_8031C044() == 1) {
                d = isDbcs((u8*)p);
            }
            if (d == 0) {
                code = *(u8*)p;
                p++;
            } else {
                code = *(u16*)p;
                p += 2;
            }
        }
        tbl = lbl_804CB5E8.glyphs;
        end = tbl + f->count;
        first = tbl;
        n = end - first;
        while (n > 0) {
            half = n / 2;
            Glyph* mid = first + half;
            if (mid->code < code) {
                first = mid + 1;
                n -= half + 1;
            } else {
                n = half;
            }
        }
        if (end == first || first->code != code) {
            first = tbl;
        }
        cur += first->width;
    }
    if (max < cur) {
        max = cur;
    }
    return max;
}

