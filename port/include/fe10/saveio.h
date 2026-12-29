/* fe10/saveio.h: big-endian raw blocks of the save stream (P4 save/load).
 *
 * The game writes some multi-byte data to the save stream as raw memory copies
 * (streamWriteBytes write / streamReadBytes read). On the Wii those bytes are big-endian; on the
 * host they are native. These helpers do the same copy but swap every element, so the
 * port writes the documented Wii format (docs/formats/save.md) and can read real saves.
 *
 * fmt lists the element sizes of one record, repeated over the n bytes:
 *   "4" = u32/f32 array, "2" = u16 array, "1124224" = chapter history record, ...
 * Allowed sizes: 1, 2, 4, 8.
 */
#ifndef FE10_SAVEIO_H
#define FE10_SAVEIO_H
#ifdef __cplusplus
extern "C" {
#endif
void fe10_save_raw(void* stream, int n, const void* src, const char* fmt);
void fe10_load_raw(void* stream, int n, void* dst, const char* fmt);
void fe10_swap_raw(void* p, int n, const char* fmt);   /* in place */
#ifdef __cplusplus
}
#endif
#endif
