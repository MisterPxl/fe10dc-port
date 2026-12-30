# P4: graphics through Aurora (first rounds)

Status (2026-11-14, round 4): **first images**. `fe10_host` built with Aurora opens a Metal
window and renders the game's own boot screens: the Wii Remote strap warning and "Hold the
Wii Remote sideways", correct textures, text and colours, ~55 frames/s, advancing on their
own. The game then starts loading the save (NAND, now on a host folder) and stops at the
next unported code (see "Next").

## Setup

Aurora (MIT, github.com/encounter/aurora) is **not vendored**: clone it next to the repo
(tested at commit `f77492f`, Nov 2026):

    git clone --depth 1 https://github.com/encounter/aurora.git "<parent of the checkout>/deps/aurora"
    tools/port/host_build.sh --aurora ../deps/aurora      # -> build/port-gfx/fe10_host

The first configure fetches Aurora's dependencies through CMake FetchContent into the build
dir (prebuilt Dawn for macOS arm64, SDL3, abseil, fmt, xxhash, imgui, sqlite, zstd, tracy;
~230 MB). Options set by port/CMakeLists.txt: `AURORA_RVL=ON`, DVD/CARD/THP/RmlUi/examples
off (the game's own DVD/OS layer stays). Without `--aurora` the headless build
(build/port-host) is unchanged: GX stays inert.

Run: `build/port-gfx/fe10_host orig/RFEE01/files`. Environment:

| variable | effect |
|---|---|
| `FE10_HEADLESS=1` | no window (Aurora not initialised) |
| `FE10_TRACE_FRAMES=1` | frame counter, write-gather-pipe writes, GXBegin count every 60 frames |
| `FE10_SHOT=N[,M..]`, `FE10_SHOT_DIR=dir` | EFB of frame N to `dir/shot_N.ppm` (Aurora readback) |
| `FE10_TRACE_PROCS=N` | every N frames: live processes of the rJ process system (name, script, loop, sleep, lock) |
| `FE10_NAND_DIR=dir` | NAND root (default `~/Library/Application Support/fe10_host/nand`) |
| `FE10_TRACE_NAND=1` | NAND calls |
| `FE10_AURORA_DEBUG=1` | Aurora debug log |

## Integration (`port/rvl-extra/gx_aurora.cpp`)

* **Forwarding**: the game calls GX/VI/MTX by Wii address; `gen_data.py` forwards each stub to
  the host function of its SDK name. New rules: `fe10_<name>` wins when it exists (ABI shims),
  and `PSMTX*/PSVEC*/PSQUAT*` go to Aurora's `C_*` versions. `host_link.py --extern-libs`
  counts the Aurora libraries' definitions. Forwards: 99 -> 232.
* **ABI shims**: `GXTexObj` / `GXTlutObj` are 0x20 / 0xC bytes on the Wii (inside Wii-layout
  game objects) but 0x40 / 0x28 in Aurora: the Wii object holds a handle {magic, index,
  key} into a host table with one entry per content (the arguments of the inits), so equal
  objects share an entry and the table does not grow while the game plays. `FE10_TRACE_MEM=60`
  prints its size every 60 seconds.
  `GXSetArray(attr, data, stride)` -> Aurora's 5-argument form (big-endian, size estimated
  at 64 KiB for now). Aurora has no `GXGetTlutObj*`: kept in the table.
* **Write-gather pipe**: game code writes vertices to `*(volatile T*)0xCC008000` (69 files; on the host all
  compiled ones go through `wgpipe.h` instead, see "Fast forward").
  On the host that address is in `__PAGEZERO`; the fault handler (`os_min.cpp emulateHw`)
  decodes the arm64 store, passes the value to `GXParam1u8/u16/u32` / `GXCmd1u64` and resumes;
  loads from 0xCC00xxxx return 0, other register stores are dropped. (Source rewrite of the
  hot paths later, for speed.)
* **Threads**: the process main thread creates the window (`fe10_gfx_init` before the game
  starts) and then pumps SDL events every 4 ms (`fe10_gfx_pump`, in `fe10_os_run_main`); the
  game's `VIFlush` (`fe10_VIFlush` in os_rvl.cpp) ends and begins the Aurora frame on the game
  thread. One mutex serialises the two.
* **Preemption** (os_rvl.cpp): the signal-based preemption now only interrupts a thread whose
  pc is in the game objects or the generated stubs (`fe10_game_text_begin/end` around the
  object list from host_link.py, `fe10_stubs_text_begin/end` in host_stubs.c). Before, inlined
  libc++ code of the OS layer counted as game code (crash in an `unordered_map` rehash in
  `OSSleepTicks`), and Aurora's code would have too. Inert stubs log once and then return at
  once.

## Game-side fixes needed for the first screens

