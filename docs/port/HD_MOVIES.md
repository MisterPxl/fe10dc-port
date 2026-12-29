# Your own movies (HD cutscenes)

The game can show your own video files in place of the cutscenes on the disc. Picture
and sound come from your file; length and skipping stay the game's own, and so do the English subtitles. The port comes with no
videos; use your own Blu-ray ([below](#from-the-blu-ray)) or files you made from your own copies.

## Installing

Put the files in a mod folder, with the names of the movies they replace:

```
mods/
  my-movies/
    videos/
      s1.webm
      s3.webm
```

The mods folder is opened by **Open mods folder** in the mod menu (page Mods). Any folder name
works, and you only need files for the movies you want to replace. A file is looked for when its
movie starts, so no restart is needed.

Everything about the movies is on the page **Mods** of the mod menu, below the mod itself:

- **my-movies** (On / Off) switches between your movies and the original ones, also in the middle of
  a movie (your file is read along unseen while it is off). The Original/HD compare key (F2) includes the movies.
- **Movie language**: *Japanese* (default; the Blu-ray has no other language) plays the Blu-ray's sound,
  *English* the game's own under the HD picture. For videos that are not from the Blu-ray the first
  choice is called *Video*. Switching the movies on sets it back to the video's sound.
- **Subtitles**: the game's own English subtitles for the story movies (`s1`, `s3`, `s4`, `s6`,
  `s6_2`, `s7`, `s8`; the others have none). *On* is the default, for the original movies too.

A file `mod.ini` in the mod folder can give the mod a name for the menu (`name = HD Movies`).

## From the Blu-ray

The Blu-ray "Fire Emblem HD Movie Collection" holds ten of the game's long movies in 1080p (`s1`, `s3`, `s4`, `s6`,
`s6_2`, `s7`, `s8`, `s9`, `gop_no_g`, `gop`). Put it into the **mod folder** you choose on the first start
or later in the mod menu under Mods > **Import HD Movies from Blu-ray** (gone once all ten are there), and the port converts them for you, into the mod
`hd-movies`. The folder and its subfolders are searched for:

| Form | Files |
|---|---|
| Blu-ray folder | `BDMV/STREAM/*.m2ts`, also single `.m2ts`, `.mts`, `.ts` |
| Blu-ray image | `.iso`, `.img`, `.udf` (read directly, nothing is mounted) |
| Videos made from the disc | `.mkv`, `.mp4`, `.m4v`, `.mov` (whole disc or single movies, any resolution) |
| ZIP | any disc form above, packed without compression (*store*); unpack a compressed ZIP, RAR or 7z first |

A **copy-protected** disc cannot be read: the port does not decrypt anything and says so.

`tools/mods/hd_movies.py` compares the pictures of each video with the movies of your own game
disc, so names, order and positions on the disc do not matter. It cuts to the exact picture,
adds the game's fades and raises the sound to the level of the game's movies, then encodes VP9 and Opus with the bundled
ffmpeg at low priority. The game can be played meanwhile; each movie is used as soon as it is
done, and an interrupted conversion goes on at the next start. By hand:

```sh
python3 tools/mods/hd_movies.py --files orig/RFEE01/files --mods <mods folder> --src <folder> [--list]
```

(needs numpy, Pillow and an ffmpeg with libvpx and Opus, e.g. from `tools/ffmpeg/build.sh`).

## The files

- WebM with **VP9** or **VP8** video, 8 bits per channel (`yuv420p`).
- **Opus** sound, best in stereo (surround is mixed down and gets quieter). A file without sound, or
  with Vorbis sound, is played with the game's sound. `c01` is silent on the disc and stays silent.
- Up to 4096x4096. The whole picture of the disc's movie is replaced by the whole picture of
  yours; on a 16:9 screen the movies fill it, so 1920x1080 is right.
- **The first picture must be the first picture of the disc's movie.** From there the pictures are
  chosen by time, so another frame rate (24, 30, 60) is fine. If your file ends early, the
  original movie goes on for the rest.
- If a file can't be played, the original movie is shown and the log says why.

With [ffmpeg](https://ffmpeg.org), for a part of a longer video that starts at 12:34.5 and is 148
seconds long:

```sh
ffmpeg -ss 12:34.5 -i my-video.mkv -t 148 -pix_fmt yuv420p \
  -c:v libvpx-vp9 -crf 24 -b:v 0 -row-mt 1 -tile-columns 2 \
  -c:a libopus -ac 2 -b:a 192k s1.webm
```

`-tile-columns 2` lets the game decode on several processor cores; keep it for 1080p and above.

## Names

The movies are in `files/Movie/` of the extracted disc. ffmpeg and most players open the `.thp`
files, which is the easy way to find the exact start.

All movies have 29.97 pictures per second.

| Name | Seconds | Shows |
|---|---|---|
| `gop_no_g` | 189.9 | title movie |
| `gop` | 220.3 | longer version of the title movie |
| `s1` | 148.3 | prologue intro |
| `s3` | 154.1 | crowd, gallows, Ike |
| `s4` | 194.3 | laguz army in the fog |
| `s6` | 105.4 | two laguz in the snow |
| `s6_2` | 79.9 | Ike in the battle in the snow |
| `s7` | 31.4 | Ike with the golden sword |
| `s8` | 155.5 | blue fire bird, Ike |
| `s9` | 128.4 | lights, petrified people, tower |
| `c01` | 30.1 | orb, veil, woman lying (no sound) |
| `c07` | 5.1 | soldiers against dragons |
| `c08_12` | 17.7 | Ike's duel with a black knight |
| `c13` | 21.9 | dragon, collapsing tower |
| `c14` | 6.0 | woman lying, close-up |
| `chapter`, `chapter_n` | 8.0 | background of the chapter card |
| `yokoku2`, `yokoku3` | 23.5 | previews of Part 2 and Part 3 |
| `yokoku4` | 30.0 | preview "Still to Come" |

Turbo pauses during movies, so a replacement picture stays with its sound. Only in `FE10_FAST` test
runs it can fall behind.

## How it works

`port/rvl-extra/hdmovie.cpp`. The game's THP player runs unchanged. Opening and closing a movie
(`moviePlayerOpenFile`, `moviePlayerCloseFile`) start and stop a worker thread that decodes ahead (libvpx, WebM
reader: nestegg, built by `port/libvpx/libvpx.cmake`). The draw function `movieFrameQuadDraw` asks
for the picture that belongs to the time of the THP frame on screen and binds its planes instead
of the THP's. They have the THP decoder's format (GX-tiled I8 Y/U/V, full-range BT.601), so the
game's TEV setup is used as it is; BT.709 and limited-range files are converted. A file without
colour information counts as BT.709 from 720 lines up, else BT.601.

The sound is decoded with libopus and replaces the samples of each THP frame right after the
game's audio decoder (`movieDecodeFrameAudio`), at the movie's own sample rate. Volume, fades and the timing
of the pictures work on it as before.

The subtitles are pictures on the disc (`Movie/Caption/e_*.cms`) with a list of times
(`Movie/caption_data.bin`), shown by the game's process `MovieCaption`. Its draw function asks
`port/rvl-extra/moviesubs.cpp`, which switches them and redraws a line at four times the size with
sharp edges when a replacement movie runs. The times follow the picture number of the movie
(`fe10_movie_subtitle_tick`), so the lines stay with the sound to its end.

libvpx is compiled as portable C, without its assembly, so that no platform needs an extra tool.
`-DFE10_HD_MOVIES=OFF` builds the port without the decoder.
