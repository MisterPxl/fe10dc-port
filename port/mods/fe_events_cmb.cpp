// fe10.events helpers of lot E2: host builtins callable from .cmb event scripts (fe10/svc_fe.h,
// docs/port/SERVICES.md "fe10.events .cmb host builtins"). Pure rules: fe_events_cmb_logic.hpp.
// Shared helpers: fe_common.hpp.
#include "fe_common.hpp"
#include "fe_events_cmb_logic.hpp"
#include "fe10/names.h"

using namespace fe10::fe;

extern "C" {
// The game's builtin table (rG fn_800C358C.cpp): scriptPoolsCreate allocates lbl_804CB6AC entries of
// 16 bytes {name, function, file, s8 kind 0, u8 argc} at lbl_804CB6B0; lbl_804CB6AE counts the
// registrations. Zero until scriptSystemInit runs at boot.
extern int16_t lbl_804CB6AC;
extern int16_t lbl_804CB6AE;
extern void* lbl_804CB6B0;
int scriptRegisterCommand(const char* name, void* func, uint8_t nargs); // the game's registrar, BOOL
void* residentSymbolFind(const char* name);                          // the global name hash: lookup
}

extern "C" {
int fe10_fe_cmb_table_ready(void) { return lbl_804CB6B0 != nullptr && lbl_804CB6AC > 0; }

Fe10Result fe10_fe_cmb_insert(const char* name, int argc, uint32_t handle) {
    if (!cmb::valid_name(name) || argc < 0 || argc > cmb::maxArgs || cmb::handle_id(handle) < 0)
        return FE10_INVALID_ARGUMENT;
    if (!fe10_fe_cmb_table_ready()) return FE10_UNAVAILABLE;
    // A free slot: scriptRegisterCommand itself refuses a full table, but then sets the script error word.
    if (lbl_804CB6AE < 0 || lbl_804CB6AE >= lbl_804CB6AC) return FE10_ERROR;
    // A registered name (any loaded script function or native with the same key) would hide the
    // builtin or be hidden by it: refuse.
    if (residentSymbolFind(name) != nullptr) return FE10_ERROR;
    // The table and the name hash keep 32-bit name addresses: copy the name into the window
    // (fe10_alloc, game thread only, never freed; at most maxBuiltins names of 48 bytes).
    const size_t n = strlen(name);
    char* copy = static_cast<char*>(fe10_alloc(n + 1, 4));
    if (!copy) return FE10_ERROR;
    memcpy(copy, name, n + 1);
    // The function word becomes the handle: fe10_c32 of fe10_win + handle is the handle itself.
    void* word = reinterpret_cast<void*>(fe10_win + handle);
    return scriptRegisterCommand(copy, word, static_cast<uint8_t>(argc)) ? FE10_OK : FE10_ERROR;
}

int fe10_fe_cmb_args(const void* vm, const int* args, int argc) {
    // `vm` is the game's VM struct as scriptVmCallNative holds it (a game global, possibly outside the
    // window); `args` is its stack pointer, a window address.
    if (!vm || !args) return 0;
    const uintptr_t a = reinterpret_cast<uintptr_t>(args);
    if (a < fe10_win || a - fe10_win > 0xFFFFFFFFu) return 0;
    uint32_t base;
    int32_t words;
    memcpy(&base, vm, 4);                                  // VM +0: stack base (32-bit address)
    memcpy(&words, static_cast<const uint8_t*>(vm) + 4, 4); // VM +4: stack size in words
    return cmb::args_in_stack(base, words, static_cast<uint32_t>(a - fe10_win), argc) ? 1 : 0;
}

const char* fe10_fe_cmb_string(int32_t address) { return text_at(static_cast<uint32_t>(address)); }
} // extern "C"
