# Names of the game's functions

The sources call the game's functions by name: `unitAddItemAndEquip`, not `fn_8012A0F4`. 9,219 functions have one.
[names.h](../../src/game/names.h) ties each name to its address in RFEE01 revision 1:

```c
#define unitAddItemAndEquip fn_8012A0F4
```

So only the text has names. The compiler, the object files, crash reports, the generated data and everything that reads the DOL still
see `fn_8012A0F4`, exactly as before.

| To | Do |
|---|---|
| Find the name of an address, or the reverse | `python3 tools/names.py find 8012A0F4` |
| Write new code | Call the function by name. Start a file of `src/game` with `#include "game/names.h"`, end the includes of a file of `port` with `#include "fe10/names.h"` |
| Name what was written with addresses | `python3 tools/names.py apply [PATH...]`. It can run again at any time |
| Change a name | Edit its line in `names.h`, then replace the old name in the sources |
| See a file as the tools do | `python3 tools/names.py addresses FILE` |

## What still has its address

- **File names.** `fn_801288D4.cpp` keeps its name, and so do mentions of files.
- Names in string literals: link names (`FE10_ASM_SYM`) and log texts.
- The name that a `#define` or `#undef` is about. `#define fn_80080508(a0) ...` works for calls by name too.
- Arguments of macros that glue them to something else with `##`.
- Functions without a name in the table: libraries that are called through `fn_` forwarders, and `fn_800FC5AC`, whose size differs in the source of the names.
- Data (`lbl_XXXXXXXX`), `src/tu` (generated, for the original compiler) and the documents of the matching work in `docs/`.

A tool that looks for `fn_XXXXXXXX` in the text of a source has to read it through `addresses()` or `read_source()` of `tools/names.py`.
`win64_abi.py`, `gen_tu.py`, `ppcheck.py`, `protos.py`, `varscan.py` and `forwarders.py` do. The tools that also rewrite sources (`argptr.py`, `byvalfix.py`,
`m2cargptr.py`, `streamarg.py`, `cptr.py`) do not yet: they find nothing in a source with names.

## Merging upstream work

Upstream has address names. Give its commit names first, then merge that:

```sh
python3 tools/names.py rev UPSTREAM_COMMIT LAST_NAMED_UPSTREAM_COMMIT   # prints the ID of a new commit
git merge THAT_ID
```

The second argument makes Git compare with the last upstream state that has names. Without it nearly every line would look changed. The named form of 0.6.0 is recorded in our history for this.
Rehearsed with 0.5.0, 0.6.0 and our own branch: 18 conflicts with names, in the same 18 files as without.

## Where the names come from

From the Radiant Dawn decompilation of Path to Dawn (archive of 2026-12-23, CC0), whose USA build is the same executable. A name was taken when both have a function at the same
address with the same size. They are that project's own words for what a function does, not the names of the original developers, and were not all checked here.
`fontLoad`, `heapFree` and `listSize` already meant something in this repository and became `gameFontLoad`, `gameHeapFree` and `gameListSize`.

## How the renaming was checked (2026-12-29)

- The preprocessed code of 3,608 files is the same before and after, for macOS and with the Windows compiler (four of them need libraries that were missing for Windows).
  Two files differ, by a line number and a time of day.
- The copies that `win64_abi.py` makes for Windows: the same 1,429 files with the same code.
- `ppcheck.py`: all 5,034 units it can compare give the original compiler the same tokens. The original compiler itself was not run.
- `gen_tu.py` reads the same text from all 3,726 files, so `src/tu` does not change.
