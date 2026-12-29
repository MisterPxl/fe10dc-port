#include "game/names.h"
#if TARGET_PC
#include "fe10/vcall.h"
#endif
extern "C" {
extern void* lbl_8038C294[13];
void fn_80079210(void*);

// Only the virtual slots used to reproduce the dispatch layout are named here.
// CodeWarrior reserves the first two vtable entries before these methods.
#if TARGET_PC
struct Object {   /* EffObj base (rI fn_801DD7D4.cpp): 32-bit MWCC vptr, written just below */
    uint32_t fe10_vt;
    void slot2() { fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); }
};
#else
struct Object {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
};
#endif

// Restore this class's vtable, dispatch cleanup, then optionally free storage.
Object* arrowSpriteBaseDtor(Object* object, int deleting) {
    if (object) {
#if TARGET_PC
        *(uint32_t*)(object) = fe10_c32((const void*)(lbl_8038C294));
#else
        *(void***)object = lbl_8038C294;
#endif
        object->slot2();
        if (deleting > 0) {
            fn_80079210(object);
        }
    }
    return object;
}
}
