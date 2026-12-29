# P4: sound on the host

Status (2026-11-14): **real audio output.** The game's sound calls go to a host sound engine
that plays music, voices and sound effects through CoreAudio (macOS now; the same code path
is RemoteIO on iOS). The game does not reach its title screen yet (graphics thread, P4_GFX.md),
so the in-game path is exercised with `FE10_SND_TEST` (below); offline renders match the
reference decoders sample for sample.

## Design

FE10's nw4r::snd is decompiled (lib/ogws, FE10 layouts), but compiling it for the host would
need the whole 32-bit/big-endian treatment again (its objects live in Wii-layout game memory,
its file readers read big-endian archives in place). Instead the host replaces the library
below the entry points the game calls:

```
game sound manager (src/game/rS_8023FD30, 0x8024CAD0-0x8025EBF0)   unchanged logic
   |  86 nw4r::snd / AI / AX functions (gen_data.py forwards fn_X -> fe10_<SDK name>)
port/rvl-extra/snd_nw4r.cpp     shims: handles, proxies, archive/player/heap objects
port/rvl-extra/snd_engine.cpp   sounds, seq/wave/stream players, channels, voices, mixer
port/rvl-extra/snd_archive.cpp  RSAR 1.4 reader (memory-mapped), WaveInfo
port/rvl-extra/snd_output.cpp   mixer thread (3 ms frames), CoreAudio / WAV / null, AI DMA
```

* **Formats** (docs/formats/sound.md): the .brsar is memory-mapped once; every group is
  "resident" (`LoadGroup` succeeds at once, the sound heap only counts levels). Streams are
  mapped per sound from `Sound/strm/`. A missing stream (3 US voice clips) fails the start,
  like the Wii.
* **Behaviour** follows the decompiled FE10 nw4r: MML parser (all commands incl. FE10's 0xB1
  env hold, variables, calls/loops, random/indirect args), track/channel parameter formulas,
  envelope (attack table, dB-square sustain, release), LFO, sweep/portamento, bank region
  lookup (range/index tables), wave sound note 0, stream track volume/pan, BasicSound fades in
  game frames (`SoundArchivePlayer::Update`), player sound limits with priority eviction,
  voice stealing by priority, PAN_CURVE_SQRT stereo panning, 3D volume/pan (Sound3DCalculator,
  stereo).
* **Mixing**: 32 kHz (the Wii DSP rate), 96-sample frames, DSP-ADPCM/PCM16/PCM8 decoding,
  linear interpolation for rate/pitch, per-frame volume ramps. CoreAudio converts to the
  device rate. The output ring runs ~40 ms ahead.
* **Proxies**: a started sound is a 0x80-byte block in the window; SoundHandle slots (4 bytes
  in game objects) hold its Wii address and are cleared when the sound ends. The game writes
  ambient volume/pitch/pan into it at +0x30 (BasicSound::mAmbientParam); they are applied every
  frame.
* **Effects**: AUX A/B/C sends per voice (MML fx sends, wave-sound info, `SetFxSend`, the
  ambient fx send at proxy +0x40). The game appends FxReverbHi to AUX A and FxChorus to AUX B
  (soundSystemInit); snd_fx.cpp runs them in float: the reverb is AXFXReverbHiExp (pre-delay,
  three combs, two allpasses, damping, last allpass, crosstalk; early reflections are off in
  FE10), the chorus is AXFXChorusExp's modulated delay with linear instead of 4-tap
  interpolation. Their output returns into the main mix. `ClearEffect` silences a bus.
* **Low-pass**: nw4r's lpf scale (track 0xD8, `SetLpfFreq`, ambient +0x44) to
  `32000 * 2^(10 (x - 1))` Hz, off at 16 kHz and above, as an AX one-pole filter per voice.
* **AI DMA** (THP movie audio): the game's 0x180-byte blocks (= one 3 ms frame of BE stereo)
  are mixed in; the game's DMA callback is posted as an interrupt per frame.

Verified: streams equal `tools/formats/brstm.py wav` (max error 1 LSB, also across the loop
point after a 200-sample settle: the ADPC table holds encoder history); wave sounds equal
`brsar.py wav` resampled (max error 1.8 LSB); sequence sound effects render with plausible
lengths and levels (no reference renderer). In the game: BGM_TITLE1 and SFX labels play
through the game's own manager (`soundBgmStartInSlot`, `soundEnvStart`), slots, ends and handle clearing
work.

## Game-side changes (src/game/rS_8023FD30, host branch only; ppcheck: MWCC input identical)

* Player classes (`SndPlay`, `PlayerBase`, `SndPlayer`, `SndPlayerU`, `SndBase`, `SndObj`,
  `UP`) converted to the MWCC vptr layout with `vconv.py --force`; their pointer members are
  ptr32; hand-written vtable stores go through `SND_SETVT` (FE10_SETVT on the host).
* Sound table records from `sound_data_*.cms` are big-endian file data: `SndCfg`/`UCfg` use
  `FE10_BP32`/`fe10_sbe16`/`FE10_BE16`; label words read with `SND_REC_U32`/`SND_CFG_LABEL`.
* `soundManagerObjectsStaticInit`: `sEffect` (the archive player, with the game's vtables at +8 and the mix
  floats at +0xE0) is a view of `lbl_8042E798 + 0x294` like in every other file.
* `soundBgmSlotGet`, `soundBgmPauseAll`: the four player pools are the host globals
  `fe10_snd_sPoolA..D`, like sndmgr.h (they hold host pointers).

## Running

| variable | effect |
|---|---|
| `FE10_SND_OUT=null` | no device (frames still produced in real time). The [in-game checks](../../tools/port/script_checks/lib.sh) and the engine tests of Campaign Studio set it, so they are silent |
| `FE10_SND_WAV=file` | also write the output to a 32 kHz stereo WAV |
| `FE10_SND_VOLUME=x` | master volume (default 1.0; 0 = silent test) |
| `FE10_NO_SOUND=1` | no mixer thread |
| `FE10_TRACE_SND=1` | trace prepares, ends, label misses, group loads |
| `FE10_SND_TEST=L1,L2` | after 2 s, play these game labels through the game's manager (`BGM_*` into BGM slot 0, others as SE) |

Offline renderer for the engine alone (no game, faster than real time):

    clang++ -std=c++17 -O2 -Iport/include port/tools/snd_play.cpp port/rvl-extra/snd_engine.cpp \
        port/rvl-extra/snd_archive.cpp port/rvl-extra/snd_fx.cpp -o /tmp/snd_play
    /tmp/snd_play orig/RFEE01/files /tmp/t.wav SE1_SYS_TITLE_LOGO1 STRM_BGM_FE_THEME1@20
    # (add port/rvl-extra/snd_fx.cpp to the compile; SND_FX_SEND=0.5 sends every sound to
    #  reverb and chorus, SND_NO_FX=1 turns the effects off)

Archive labels: `tools/formats/brsar.py ... sounds`; game labels: `tools/formats/sound_data.py
Sound/sound_data_en.cms dump sfx|bgm|voice`.

## Not done yet

* The AX one-pole coefficient comes from the -3 dB formula, not the SDK's AXGetLpfCoefs table.
* Surround/DPL2 output modes, the Wii Remote speaker, `SeqSound` skip/start offsets.
* Wave-sound start offsets into ADPCM start with zero history (exact from the loop table only).
* `SoundArchivePlayer` +0xE0..0xE8 (written by the game each frame) are not used.
* The THP/AI path is untested until the game plays its title movie.
* Output limiter: the sum is clamped; a soft limiter may sound better when many SEs overlap.
