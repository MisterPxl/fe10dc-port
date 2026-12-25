/* fe10/disc_image.h: the player's disc image (WBFS, ISO, RVZ, WIA, CISO, GCZ) read in place,
   without unpacking it first (docs/port/DISC_IMAGE.md). The library nod does the reading and
   decrypting; it is loaded at run time. Without it only an extracted disc can be played. */
#ifndef FE10_DISC_IMAGE_H
#define FE10_DISC_IMAGE_H
#include <stddef.h>
#include <stdint.h>

#include <functional>
#include <string>
#include <vector>


/* is it Radiant Dawn US revision 1? "" or why not, for the player */
std::string fe10_disc_check(const std::string& image);

/* opens the image the game runs from (checked like above). "" or an error text */
std::string fe10_disc_open(const std::string& image);
bool fe10_disc_active(void);             /* the game runs from an image */
const std::string& fe10_disc_path(void); /* its path */

/* what an unpacked disc has in sys/ (boot.bin, fst.bin, main.dol); valid while the image is open */
const std::vector<uint8_t>& fe10_disc_boot(void);
const std::vector<uint8_t>& fe10_disc_fst(void);
const std::vector<uint8_t>& fe10_disc_dol(void);

/* data of the file with this FST entry number; any thread. The bytes read, or -1 */
int64_t fe10_disc_read(uint32_t entry, void* dst, size_t len, uint64_t off);

/* for host code that reads a game file itself (sound, mouse pointer): entry number and length of
   <files root>/a/b, where the root is the image. False: not playing from an image, or no such file */
bool fe10_disc_find(const std::string& hostPath, uint32_t* entry, uint32_t* length);

/* writes the files below the given folders (or single files, "" = all; '/' between names) of an
   image to <dir>/<path>. Opens the image on its own: the running game is not held up.
   "" or an error text ("Stopped." after *cancel) */
std::string fe10_disc_unpack(const std::string& image, const std::string& dir, const std::vector<std::string>& what,
                             const std::function<void(double, double)>& progress = nullptr,
                             const std::function<bool()>& cancelled = nullptr);
#endif