* **gen_data `is_proc_script`**: a zero word followed by more commands is a placeholder the
  game patches (`lbl_803832E0`, the **GameController** script, +0x43C/+0x490 set by
  gameControllerTimingStaticInit). It was emitted as raw big-endian bytes since P3 round 2, so the main game
  process never ran (only the 4 fade processes). 364 scripts now (was 356).
* **Pad/input object** `lbl_804CB5B8` (built with a 32-bit MWCC vptr): every class view of it
  dispatches through `fe10_vt` now: `vconv.py --force C` per file (139 files, `--force` now
  also works on files that were converted before), the header `Pad` classes (map3d.h, menu.h,
  campad.h, rN/rK types.h), `VO0NW` in vobj.h for the 30 files whose view is the generic
  `VO0N` (which stays a clang class: host lock objects use it).
* **File entries** (`FE`, 32-bit vptr): `VD` views forced in the rI file manager (7 files).
* **Process-script callbacks** (`tools/port/procarg.py`): functions referenced by script
  data receive the running `Proc*`; 76 drafts declared it `s32 arg0` (truncated pointer).
* NW4R sound: `snd_null.cpp` reports `SoundArchivePlayer::LoadGroup` as successful (the
  sound thread retried forever and thread 1 waited for `SND_GROUP_STATIC`).
* **NAND** on a host folder (`nand_host.cpp`): home dir, create/delete/open/close/read/write/
  seek, safe open/close, user data, check, banner.
* Smaller: IS-container counts and name pointers read big-endian in rI conversationFlagsRegisterAll; a script
  argument word passed to the heap creator (fn_80089668.c); rI fileTableFlagsOfName uses the shared
  file-manager statics.

## Verification (round 4)

* `ppcheck.py`: 261 edited files, 451 units, **identical 451** (MWCC preprocessor output).
* `check_func.py` (wibo_guard, 3 parallel): 24 edited exact files **24/24 MATCH**.
* `m1_check.sh`: PASS persons/jobs/items. Headless build: main loop still stable (30 s).

## Next (ranked)

1. **Save load / title movie**: after the boot screens the GameController loads the save
   (NAND works, no save yet) and starts the title movie process (`MovProc`, rK equiv
   moviePlayWithCaptions); the heap allocation there returns a bad block (bus error in strncpy). Then
   THP movie playback (Aurora has a THP module, not enabled yet) or skip.
2. More `s32`-as-pointer drafts and 32-bit vptr views will keep showing up one by one; the
   pattern tools are procarg.py, vconv.py --force, cptr/slotfix.
3. Big-endian file data: per format as the title screen code reaches it (IS containers:
   `fe10_ld32` on counts and relocated pointers).
