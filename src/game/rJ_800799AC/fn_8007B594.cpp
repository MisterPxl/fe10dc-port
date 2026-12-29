#include "game/names.h"
/* Controller base class accessors (object array at lbl_803D7918). */
#include "game/rJ_800799AC/pad.h"

extern "C" {

#if TARGET_PC
extern ptr32<Pad> lbl_803D7918[4];  /* 32-bit slots (fn_8007A528.cpp PadData) */
#else
extern Pad* lbl_803D7918[4];
#endif
extern int lbl_804CB5BC;
void fn_803234A0(int chan, int cmd);

Pad* inputSlotAt(int i) {
    return lbl_803D7918[i];
}

void controllerLatchRaw(Pad* p) {
    p->rawPrev = p->raw;
}

int controllerIsActive(Pad* p) {
    int r = 0;
    if (p->raw != 0 || p->axis[0] != 0 || p->axis[1] != 0 || p->axis[2] != 0 || p->axis[3] != 0 ||
        p->axis[4] != 0 || p->axis[6] != 0 || p->axis[5] != 0 || p->axis[7] != 0) {
        r = 1;
    }
    return r;
}

void controllerAdvanceRaw(Pad* p) {
    p->rawPrev = p->raw;
    p->raw = 0;
    p->axis[0] = 0;
    p->axis[1] = 0;
    p->axis[2] = 0;
    p->axis[3] = 0;
    p->axis[4] = 0;
    p->axis[5] = 0;
    p->axis[6] = 0;
    p->axis[7] = 0;
}

void controllerClearRaw(Pad* p) {
    p->raw = 0;
    p->rawPrev = 0;
    p->axis[0] = 0;
    p->axis[1] = 0;
    p->axis[2] = 0;
    p->axis[3] = 0;
    p->axis[4] = 0;
    p->axis[5] = 0;
    p->axis[6] = 0;
    p->axis[7] = 0;
}

int controllerStatus(Pad* p) {
    return p->f58;
}

void controllerSetStatus(Pad* p, int v) {
    p->f58 = v;
}

u32 controllerPressed(Pad* p) {
    return p->held & (p->prev ^ p->held);
}

u32 controllerHeld(Pad* p) {
    return p->held;
}

int controllerRepeatInterval(Pad* p) {
    return p->f3C;
}

int controllerFirstRepeatDelay(Pad* p) {
    return p->f38;
}

void emptyControllerStopRumble(Pad* p) {
}

u32 controllerBlocked(Pad* p, u32 m) {
    return p->flags2 & m;
}

int controllerStickThreshold(Pad* p) {
    return p->f40;
}

int controllerStickX(Pad* p) {
    return p->axis[0];
}

int controllerStickY(Pad* p) {
    return p->axis[1];
}

int controllerSubstickX(Pad* p) {
    return p->axis[2];
}

int controllerSubstickY(Pad* p) {
    return p->axis[3];
}

u32 controllerTestFlags(Pad* p, u32 m) {
    return p->flags & m;
}

void controllerClearFlags(Pad* p, u32 m) {
    p->flags &= ~m;
}

void controllerSetFlags(Pad* p, u32 m) {
    p->flags |= m;
}

void controllerUnblock(Pad* p, u32 m) {
    p->flags2 &= ~m;
}

void controllerBlock(Pad* p, u32 m) {
    p->flags2 |= m;
}

void controllerUnpress(Pad* p, u32 m) {
    p->held &= ~m;
    p->press &= ~m;
    p->repeat &= ~m;
}

void controllerPress(Pad* p, u32 m) {
    p->held |= m;
    p->press |= m;
    p->repeat |= m;
}

void controllerSetStickThreshold(Pad* p, int v) {
    p->f40 = v;
}

void controllerSetRepeatInterval(Pad* p, int v) {
    p->f3C = v;
}

void controllerSetFirstRepeatDelay(Pad* p, int v) {
    p->f38 = v;
}

int controllerTriggerZR(Pad* p) {
    return p->axis[7];
}

int controllerTriggerR(Pad* p) {
    return p->axis[6];
}

int controllerTriggerZL(Pad* p) {
    return p->axis[5];
}

int controllerTriggerL(Pad* p) {
    return p->axis[4];
}

u32 controllerReleased(Pad* p) {
    return p->prev & (p->prev ^ p->held);
}

u32 controllerFastRepeated(Pad* p) {
    return p->repeat;
}

u32 controllerRepeated(Pad* p) {
    return p->press;
}

u32 controllerPrevHeld(Pad* p) {
    return p->prev;
}

u32 controllerRawReleased(Pad* p) {
    return p->rawPrev & (p->rawPrev ^ p->raw);
}

u32 controllerRawPressed(Pad* p) {
    return p->raw & (p->rawPrev ^ p->raw);
}

u32 controllerRawPrev(Pad* p) {
    return p->rawPrev;
}

u32 controllerRawHeld(Pad* p) {
    return p->raw;
}

int controllerSlot1cNone(Pad* p) {
    return -1;
}

int controllerLastKind(Pad* p) {
    return p->f8;
}

void controllerClearHeld(Pad* p) {
    p->held = 0;
    p->prev = 0;
    p->press = 0;
    p->repeat = 0;
    p->axis[0] = 0;
    p->axis[1] = 0;
    p->axis[2] = 0;
    p->axis[3] = 0;
    p->axis[4] = 0;
    p->axis[5] = 0;
    p->axis[6] = 0;
    p->axis[7] = 0;
}

void gamecubeControllerStopRumble(Pad* p) {
    fn_803234A0(p->chan, 0);
    p->rumble = 0;
}

int gamecubeControllerCanRumble(Pad* p) {
    return 1;
}

}
