# Text: messages (`Mess/*.m`) and fonts (`Fonts/*.cms`)

Readers: `tools/formats/mess.py`, `tools/formats/font.py`.

## Message files

`Mess/*.m` are uncompressed [IS binary containers](containers.md#is-binary-container)
with **no pointer table**. Each label is a message ID and points at a
NUL-terminated string in the data region.

**Writer alignment (RFEE01 rev 0, macOS ARM64, 2026-12-16).** Align the start
of each text in the data region to four bytes, including newly appended messages.
A local rebuild of `e_common.m` and `e_c0101.m` with tightly packed text produced
truncated names in the HUD and a null page fault in `talkLinesFull` during
`TalkEvent`. With padding after each NUL, the same placements and script showed
the correct names, objective and native dialogue. The [editor writer](../../port/editor/compile.cpp)
retains the original table and appends aligned replacements. See the [synthetic
table test](../../port/editor/tests.cpp) and [live test](../../port/editor/engine_tests.cpp).
This observation covers those two English tables on that host.

* Language by prefix: none = Japanese, `e_` = English (US). The US disc only
  has these two sets (plus language variants of a few other files).
* File naming: `c0314.m` / `n0314.m` = chapter texts (Part 3, chapter 14;
  `c` and `n` split the script — the meaning of the split, e.g. "chapter" vs
  "narration/base", is unverified), `common.m` = UI and system text (`MP_*`
  stat names, `MESS_*` shop texts, `MDIE_*` death quotes), `dic.m` glossary,
  `yell*.m` battle quotes, `gmap_N.m` world-map narration, `tut.m`
  tutorials, `intro.m`, `ending.m`, `epilogue.m`, `digest.m`, `movie.m`,
  `videomode.m`.
* Label prefixes: `MS_` scene text (`MS_0314_OP_01` = chapter 3-14, opening
  scene 1; `_ED_` ending, `_BT_` boss/battle talk, `_TK_` talk command,
  `_VIL_` village), `MID_` base conversations, `MP_`/`MPID_`/`MJID_`/`MIID_`
  names, `MDIE_` death quotes, `MMY_`/`MYELL_` battle yells.
* The US build has 25,910 strings in 214 files; all decode cleanly as
  Shift-JIS with the tokenizer below.

### Encoding

Shift-JIS. English text is ASCII. Bytes `0x01..0x12` (except `0x0A`) start
control commands; `0x0A` is a line break inside a balloon. `#` starts an
inline formatting code (UI text). `@{0}` style placeholders appear in UI
strings that are filled by the game (`MESS_EDU_EXP_ASSIGN_CONFIRM`).

Example (`e_c0314.m`, `MS_0314_OP_01_04`), rendered by `mess.py`:

```
[FL:MICAIAH,PELLEAS,TAURONEO][BO][R上下会話][Speaker:01][ec][Say:1D]You can't
be serious, Your Majesty![eo][A][F:*][F:H]
[Speaker:10][F:s][Say:0D]But, I am. [W3]Don't you see?![W4]
```

### Control commands

Argument layout comes from the generic skipper in the text-box code
(8026C000.c, function around 0x8026FF44) and the conversation interpreter
**messageRunControlCode** (`80148000.c`). The meanings are from that interpreter; where
the effect is only a flag write, the meaning is a guess and marked so.

| Byte | Args | `mess.py` tag | Meaning |
|---|---|---|---|
| `01` | 1 char | `[F:c]` | per-speaker face/balloon command, see below |
| `02` | 2 chars | `[xy]`, `[Wn]` | two-letter command, see below |
| `03` | 3 chars | `[3:xyz]` | only `DFC` seen: reset a dialogue flag (guessed: "default face/camera") |
| `04` | `field\|` | `[...]` | one `\|`-terminated field; first letter(s) = subcommand |
| `05` | `fields\|...\|\|` | `[FL:a,b]` | list of fields ending in an empty field |
| `07` | 2 hex digits | `[Speaker:XY]` | make face slot X the current speaker, balloon/window Y; animates the switch |
| `08` | digit + `D`/`L`/`R` | `[Say:SD]` | open a speech balloon for slot S with tail direction Down/Left/Right, then render the following text (messageCmdSelectWindow) until the next stop code |
| `09` | – | `[CloseSpeaker]` | remove current speaker's face and balloon, wait (messageCmdRemoveSlot) |
| `0A` | – | newline | inside a balloon: line break; between commands: close/reset balloon |
| `0B` | 2 chars | `[B:..]` | skipped by the interpreter (no effect) |
| `0C` | 2 hex digits | `[Select:XY]` | select slot X / window Y without the speaker-change animation (used before `0F`/`09`) |
| `0D` | 2 chars | `[Assign:..]` | attach a face object to the current slot (messageParseWindowSpec, faceSlotFindById) |
| `0E` | digit + D/L/R | `[SayNoWait:SD]` | like `08` but does not stop |
| `0F` | – | `[CloseSpeakerNoWait]` | like `09` without waiting |
| `10` | – | `[NewPage]` | clear balloon, continue with next page |
| `11` | – | `[A]` | wait for button press |
| `12` | – | `[Yield]` | stop for one update |
| `00` | – | – | end of string |

`01 c` (target = current speaker's face):

| c | Effect |
|---|---|
| `a` / `s` | set / clear face flag 0x800: with it the usual mouths (images 5 to 7), without it the others (2 to 4), a smile |
| `*` | close balloon (sets 0x100) then behaves like `@` |
| `@` | finish the balloon (rectNodeReleaseParentThunk) |
| `H` | wait until the balloon is hidden (re-executes itself until done) |
| `G`, `P` | start a special window effect (talkTextDissolveStart / messageCmdClearLines), used in world-map texts |
| `I`, `J`, `S`, `c` | set global message flags (0x30000, 0x1, 0x10000, 0xD0000) |
| `g` | set flag 0x30000 and reset a face property |

`02 xy`:

| xy | Effect |
|---|---|
| `w0`..`w8` | wait 2^n frames |
| `mc` / `md` / `mo` | mouth closed / default lip-sync / open (used around "……") |
| `ec` / `eh` / `eo` / `eO` | eyes closed / half / open / alternate |
| `bn` / `bf` / `bs` | blink mode normal / fast(?) / stop(?) |
| `f+` / `f-` / `f,` | fade face in / out |
| `F0`..`F3` | screen fade variants (fadeOverlayStartMapped types 2, 3, 5, 6) |
| `BO` | balloon option flag 0x8000 (unless disabled by settings) |
| `KH` | stop the "talking" state of all 9 face slots |
| `O<hex>` | set window option byte |
| `PH` / `PL` | face placed high / low |
| `VW` | wait until the current voice clip ends |
| `v<n>` | fade out voice channel n |
| `WO` / `WX` | set / clear flag 0x1000 |
| `sd` / `se` | set / clear flag 0x8 (guessed: skip disabled/enabled) |
| `nc` | clear flag 0x40 |

`04` subcommands (one `|`-terminated field):

| Field | Effect |
|---|---|
| `R<name>` | conversation background: look up `RID_<name>` in `s/rect.bin` (messageCmdShowPicture) |
| `B<name>` | background change with fade (messageCmdSetBackgroundByName + screen fade) |
| `b<name>` | background change without fade |
| `S<name>` | play sound / BGM by label (soundSfxStart) |
| `V<ch><name>` | play voice `<name>` on channel `<ch>` |
| `W<n>` | wait n frames (scaled by text speed) |
| `s<n>` | set text speed |
| `FT<n>` | set fade time |
| `NF<slot><name>` | load face `<name>` into `<slot>` mid-scene |
| `rk<name>`, `rb<name>` | resource load / background by resource name |

`05` subcommands (field list):

| First field | Effect |
|---|---|
| `FL` | face list: up to 16 names, each becomes `FID_<name>` and is looked up in `Face/facedata.bin`; certain names (IKE, MICAIAH, ...) are swapped for costume variants depending on story progress (talkFaceIdFromPerson) |
| `rc` | `rc|name|a|b|c|d|e|` rectangle/illustration placement (scriptRectSetCurve) |
| `FX` | `FX|name|n|` start a screen effect |

**A conversation on the map**, as 493 of the 519 disc messages named `_BT`, `_TK`, `_VT` or `_EV` have it and as `port/editor/build.cpp` writes it (played with new faces, 2026-12-22, macOS ARM64, Rev 0):

- It starts with `[FL:A,B]` and `[R上下会話]`. In `[Speaker:XY]`, X is the place of the face in that list and Y the window: 0 is at the top left, 1 at the bottom right. 4 and 5 exist too and were not tried.
- `[Say:YD]` opens the balloon of a face that has just come. The next lines of the same face only need `[Speaker:XY]`.
- `[A]` and a line break end a balloon, `[A][NewPage]` goes on in it. A balloon holds three rows of about 36 characters.
- Before another face takes a window, `[CloseSpeaker]` sends the old one away, after `[Select:XY]` when it is not the one that spoke last.
- The name on the balloon is the message of the face's record (`facedata.bin` +0x08), not that of the unit.

**A scene in front of a picture**, as `port/editor/build.cpp` writes it (2026-12-25, macOS ARM64, Rev 0; `script_checks/scenes`):

- `[FL:...]`, `[BO]`, `[R背景会話]`, then `[B<name>]` for the picture. The faces are the large ones, `L_` and the name.
- The window number is the place: 0, 5, 1, 2, 3, 6, 4 from left to right, and 7 off the screen, for a voice. The engine darkens whoever does not speak. Eight faces and sixteen names are its limits.
- `0x0A` only starts a new row: the text scrolls on. `[NewPage]` empties the window, so one stands between the lines of a scene.
- The window holds three rows of about 44 characters (the disc goes up to 50 with narrow letters).
- In the disc's English scenes every "..." (1359 of 1359) is `[mc]...[md]`; `[w4]` usually follows a sentence and `[w2]` a comma.
- A text on the world map is `[BO][RGMAP会話]` instead, with `[FL:...]` only for the name, and the script shows the portraits ([maps_events.md](maps_events.md#5-the-world-map)).
- Over what the script shows (2026-12-25, `script_checks/frames`), the window is `[R背景なし会話]`, the same with portraits, or `[Rのみ会話]`: a low window without portraits, with the name of the speaker. Neither has a `[B<name>]`.
  Without `[FL:...]` the plate for the name is not there either, with `[Rのみ会話]`, `[R背景のみ会話]` (which takes a `[B<name>]`) and `[RGMAP会話]`. `[R背景上下会話]` is two balloons over a picture.
- `[F:s]` changes to the first set of mouths (a smile, on the faces looked at) and `[F:a]` back.

### Inline `#` codes (UI text renderer, `800C8000.c`)

Parsed by the string renderer near 0x800CB928; numbers are fixed-width
decimal digits (hexDigitsParse).

| Code | Meaning |
|---|---|
| `##` | literal `#` |
| `#Ann` | alpha |
| `#Rnn` `#Gnn` `#Bnn` | colour channel |
| `#Cnn` / `#c` | palette colour on / restore |
| `#Fnn` | switch font |
| `#Pnnn` | inline icon (3 digits), e.g. `#P011` axe icon |
| `#Snn` `#Xnn` `#Ynn` / `#s` `#x` | scale both / x / y, and reset |
| `#E` `#e`, `#O` `#o`, `#K` `#k`, `#Inn` `#i`, `#D` | style toggles (unverified) |

## Writing messages

`mess.py build IN.m EDITS.json|EDITS.tsv -o OUT.m [--escaped] [--compact]`.
EDITS is `{id: text}` (the shape of `mess.py --json`; `null` deletes a message) or lines
`id<TAB>text` (`\n`, `\t`, `\\` escapes). Unlisted messages are kept; ids not in the file
are added. Text uses the tags `mess.py` prints (`[Speaker:01]`, `[Say:1D]`, `[A]`,
`[NewPage]`, `[FL:A,B]`, `[F:*]`, `[W4]`, `[R...]`, a bare two-character tag is a 0x02
command, ...). Characters must exist in Shift-JIS.

Literal `[` is ambiguous in the plain dump (`@[A]OK` is text on the disc but `[A]` is also
the wait-for-button command). `mess.py FILE --json OUT --escape` writes `[[` for a literal
`[` and `build --escaped` reads that form: **exact inverse**. Without `--escaped` a bracket
pair is read as a tag only if it is one of the known forms (names above, `NAME:a,b` for
`FL`, `rc`, `FX`, a field starting with `R B V F s W N b`), everything else stays text; a
literal `[A]`, `[Select..]` etc. must then be written `[[A]`.
Layout written: labels sorted by name (as on the disc); unchanged messages keep their
offsets, edited and new ones are appended (`--compact` repacks all, sharing equal strings). Every
text written starts on a 4-byte boundary, as all 4,202 of the disc's `e_common.m` do (added 2026-12-19,
after the in-game run below; "Writer alignment" above says why).

Verified (2026-12-19, RFEE01 Rev 1): all 214 `Mess/*.m` rebuilt with no edits are
**byte-identical**; for all 25910 messages `encode(render(raw, escape))` equals the raw bytes
(0 failures). The unescaped plain form round-trips all but 281 messages (literal `[A]`-like
text). Edit tests (change, add, delete, compact) pass. In the game (2026-12-19, port on Windows
x64, Rev 1, `tools/port/script_checks/formats/check.sh`): the game read the new text. The
`0x02` argument `WO` (5 uses) is written `[WO]`; `[W<digit>]` is the wait command `w<digit>`.

## Fonts (`Fonts/*.cms`)

LZ10-compressed bitmap fonts. `talk` = dialogue, `system` = menus, `fe_font` =
Ancient Language script (text after `#F01`), `alpha` and `bigkana` = large title glyphs, `ruby` = furigana, `debug`. `_w`
variants are for 16:9.

```
0x00 u16 0
0x02 u16 first_code          0x0020
0x04 u16 last_code           e.g. 0xEA74 (Shift-JIS)
0x08 u16 line_height         talk: 24, system: 20
0x0A u16 ?                   0x0C u16 ascent? (talk: 19)
0x16 u16 sheet_bytes         0x8000
0x18 u32 sheet_count         talk: 23
0x1C u32 sheet_width         256
0x20 u16 sheet_height        256 (ruby: 128)
0x22 u16 glyph_table_offset  0x30
0x24 u32 texture_offset      = end of glyph table
0x28 u32 texture_size
0x30 glyph[], 16 bytes, sorted by code:
     u16 code, u16 sheet, u16 x, u16 y, u8 w, u8 h, u8 x_offset,
     u8 y_offset (baseline-relative), u8 advance, u8[3] 0
     sheets: GX I4 texture data (4-bit alpha, 8x8 tiles)
```

`talk.cms` has 4113 glyphs (Shift-JIS kanji and kana plus ASCII). Verified by
rendering the sheets (`font.py Fonts/talk.cms OUTDIR`) and checking glyph
rectangles; the meaning of the two unnamed header fields is not confirmed.

Porting note: for a native port, a TTF font can replace these, but keeping
the bitmaps preserves the look; the glyph table maps straight to a texture
atlas.
