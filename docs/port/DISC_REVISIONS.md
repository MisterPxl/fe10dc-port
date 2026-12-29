# RFEE01 disc revisions

The native desktop build and launcher accept the following US discs. The first six
bytes of `sys/boot.bin` must be `RFEE01`. The SHA-1 of `sys/main.dol` selects the
revision. An image must also report the same revision in `dtk disc info`.

Byte 7 (zero-based) of `sys/boot.bin` is not the disc revision. On a local Rev 1
extract (Windows, 2026-12-14) it is 0, while `disc/header.bin` has 1. A byte higher
than the executable's revision is still refused.

| Revision | main.dol SHA-1 | Native assembly |
| --- | --- | --- |
| 0 | `1accc9a2d2dfaa00ba7aed41b53823876e328eb0` | `build/RFEE01-rev0/asm` |
| 1 | `d1b8deabfec5a96bf38945665ffe203867612c1c` | `build/RFEE01/asm` |

Both run the same native source based on Rev 1. The native build generates its data
tables from the disc in `orig/RFEE01`. The bytes of `main.dol` themselves are not in the
executable: it holds their physical addresses for the build's revision and a hash, and
reads them at every start from `sys/main.dol` of the selected disc. A disc of the other
revision therefore cannot start. To build from a different revision, move the previous
extract aside before running the platform build script again.

CMake passes the SHA-1 of the build's `main.dol` to `gamesetup.cpp`. The launcher and
`FE10_DISC` refuse a disc of the other revision and name both revisions in the error.
An image is refused before extraction. A saved root of the other revision is refused
at startup and the launcher returns to **Set up game**. Builds configured without
`orig/RFEE01`, such as object-only CI, accept both revisions as before.

`FE10_ALLOW_REVISION_MISMATCH=1` only skips the check of the launcher and `FE10_DISC`. Since the
game reads its tables from the disc, it then stops at the start with an error naming `main.dol`.

## Native addresses

`config/RFEE01`, the decompiled source and the native handle table use Rev 1 names
and addresses. Keep the matching decompilation build and PPC reference tools on Rev 1.
For a Rev 0 native build, `tools/port/rfee01.py` generates temporary dtk symbols and
splits with the same names at their physical locations. It uses `dtk dol split
--no-update` and keeps the resulting assembly separate. CMake tracks the DOL hash
to regenerate host tables when reconfiguring with a different extract.

The Rev 0 split was checked against its DOL section headers and the Rev 1 symbol
list. Four early routines are 16 bytes shorter each and `fileMenuDrawSlots` is 104 bytes
shorter. Alignment changes again at `TRKAccessFile`, the constructors and BSS.
The resulting offsets from Rev 1 are -0xA0 for constructors through data and -0x80
for BSS and small data. All 24,078 symbol addresses round-trip through the mapping.
Only symbol starts and unchanged ranges are mapped. Instruction offsets within
changed functions are outside this mapping's scope.

`gen_data.py` reads raw bytes at physical addresses and translates constructor
pointers back to native handles. On Rev 0, dtk interpreted four words in the two
string pools `lbl_803674B4`, `lbl_803680E8` and the color table `lbl_80367AF0`
as function pointers with nonzero addends. Those three objects have no actual
pointers and are read verbatim from the DOL.

## Local verification, 2026-12-14

On Apple Silicon, the packaged app imported a Rev 0 ISO via `FE10_DISC` and
saved its location. With a fresh test NAND, a new game wrote `FE10_US.dat` and
`banner.bin`. In the prologue, Edward moved to (12,12) and attacked unit 2.
The bot dump showed enemy HP going from 25 to 3 and Edward gaining 18 EXP.
The process exited normally at frame 23,163. Folder checks also rejected a
truncated header, RFEP01, revision 2, a bad executable and a Rev 1 header with
the Rev 0 executable.

These checks cover the early game on macOS with matching Rev 0 build and disc.
Windows, Rev 1 retesting, mixed build/disc revisions, save interoperability,
a full playthrough and differential comparisons against the original remain open.
