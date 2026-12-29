#include "game/names.h"
#include "game/rB_8002E1C4/types.h"

/* battle preview window drawing (no lmw/stmw in this part: uses _savegpr) */

extern const char lbl_80361390[0x200];

struct VBase { u8 pad[0x44]; };
#if TARGET_PC
struct VObj : VBase {
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v0() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); }
    void v1() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }
    void v2() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); }
    void v3() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void draw(int x, int y, void* item) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18, x, y, item); }
};
#else
struct VObj : VBase {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void draw(int x, int y, void* item);
};
#endif
extern "C" {
extern VObj lbl_803E7290;

s16 unitEffectiveMaxHp(BUnit* p);                 /* max HP */
void unitInfoCardBackdropDraw(int x, int y, int w, int h); /* draw frame */
void gfxDepthAddScoped(f32 a);
void infoCardFrameDraw(int x, int y, int w, int h);
void gfxStateClearTextureScoped(void);
const char* messageTextResolve(const char* key);
void textDrawFormattedSized(f32 a, f32 b, s16 x, s16 y, int c, int d, int e, const char* fmt, ...);
int unitStatusCountActiveSlots(void* list);
#if TARGET_PC
FE10_PROTO ptr32<void> unitStatusSlotKindAt(void* list, int i);
#else
void* unitStatusSlotKindAt(void* list, int i);
#endif

/* HP panel */
void unitInfoCardHpRowDraw(BUnit* p, int x, int y, int dhp, int showItems)
{
    int hp;
    int i;
    hp = dhp + p->x114;
    if (hp > unitEffectiveMaxHp(p)) hp = unitEffectiveMaxHp(p);
    if (hp < 0) hp = 0;
    unitInfoCardBackdropDraw(x + 0x16, y - 4, 0xde, 0x20);
    gfxDepthAddScoped((-1.0f));
    infoCardFrameDraw(x + 0x1e, y + 0x12, 0xcc, 0xa0);
    gfxStateClearTextureScoped();
    gfxDepthAddScoped((-1.0f));
    textDrawFormattedSized((1.0f), (0.0f), x + 0x28, y, 9, 1, 0, lbl_80361390 + 0x11c, messageTextResolve(lbl_80361390 + 0x11f));
    textDrawFormattedSized((1.0f), (0.0f), x + 0x78, y, 1, 1, 0, lbl_80361390 + 0x125, hp, unitEffectiveMaxHp(p));
    gfxDepthAddScoped((1.0f));
    if (showItems) {
        gfxDepthAddScoped((-1.0f));
        for (i = 0; i < unitStatusCountActiveSlots(&p->x110); i++) {
            ((VObj*)&lbl_803E7290)->draw(x + 0xd8, y, unitStatusSlotKindAt(&p->x110, i));
        }
        gfxDepthAddScoped((1.0f));
    }
    gfxDepthAddScoped((1.0f));
}

}
