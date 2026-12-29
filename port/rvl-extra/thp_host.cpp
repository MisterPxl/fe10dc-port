/* P4: THP movie decoding for the game's own player (rI displayInitHardware..fileNodeFlagsTest, DolphinSDK
   THPPlayer shape). The game calls THPInit / THPVideoDecode / THPAudioDecode by address
   (fn_8032D5A8 / fn_8032A274 / fn_8032D644); gen_data.py forwards those to the fe10_ shims
   below, which hand the work to Aurora's THP module (JPEG -> GX-tiled I8 Y/U/V planes, the
   same layout the Wii decoder writes; ADPCM -> host-endian s16 PCM).
   Pointer arguments may arrive as host pointers or as 32-bit Wii addresses (the audio
   thread passes `(u32)ptr + offset`), so they go through hp(). */
#include <cstdint>
#include <cstdlib>
#include <dolphin/thp.h>

extern "C" uintptr_t fe10_win;   /* os_mem.c: Wii address window */

namespace {
inline void* hp(uintptr_t v) {
    if (v == 0) return nullptr;
    if (v < 0x100000000ull) return (void*)(fe10_win + (uint32_t)v);
    return (void*)v;
}
}  // namespace

extern "C" {
int fe10_THPInit(void) { return THPInit(); }

int fe10_THPVideoDecode(uintptr_t file, uintptr_t y, uintptr_t u, uintptr_t v, uintptr_t work) {
    return THPVideoDecode(hp(file), hp(y), hp(u), hp(v), hp(work));
}

uint32_t fe10_THPAudioDecode(uintptr_t out, uintptr_t frame, int flag) {
    return THPAudioDecode((s16*)hp(out), (const u8*)hp(frame), flag);
}
}