4. Input (KPAD/WPAD from SDL gamepads/keyboard via Aurora's pad layer), sound (AX mixer).
5. Known issue: one run stalled at the first frame (not reproduced in 9 later runs); suspect
   the window being occluded while Metal waits for a drawable.

## Round 5 (2026-11-14 evening): through the GameController start-up to the title process

Merged: origin/port-sound (sound engine, 1e589a5c) and origin/main. Conflicts in rS
`sndmgr.h` / `fn_8025EBF0.cpp` (main restructured the unit's static block): main's version
taken, the host views of the new names (sMutexRaw, sChain*, sHeap, sEffA/B, sCmdMutexRaw)
added to the TARGET_PC block of sndmgr.h.

The GameController script now runs through its start-up chain until the **title process**
(`TitleProc`, rN titleScreenDraw) draws; the stop is in the 3D model code (rA gModelResourceOpenMode, `.gs`
material sets). Fixes on the way, all host-only:

* **Big-endian file data** (the stores of wstruct.py's FE10_P32 were wrong for structs that
  describe loaded files; those use FE10_BP32/FE10_BE16/FE10_BES16/FE10_BEF32 now; endian.h got
  `bes16` and `bef32`): caption list (rK CapName, 5 files), title-movie heap/caption path,
  character table (rG faceResidentFilesLoad/3DF0), person PidRec, dictionary records (rN dict.h, counts in
  glossaryLoadDictionary), model definitions (rK ModelDef, 5 files), "pack" archive entries (rI
  fileNodeFinishLoad and two other functions), window layouts and parts (rK chapterNamePlayEnd: Layout,
  PartB, PicPart, RectPart, TextPart, ListPart; the texture handle slot stays native).
* **.cmb event scripts** are little-endian on disc (the Wii swaps them on load): the host skips
  the swaps (rG scriptCmLoadScript) and relocates with 32-bit slots (wip fn_800C358C_r20, the selected
  definition); the command table type is `FE10_P32(FE10_P32(CmbCmd))`.
* **Event script VM** (rR fn_801D0EC0.cpp, rF fn_801D0D58.cpp): host copy of the interpreter
  where int stack slots that hold addresses go through `fe10_p32`/`fe10_c32` (IP/PI), pointer
  fields of CmbCmd/CmbFile through FPTR, and natives are called with 64-bit arguments
  `a ? window + a : 0` (an `int` parameter still sees its low 32 bits; a pointer parameter gets
  the window address).
* **Literal Wii RAM addresses** (`*(u32*)0x800000F8`, uncached mirrors) used without the window
  base: the fault handler now performs the access on the window (os_min.cpp emulateHw).
* Smaller: tplEntryHasPalette was lost in the TPL-loader host block (restored); pointer-table struct
  copy in rN titleScreenStart; clang view `VObj` of sound players forced to the 32-bit vptr
  (auto fn_800CD7F4.cpp); the draw-queue macro `CUR()` (rJ irqScopeDtor); `fe10_p32_fail` prints a
  backtrace; `FE10_HEAPCHECK=1` walks the game heaps every retrace (heapcheck.cpp).

Verification: ppcheck 55/55 identical; check_func 18/18 edited exact files MATCH; m1_check
PASS.

Known: the frame counter stops at 2220 during the start-up chain (the main loop's VIFlush is
not reached while the GameController runs its long synchronous steps); not investigated yet.

Next: the 3D model formats in rA (`.g`, `.gs`, `.ga`; docs/formats/graphics.md,
materials.md) need big-endian views (GMatSet count/entries/reloc in gModelResourceOpenMode, then the
model loader); after that the title screen itself.

## Round 5b (2026-11-14 night): 3D models, title screen background

**The title screen background renders** (artwork + copyright line, frame 2400, while fading
in; build/port-gfx, FE10_SHOT). Merged port-sound 59c01aba (sound-player views).

* **rA C files as C++** (`tools/port/host_cxx_c.txt`, host_sources.py writes `extern "C"`
  wrappers to `<build>/cxxwrap/`; host_link.py maps them back): the 3D model code can use the
  Wii-layout helpers. wstruct/cptr/slotfix ran over them; 9 C-vs-C++ fixes (void* casts,
  Mtx arguments, `fe10_c32` for the u32 release handle). Not listed: files with K&R `f()`
  prototypes (fn_80021754.c, equiv fn_8000BC20.c, equiv fn_8001AB10.c).
* **Model formats converted on load** (`port/rvl-extra/fmt_gs.cpp`): `.gs` header, materials,
  texture layers, groups, mesh lists and the envelope header to native order
  (`fe10_gs_native`, from rA gModelResourceOpenMode); `.g` node hierarchy (`fe10_g_native`, from
  gAnimSkeletonRelocate; relocation with 32-bit slots). Vertex arrays, display lists and palettes stay
  big-endian for GX. `.ga` (`fe10_ga_native`, replaces GAnim_Relocate) is written but **off**
  (FE10_GA=1): with it on, a free-block header right after a title GActor gets overwritten
  (FE10_HEAPCHECK shows it); next thing to find.
* `GNode` (bit-fields!): host copies with the bit-field order reversed (clang allocates from
  bit 0, MWCC from bit 31) and 32-bit pointers, 7 files. **Every MWCC bit-field struct needs
  this** (wstruct skipped 40 bit-field structs).
* TPL views `GTexRes`/`GTexPair` big-endian; draw queue list as 32-bit slots
  (`renderDrawListSort` returns `ptr32<u8>*`); `PrimCmd` Wii layout; `drawStateCallbackSet/28` take pointers
  and store `fe10_c32`; resource getters returning a 32-bit handle (sheetLoad/D3EC);
  proc +0x30 slot in rN introEffectHooksRegister; `AnimHost` slot in rK effectTaskFreeBuffers.
* Fault handler: sign-extended Wii addresses (an `s32` that held a pointer) are accessed in the
  window like the zero-extended ones; `FE10_TRACE_RAWPTR=1` names each code site once.
  `fe10_c32` accepts them too.
* The upscaler shares the GPU: its duty file
  (`../upscale/work/gpu_duty.txt`) goes to 0 during graphics test runs, 0.5 after.

Verification: ppcheck 37/37 identical; check_func 27/27 edited exact files MATCH; m1_check PASS.

Next: the `.ga` corruption, then the title animation (rA gAnimModelUpdate), title menu input
(KPAD/WPAD via Aurora's pad layer), the remaining bit-field structs.

## Round 6 (2026-11-15 night): input, file menu, dialogs

Title -> PLUS -> **File Menu** -> "There is no file for this game. Create a new file? Yes/No"
renders with correct text, colours and input (FE10_AUTOPRESS="3050:0x10,3450:0x100": PLUS,
then button 2 = confirm on the sideways remote). Bug classes found and fixed:

* **Aurora PADStatus is 16 bytes** (host `extButton`): `fe10_PADRead` copies the 12-byte Wii
  records. The wider records overwrote the first KPAD buffer, so no button ever arrived.
* **.ga sub-blocks** converted (`convertBlock`, types 5..0xF); `.ga` on by default
  (FE10_NO_GA=1 turns it off); `game_ps.cpp` has the paired-single curve sampler gAnimTrackSample.
* **TPL archives native on relocation** (rA fn_800068A0.c); `tplGetEntry` returns a host slot
  pair (`fe10_tex_pair`) for the 73 files reading it as `T**`.
* **Out-slots of resource loaders** (`res_slot.h`): `tplLoadAndBind/68EC(T** ...)` overloads
  widen the 32-bit handle for host pointer variables.
* **WGPIPE objects** (`wgpipe.h`): `WGPIPE.f32 = x` goes to the GX layer without a fault.
* **String literals in 32-bit slots**: `fe10_c32_slow` copies `__cstring` literals into the
  window once.
* **Struct returns / arguments (AAPCS64 vs PPC EABI)**: `sretfix.py` (callers declaring
  `void f(Vec* out, ...)` for `Vec f(...)`), frameEdgeSegmentDraw returns Tex, `byvalfix.py` (131
  prototypes: small structs by value on one side, by pointer on the other; fixed all queued
  text/prim colours).
* **GX texture objects re-initialised in place** get a generation word (rA gfxLoadTextureObjectCached skips
  loads of unchanged objects; the text drawer reuses one object for every glyph sheet).
* **Copies of GX texture objects keep their state** (gx_aurora.cpp `KeyTab`): the game copies
  a GXTexObj into a draw node and re-initialises its own object right away (rI windowBarGradientDraw,
  the map talk window: 9 parts from one stack object). A re-init gives the object another entry
  and leaves the copy its own. Before, every part showed the last texture (repeated bracket caps,
  no pattern).
* **`GXInitTexObjWrapMode` needs its wrapper too** (2026-12-25): without `fe10_GXInitTexObjWrapMode` the generated alias went straight to Aurora, which wrote into
  the handle that stands in the Wii object. Its only caller draws the routes of the world map (rF worldMapCurvesDraw): the arrow heads showed, the lines did not, on the
  maps of the disc as well. Not compared with Dolphin.
* m2c MemStream helpers use the host MemStream layout (cur at +8); save-object vtable
  methods take pointers; Pad / SObj views dispatch through `fe10_vt`.
* Debug-print lesson: a function-local `extern int fprintf(...)` in a C++ function has C++
  linkage and silently binds to a generated stub. Include <stdio.h> instead.

Open: **creating the save file** crashes in saveRecordWrite8/fn_8024CC70/fn_8024CC84/fn_8024CC98
(auto/80240000, `s32 arg0, s32 arg1` but `this` + stream pointer), inside the address range
reserved for the sound thread; the same one-line TARGET_PC signature fix as saveBlock16Write
waits for approval. Button icons in the help bar (#P escapes) are not drawn yet.

## Round 7 (2026-11-15 day): file menu to the first chapter's text

Title -> File Menu -> new file -> New Game -> slot -> difficulty (text correct) -> chapter
start: the slot is saved, read back and verified, and the chapter script starts. It stops at
the first tutorial text box (rL talkMessageUpdate: no window, because the text string is read as a
short string). Script: tools/port/playtest (merged from the playtest thread) or
FE10_AUTOPRESS="3050:0x10,3450:0x100,4700:0x100,5800:0x100:5,7600:0x100:5,8000:0x100:5"
with a fresh NAND folder.

New tools: `bitfix.py` (MWCC bit-field order, 171+ structs), `streamarg.py` (MemStream
arguments), `m2cargptr.py` (32-bit slot loads passed to pointer parameters, 80 files),
`carryhunks.py` (host hunks into functions promoted to exact on main). `wstruct.py` now sees
through include guards (107 header structs had been skipped) and writes C++-only header hunks.

Bug classes found: pooled Wii statics written as separate file statics (GX caches, save worker,
cameras, face cache, battle buffers: wii_pools.txt + label macros); FE10Data tables (chapter,
BGM, group, skill, name tables) stay big-endian while person/job/item records are parsed into
native memory; varargs receive slot objects instead of pointers; MemStream views must follow
the host layout (owned +0x18, vt +0x20).

Open: **std::string (MSL short-string) layout**. MWCC keeps the long flag in bit 7 of byte 0
(`u32 lng:1` and `u8 lng:1` views agree on the Wii). On the host, `str0 >> 31` reads byte 3,
the bit-fix copies of `u32 lng:1` use bit 31, the `u8` views byte 0: the views disagree, so
Talk text is taken as a short string. Needs one convention for all string views (e.g. word 0
kept big-endian with BE accessors), then the talk window.

## THP movies (branch port-thp, 2026-11-16)

The game's own THP player (rI displayInitHardware..fileNodeFlagsTest, DolphinSDK THPPlayer shape) now plays
movies: title movie (gop_no_g), chapter cards (chapter_n), the prologue intro (s1).
* Decoding: `port/rvl-extra/thp_host.cpp` forwards THPInit / THPVideoDecode / THPAudioDecode
  (fn_8032D5A8 / fn_8032A274 / fn_8032D644) to Aurora's THP module (`AURORA_ENABLE_THP ON`,
  aurora::thp); output = GX-tiled I8 planes as on the Wii, host-endian s16 audio.
* Big-endian file data swapped once: header/component infos on open (moviePlayerOpenFile), the frame
  header (next/prev size + component sizes) after each read (read thread movieIoThreadMain), the
  frame offset table and the whole in-memory movie (moviePlayerStartTransfer), volume table lbl_80390B58.
* Split file statics mapped onto the Wii objects (player lbl_80420420, queues/threads of the
  read, video and audio units), message queue senders/receivers with 32-bit slots fixed.
* Audio: THPPlayerInit is forced to mode 0 on the host (the sound engine has no AI callback to
  chain); snd_output.cpp mixes the AI block host-endian in right/left order.
* Audio timing (fix 2026-11-23, branch fix-thp-audio): the AI DMA callback (thpAudioDmaCallback, one
  96-sample block per call) runs as a posted interrupt, several ms after the mixer asks for it.
  The mixer used to read the block only if that callback had finished within the same 3 ms
  frame, so ~75 % of the movie audio frames were silent and blocks were skipped (chopped
  noise). Now every completed callback appends its block to a FIFO and the mixer keeps 8-64
  blocks (adaptive) queued or in flight (`FE10_TRACE_AI=1` prints blocks/underruns per second).
  The idle loop (fe10_idle_pass) now also delivers pending interrupts at once; before, they
  waited for a preemption signal that happened to land in game code. And
  fe10_os_console_ns was 1000x too large, which made the fast-forward mixer pacing run away.
  Check: title movie gop_no_g, 4096-sample chunks vs an ffmpeg decode: 90 % > 30 dB, all > 20 dB
  (median 39 dB = ADPCM rounding difference), speed ratio 1.0001 (fast mode, deterministic).
* Draw-queue callback moviePlayerDrawScaled takes its colour by address (drawQueuedObject case 12, Wii ABI).
* s1.thp in this dump (RFEE01 Rev 1 WBFS) has ~74 KB of garbage at 0x5f5c00..0x608000
  (alternating 16-byte patterns: AES-decrypted blank sectors), over frames 322-325; all other
  21 movies walk cleanly and a fresh `dtk vfs cp` gives the same bytes. The game itself cannot
  play past it: in Dolphin the read thread takes a garbage frame length, OSReport "DVDRead():
  specified area is out of the file" and the picture freezes ~11 s in for good (2026-11-21).
  The host read thread (movieIoThreadMain) recovers instead (branch port-thp-fix): a damaged frame
  (component sizes beyond the frame, audio channel larger than its component, implausible next
  size) is replaced by the last good frame with silenced audio; when the next size is garbage
  it resyncs on the first offset where three frames link up (frame size = header + components
  padded to 32, holds for every frame on the disc) and emits one held frame per lost frame, so
  the frame count and the end of the movie stay right. s1: frame 322 held, 323 + 2 more held,
  resync at 0x6090c0, the whole 148 s intro plays. `FE10_TRACE_THP=1` logs it.

## Map unit poses (branch port-pose, 2026-11-16)

Symptom: Micaiah, Edward and the bandits on bmap0101 lay almost flat with limbs spread.
Cause: map unit skeletons use rotation order 7 (`+0xEC & 0xF`, set at runtime), the
sine-table path of rA matrixFromEulerDegrees, which converts the angle with `__cvt_fp2unsigned`
(fn_8028C1A0). All game callers declare it `(f32)`, the host definition in os_rvl.cpp took
a `double`, so it read d0 instead of s0 and returned 0: every joint rotation (R and joint
orient) became the identity. Fixed by taking a `float`.

Check tool: `FE10_TRACE_POSE=NODES[:EVERY[:MAX]]` prints the local node matrices after
gAnimModelUpdate for models with NODES nodes (Micaiah `ymu/mikaya1` = 50); compare with
`GNode.local_matrix` of `GAnim.sample` in tools/formats/gmodel.py. After the fix wait_1.ga
matches to 0.0007. Lesson: host definitions of MWCC runtime helpers must use the argument
type the game's prototypes use (f32 arrives in s0 on arm64, a double in d0).

## Fast forward for test runs (branch port-fast, 2026-11-16)

`FE10_FAST=1 FE10_OFFSCREEN=1` runs the game as fast as the Mac can compute and draw the
frames, for autopress test runs and agent playtests (`playtest.py --fast`). Measured with
press6.txt and the HD pack: frame 14100 after 27 s instead of 238 s (8.8x), frame 24100
after 53 s. Screenshots at the same frames show the same scenes as a normal run (differences
only in not frame-locked animation: menu emblem, THP background movie phase).

* Clock (os_rvl.cpp `gFast`, `gSkip`): while every game thread is blocked, the console clock
  jumps to the next alarm (normally the next VI retrace) instead of waiting for it. The game's
  idle function (OSSetIdleFunction thread, taskRootIdleFunction, priority 31) spins in game code and
  never blocks, so the timer thread signals it (SIGUSR2 -> preemptHandler -> poll ->
  `idleSkip`) and the jump happens on the CPU at that poll point. Game code sees time pass
  normally while it runs and gets every retrace one by one: frame-keyed `FE10_AUTOPRESS` and
  `FE10_SHOT` hit the same frames. `FE10_FAST_IDLE_US=N` lets the idle thread spin N us per
  frame first (default 0). `FE10_TRACE_FAST=1` prints retraces, rendered frames and skipped
  time every 300 retraces.
* `FE10_OFFSCREEN=1` (or `=WxH`, default 2560x1660 like a window on this Mac): Aurora with
  `AURORA_SURFACE_HEADLESS`. A window caps fast forward at the display rate (CAMetalLayer
  nextDrawable, ~120-170 fps even with vsync off); offscreen nothing waits for the display and
  no window opens on the desktop. No keyboard/controller input, `FE10_SHOT` works as usual.
* Input (gx_aurora.cpp fe10_KPADRead): Aurora samples the remote in real time (~200 Hz). In
  fast forward many reads came back empty; the game then rebuilt its pad object as another
  subclass every other frame and saw a held button as a new press each frame (the title took
  the PLUS press at 830 that a normal run ignores). While fast forward is on every read returns
  exactly one sample (newest, edges merged; or the previous one without edges).
* Sound (snd_output.cpp): the mixer is paced by the console clock (`fe10_os_console_ns`)
  instead of the device, so voices, streams and AI callbacks stay in step with the game; the
  output is muted (WAV copy via FE10_SND_WAV still records).
* Vsync is off while fast forward or turbo is on (mods.cpp applyGraphics).
* Interactive: the turbo setting "Max" in the mod menu page "Tempo" (`[speed] turbo_factor =
  max`) switches fast forward on while the turbo key is held/toggled.
* Found on the way: rJ drawQueuedObject (2D prims) and rG tileSpriteDraw (font glyph quads) wrote
  every vertex through a store fault on the write-gather pipe; they use fe10/wgpipe.h now
  (TARGET_PC only, ppcheck identical). That was about two thirds of the main thread's time.
  The other compiled files followed (branch port-wgpipe, 2026-11-16): 47 more game files
  (exact, equiv, wip) use fe10/wgpipe.h under TARGET_PC (scalar `#define X (*(volatile T*)0xCC008000)`
  -> lane, union macros -> `fe10_wgpipe`, pointer locals -> `auto* p = &fe10_wgpipe.lane`),
  ppcheck identical for all 50 edited files. `FE10_TRACE_WGPIPE=1` counts the stores that
  still take the fault path per function and prints them at FE10_QUIT_FRAME: with press6.txt
  to frame 24100, 1.51 million before (minimapUnitMarkerDraw/fn_800F22E8 map units, screenRectDrawColourAtDepth/
  screenRectDrawCornerAlpha models, textureRectBlurDraw, mapWaterReflectionRender, movieFrameQuadDraw, ...), 0 after; run time 52-56 s
  -> 48-49 s (about 10 %); screenshots at 11 frames identical except not frame-locked
  animation, which varies the same between two runs of the old build. THP read thread
  movieIoThreadMain: a frame whose audio header claims more data than its component (s1.thp frame
  322 in this dump) is reported as a read error; fast forward decoded it and crashed in
  THPAudioDecode.


## Render skipping (branch render-skip, 2026-11-22)

For automated runs (bot, playtest.py, oracle). Normal play does not change: everything is off
by default.

**Usage**

    FE10_FAST=1 FE10_OFFSCREEN=1280x830 FE10_RENDER_EVERY=8 build/port-gfx/fe10_host orig/RFEE01/files
    tools/port/playtest/playtest.py --fast --render-every 8 ...

* `FE10_RENDER_EVERY=N` (N > 1): only every N-th frame is drawn (frame number % N == 0), plus
  the frames listed in `FE10_SHOT` and the frame after a bot `shot`. The game logic still runs
  every frame and calls every GX function.
* In skipped frames Aurora's command processor applies all state commands but drops draws, EFB
  copies (GXCopyTex/GXCopyDisp) and clears (`port/aurora-patches/0005-render-skip-draws.patch`,
  new FIFO command `GX_AURORA_SET_SKIP_DRAWS`, `AuroraSetSkipDraws()`). The Aurora frame is not
  ended: no recording, no GPU submit, no present, no `texture::end_frame`. The ImGui overlay
  (mod menu) is only built in drawn frames (`fe10_gfx_skipping()`); the mod/input/gameplay
  hooks run every frame.
* Anything the game could read back is decoupled from Aurora in the port anyway: GXPeekZ is an
  inert stub, the game uses no draw-sync tokens or perf counters, GXDrawDone still waits on the
  FIFO, EFB copies live only on the GPU, VI retraces and their callbacks come from the OS layer.
* Visual only: a texture the game copies from the EFB in a skipped frame (transitions, blur)
  keeps its older content in drawn frames. Drawn frames still differ from N=1 by only
  0.03-0.3 % of the pixels.
* In fast forward (`FE10_FAST`) draws wait for their pipeline (`AuroraSetDrawsBlocking(true)`
  every frame, `gx_aurora.cpp` `drawsBlockingForFast`). Without it, fast forward ran a whole
  battle before the pipelines were ready (flat blue 1-6 battle, 2026-12-15). Normal play waits on
  the render thread instead, see "Missing and stretched geometry while loading".
* `FE10_TRACE_FAST=1` reports `render skip: every N, ... drawn, ... skipped, GXCopyTex ...`
  every 300 frames; `FE10_TRACE_RETRACE=1` prints the VI retrace count per frame.

**Fast-mode fix (same branch).** The old fast mode spent ~70 % of the time in
VIWaitForRetrace, because the jump to the next retrace only came when the timer thread poked
the spinning idle thread. Now (`os_rvl.cpp`) `fe10_idle_pass` skips ahead at once when the
background process tree 9 (`lbl_803E4E60[9]`) is empty, `handTo` wakes the timer thread when
the CPU goes to the idle thread, and in fast mode the timer waits at most 20 µs on `gTimerCv`
instead of `usleep(200)`. Without FE10_FAST (and without turbo "Max") nothing changes.

**Measurements** (seconds from process start, `FE10_OFFSCREEN=1280x830`):

| Scenario (frames) | old fast mode | N=1 | N=2 | N=4 | N=8 | N=16 |
|---|---|---|---|---|---|---|
| Prologue battle scene (6000) | 17.3 | 7.9 | 5.3 | 4.1 | 3.4 | 3.2 |
| 1-5 enemy phase with AI (8049) | 27.0 | 10.6 | 7.6 | 5.9 | 5.2 | 4.9 |
| Base: save, next chapter to the map (9190) | 30.5 | 7.1 | 5.2 | 4.1 | 3.5 | 3.3 |

Above N=8 there is little gain (the rest is game logic, GX encoding and boot). Recommended for
bot runs: `FE10_RENDER_EVERY=8`.

**Determinism.** Same inputs and RNG seed at map start, state compared with
`oracle.py compare` (units, game state, convoy, flags, RNG): 0 differences for N=1..16 against
the old build in the prologue battle, the 1-5 and 2-3 enemy phases, base menus and
save/next chapter/load. Known noise independent of N: fast mode lets the console clock run while
game code computes, so a slow boot frame can let one extra retrace pass; retrace-timed
animations can then be 1-2 frames apart between runs (game state is not affected).

## Tutorial demonstration map (branch port-tutmap, 2026-11-16)

"Watch the Tactics: Cooperation tutorial?" -> Yes loads zmap/tutorial01 and showed only green
triangles (Anna's text, menus and tile markers were fine). Cause: the GXSetArray shim bounds
each array's upload size by the next array base it has seen (so an array does not reach into
the next one), and those bases were kept forever. The tutorial map is loaded into the heap
memory the prologue map (bmap0101) used, so stale prologue bases cut the tutorial's position
array (7098 vertices, 42 KB) to 5.5 KB and the normal array to 5.7 KB; vertices past the cut
read as zero. The base set is now a map base -> last frame set, and bases not set in this or
the previous frame are dropped (gx_aurora.cpp flushArrays). Raising the 64 KiB cap or
FE10_ARRAY_NOBOUND instead overflows Aurora's per-frame storage buffer (abort in
push_indices).

Input to reach it (fresh NAND, `--fast --sound`; without sound the prologue intro waits):
new_game.scn up to the slot, then `press 5300 2` and `press F 2 5` every 400 frames from
5700. Prompt at ~23400-23800, demonstration from ~24000, map with both units at ~24300.
Next stop: the demonstration's battle preview (frame ~31000, after "In this case, there's only
one enemy") crashes in rE battleSeqEventInit: BtlProc and Handle (fn_800ECCCC.c) are host-layout
views of Wii-layout objects (`HandleActor(h)` reads a 64-bit pointer from a 32-bit slot).

## Outline of the characters (2026-12-31)

The game draws a dark line around the characters, on the map and in battle: `textureRectBlurDraw` copies the picture's
alpha and darkens the places where two readings of it, half a console pixel apart, differ. At a higher resolution that
line became several pixels wide, with visible steps. `fe10_outline_step` (`gx_aurora.cpp`) makes the distance half a
pixel of the real frame buffer, so the line is about one pixel wide at every resolution; at 1x nothing changes. There is
no setting for it. Seen on macOS at 1920x1100, on the map and in a fight; not compared with Dolphin.

## Dark lines across portraits (2026-12-12)

A portrait (`Face/*.cms` image 0) has transparent holes where the eyes and the mouth go; `faceEyeDraw` and
`faceMouthDraw` draw these as sprites exactly the size of the hole. Above 1:1 scale a pixel centre can lie exactly on the
common edge (at 1440 lines the scale is 45/14: every 14th line of the 608x448 picture): the sprite does not cover its
bottom edge, the portrait samples the hole, and the background shows as a one-pixel line. Seen with `MICAIAH_B` at
3440x1440, under one eye and under the mouth.

The first fix (sprites 1/32 unit larger on each side; 84 of 87 pictures with a line before, 0 after) drew the
overlapped pixels twice: a translucent portrait (dimmed behind the Items menu, `IKE`) showed a one-pixel bright
line there instead. Sprites are exactly the size of the hole again, and the portrait and its sprites are both moved
by 1/64 unit (`FACE_POS`, `TARGET_PC`), so that no pixel centre lies on the common edge (2026-12-14).

With 4x MSAA thin lines stayed around the eyes and the mouth of the original portraits (2026-12-24). A sprite covers a
pixel at its edge only in part, while the portrait's texture is read once, at the pixel's centre: there the hole, so
the background shows; on the other side the sprite overlaps the portrait, a bright line on see-through portraits. Now
`fe10_prim_over_hole` marks the two sprites (free byte +6 of the 2D command) and with MSAA `fe10_prim_snap`
(`gx_aurora.cpp`) puts their edges on pixel edges, with the UVs along: they cover the pixels whose centre is inside, as
without MSAA. All other quads stay as they are. Checked at 2560x1440, 1920x1080 and 4:3: a talk of the prologue
(9 to 17 lines per picture before, 0 after) and the Items menu; HD portraits had no lines before and have none now.

## Textures rewritten in place (2026-12-13)

Aurora decodes a texture object once and keeps the result until the object is initialised again or its data version changes; it does not watch the
pixels, and its `GXInvalidateTexAll` does nothing. The game rewrites the pixels of several textures and draws with the same `GXTexObj`: the light
mask of the fog-of-war maps, the ripple and heat-wave offsets, the dissolve and the tinted sprite palettes. They kept their first picture.

Every one of them calls `DCFlushRange` after writing. `os_rvl.cpp` passes that call to a hook of `gx_aurora.cpp` (null without graphics), which counts
flushes per address range. At `GXLoadTexObj` / `GXLoadTlut`, an object whose data was flushed since its last load gets a new data version, so Aurora hashes the
pixels again and uploads them if they changed. Cost on chapter id 35: 224 ranges known, 0.36 s of lookups in 14,200 frames.
Seen working: the light mask (ORACLE.md, "Pictures of 26 maps"). The other effects were not compared with Dolphin.

## Missing and stretched geometry while loading (2026-12-22)

Report from a Windows tester: "when stuff is being loaded in, you can have a lot of missing geometry and vertex
explosions". Two separate faults, both in shared code (Mac and Linux too).

**Missing geometry.** Aurora compiled pipelines on one worker thread and dropped every draw whose pipeline was not
ready. With an empty cache (first start, new version, new GPU driver) that is not "a frame or two": the 1-5 map
appeared piece by piece for about a second, and the fighters of the first battle stayed invisible for about two
(RTX 4080, i7-13700; about 220 pipelines, 8 s of compile time up to the end of that battle). Aurora patch 0008:
the render thread waits for a pipeline that is still compiling (`get_pipeline`), and up to four threads compile. The
picture now stands still instead, once per new scene and only until the cache is filled: about 1 s at the
map load and again at the first battle.

| compile threads | total wait, map load + first battle |
|---|---|
| 1 | 7.8 s |
| 2 | 4.7 s |
| 4 | 3.3 s |
| 8 | 2.7 s |

**Stretched geometry.** Aurora reads vertex arrays, matrices and textures on its FIFO thread, a little after the
game issued the draw. The game frees models in the middle of a frame, and the block can be cleared or filled again at
once. Seen in the unit overview of 1-9's preparations (the commander's model next to the list changes with the
cursor), with battle models on the map: the old model was drawn with zeros or with the new model's vertices, and
grey triangles covered the screen for one frame. It needs a busy CPU, so it showed mostly while loading. A second
cause gave the same picture: array bases of the freed model cut the arrays of the new one short (`flushArrays`).
Now every free (`fe10_on_mem_free`: `os_mem.c`, `heapover.cpp`) waits for the draws issued so far
(`AuroraGXWaitDraws`, Aurora patch 0009) and forgets the array bases in the block, and arrays with a known extent
are no longer bounded by their neighbours.

Windows checkouts that were built before these patches: delete `deps/aurora/.fe10-patched` once, so that the build
applies the whole series again (the Mac and Linux scripts notice it themselves).
