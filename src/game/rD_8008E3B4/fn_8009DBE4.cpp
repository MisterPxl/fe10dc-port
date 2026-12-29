#include "game/names.h"
/* Support partner list for a unit, from the script's kind 8 entries. */
#include "game/rD_8008E3B4/evflags.h"

extern "C" {

u8* scriptVmGetCurrent(void);
u8* scriptNodeNext(void* p);
int scriptVmLoadByName(void* ctx, void* v);
void* personRecordByName(void* x);
u8* unitFindByPersonId(void* pid);
int unitIsScriptMovable(void* u);
int unitIsHiddenInFog(void* u);
int unitIsUnderScenery(void* u);

#pragma push
#pragma use_lmw_stmw on
int talkPartnersCollect(u8* unit, u8** out, int n, int mode)
{
    /*P*/
    char* name;
    int count;
    u8* p;
    u8* other;
    int i;
/*E*/
    count = 0;
#if TARGET_PC   /* the result slots are 32-bit (unit list row LStat.a, 2 x u32) */
    for (i = 0; i < n; i++) {
        ((u32*)out)[i] = 0;
    }
#else
    for (i = 0; i < n; i++) {
        out[i] = NULL;
    }
#endif
    p = scriptNodeNext(NULL);
    while (p != NULL) {
        if ((int)p[0xc] == 8) {
#if TARGET_PC
            name = ((char*)fe10_p32(*(u32*)(((u8*)fe10_p32(*(u32*)(p + 8))) + 0x24))) + *(u16*)(p + 0x1a);
#else
            name = *(char**)(*(u8**)(p + 8) + 0x24) + *(u16*)(p + 0x1a);
#endif
            if (name != NULL && *name != 0) {
                if (flagHas(&lbl_803CAB38, (const char*)name)) {
                    if (!flagGet(&lbl_803CAB38, (const char*)name)) {
                        goto go;
                    }
                    goto next;
                } else if (!scriptVmLoadByName(scriptVmGetCurrent(), name)) {
                    goto next;
                }
            }
        go:
            {
#if TARGET_PC
                void* a = personRecordByName(((char*)fe10_p32(*(u32*)(((u8*)fe10_p32(*(u32*)(p + 8))) + 0x24))) + *(u16*)(p + 0x14));
#else
                void* a = personRecordByName(*(char**)(*(u8**)(p + 8) + 0x24) + *(u16*)(p + 0x14));
#endif
#if TARGET_PC
                void* b = personRecordByName(((char*)fe10_p32(*(u32*)(((u8*)fe10_p32(*(u32*)(p + 8))) + 0x24))) + *(u16*)(p + 0x16));
#else
                void* b = personRecordByName(*(char**)(*(u8**)(p + 8) + 0x24) + *(u16*)(p + 0x16));
#endif
#if TARGET_PC
                void* pid = ((void*)fe10_p32(*(u32*)(unit + 0xec)));
#else
                void* pid = *(void**)(unit + 0xec);
#endif
                void* m;
                if (pid == a) {
                    m = b;
                } else {
                    if (*(s16*)(p + 0x18) == 0 || pid != b) {
                        goto next;
                    }
                    m = a;
                }
                other = unitFindByPersonId(m);
            }
            if (other != NULL) {
                if (mode) {
                    if (!unitIsScriptMovable(other)) {
                        goto next;
                    }
                    if (unitIsHiddenInFog(other)) {
                        goto next;
                    }
                    if (!unitIsUnderScenery(other)) {
                        goto app;
                    }
                    goto next;
                }
#if TARGET_PC
                else if ((((u8*)fe10_p32(*(u32*)(other + 0xf4))))[8] == 6)
#else
                else if ((*(u8**)(other + 0xf4))[8] == 6)
#endif
                {
                    goto next;
                }
            app:
#if TARGET_PC
                ((u32*)out)[count++] = fe10_c32((const void*)other);
#else
                out[count++] = other;
#endif
                if (count == n) {
                    break;
                }
            }
        }
    next:
        p = scriptNodeNext(p);
    }
    return count;
}
#pragma pop

}
