#!/usr/bin/env bash
# Builds the small ffmpeg the release packages bundle for the Blu-ray movies
# (tools/mods/hd_movies.py, docs/port/HD_MOVIES.md "From the Blu-ray"): only the readers, decoders
# and filters that needs, with the VP9 (libvpx) and Opus encoders, linked statically. LGPL 2.1 or
# later: no GPL parts (no --enable-gpl, no x264/x265), no network.
#
#   tools/ffmpeg/build.sh [-o OUT_DIR] [--windows] [-j JOBS]
#
#   OUT_DIR (default build/ffmpeg) gets ffmpeg (ffmpeg.exe) and LICENSE.txt.
#   --windows  cross-build for Windows x64 with mingw-w64 (x86_64-w64-mingw32-gcc)
#
# Needs a C/C++ compiler, make, perl and pkg-config; on x86-64 also nasm.
# Sources are downloaded once to build/dl and checked (SHA-256).
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
OUT="$ROOT/build/ffmpeg"; WIN=0; JOBS="$(getconf _NPROCESSORS_ONLN)"
while (( $# )); do
  case "$1" in
    -o) mkdir -p "$2"; OUT="$(cd "$2" && pwd)"; shift ;;
    -j) JOBS="$2"; shift ;;
    --windows) WIN=1 ;;
    -h|--help) sed -n '2,15p' "$0"; exit 0 ;;
    *) echo "unknown argument $1" >&2; exit 2 ;;
  esac
  shift
done
FFMPEG=ffmpeg-9.0.3 VPX=libvpx-1.15.2 OPUS=opus-1.5.2   # libvpx and Opus: the versions the game links
DL="$ROOT/build/dl"; mkdir -p "$DL"
fetch() {   # URL SHA256 NAME
  [[ -s "$DL/$3" ]] || { curl -fsSL --retry 3 -o "$DL/$3.part" "$1" && mv "$DL/$3.part" "$DL/$3"; }
  local h; h="$( (sha256sum "$DL/$3" 2>/dev/null || shasum -a 256 "$DL/$3") | cut -d' ' -f1)"
  [[ "$h" == "$2" ]] || { echo "error: SHA-256 of $DL/$3 differs" >&2; exit 1; }
}
fetch "https://ffmpeg.org/releases/$FFMPEG.tar.xz" ca9648b3add91f598ae8fecdddc18d8e58adc210efff22fd14a3ed39664aa7da "$FFMPEG.tar.xz"
fetch "https://github.com/webmproject/libvpx/archive/refs/tags/v1.15.2.tar.gz" 26fcd3db88045dee380e581862a6ef106f49b74b6396ee95c2993a260b4636aa "$VPX.tar.gz"
fetch "https://github.com/xiph/opus/releases/download/v1.5.2/$OPUS.tar.gz" 65c1d2f78b9f2fb20082c38cbe47c951ad5839345876e46941612ee87f9a7ce1 "$OPUS.tar.gz"

# a folder without spaces and without this machine's names (the libraries keep source paths)
W="$(mktemp -d /tmp/fe10-ffmpeg.XXXXXX)"
trap 'rm -rf "$W"' EXIT
for a in "$FFMPEG.tar.xz" "$VPX.tar.gz" "$OPUS.tar.gz"; do tar -xf "$DL/$a" -C "$W"; done
P="$W/prefix"
export PKG_CONFIG_LIBDIR="$P/lib/pkgconfig" PKG_CONFIG_PATH=
VT=() OT=() FT=() CFL="-O2 -ffile-prefix-map=$W=ffmpeg" LDX=""
if (( WIN )); then
  X=x86_64-w64-mingw32
  export CROSS="$X-"
  VT=(--target=x86_64-win64-gcc) OT=(--host=$X)
  FT=(--arch=x86_64 --target-os=mingw32 --cross-prefix=$X- --enable-cross-compile --pkg-config=pkg-config)
  LDX="-static"
elif [[ "$(uname -s)" == Darwin ]]; then
  export MACOSX_DEPLOYMENT_TARGET=13.0
  VT=(--target=arm64-darwin22-gcc)
else
  LDX="-static-libgcc"
fi
echo "== libvpx"
( cd "$W/$VPX" && ./configure "${VT[@]+"${VT[@]}"}" --prefix="$P" --disable-examples --disable-tools --disable-docs \
    --disable-unit-tests --disable-vp8 --disable-vp9-decoder --disable-shared --enable-static --enable-pic \
    --enable-runtime-cpu-detect --extra-cflags="$CFL" && make -j"$JOBS" && make install ) >"$W/vpx.log" 2>&1 ||
  { tail -30 "$W/vpx.log" >&2; exit 1; }
echo "== opus"
( cd "$W/$OPUS" && CFLAGS="$CFL -U_FORTIFY_SOURCE" ./configure "${OT[@]+"${OT[@]}"}" --prefix="$P" --disable-shared --disable-doc \
    --disable-extra-programs --with-pic && make -j"$JOBS" && make install ) >"$W/opus.log" 2>&1 ||
  { tail -30 "$W/opus.log" >&2; exit 1; }
echo "== ffmpeg"
( cd "$W/$FFMPEG" && ./configure "${FT[@]+"${FT[@]}"}" --prefix=/ffmpeg --pkg-config-flags=--static --disable-everything --disable-autodetect \
    --disable-doc --disable-ffplay --disable-ffprobe --disable-network --disable-debug --disable-avdevice \
    --enable-libvpx --enable-libopus \
    --enable-protocol=file,pipe --enable-demuxer=mpegts,matroska,mov --enable-muxer=webm,rawvideo,null \
    --enable-parser=h264,hevc,vc1,mpegvideo,vp9,ac3,aac,aac_latm,dca,mlp,flac,mpegaudio,opus,vorbis \
    --enable-decoder=h264,hevc,vc1,mpeg2video,vp9,pcm_bluray,pcm_s16le,pcm_s24le,pcm_s16be,pcm_s24be,ac3,eac3,dca,truehd,mlp,flac,aac,aac_latm,mp3,opus,vorbis \
    --enable-encoder=libvpx_vp9,libopus,rawvideo,wrapped_avframe,pcm_s16le --enable-bsf=vp9_superframe,extract_extradata,h264_mp4toannexb,hevc_mp4toannexb \
    --enable-filter=scale,format,aformat,trim,atrim,setpts,asetpts,tpad,fade,setparams,volume,alimiter,aresample,showinfo,null,anull \
    --extra-cflags="$CFL" --extra-ldflags="$LDX" && make -j"$JOBS" ffmpeg$( (( WIN )) && echo .exe || true) ) >"$W/ffmpeg.log" 2>&1 ||
  { tail -30 "$W/ffmpeg.log" >&2; tail -20 "$W/$FFMPEG/ffbuild/config.log" >&2; exit 1; }
mkdir -p "$OUT"
E=""; (( WIN )) && E=.exe
S=strip; (( WIN )) && S=x86_64-w64-mingw32-strip
"$S" "$W/$FFMPEG/ffmpeg$E"
cp "$W/$FFMPEG/ffmpeg$E" "$OUT/ffmpeg$E"
{
  cat <<TXT
ffmpeg$E in this folder is a reduced build of FFmpeg 9.0.3 (https://ffmpeg.org), under the GNU Lesser
General Public License 2.1 or later, with libvpx 1.15.2 and Opus 1.5.2 (BSD licenses). The game runs it
as a separate program to convert the movies of your own Blu-ray; you can replace it with another ffmpeg
that has libvpx-vp9 and libopus.
Sources, unchanged:
  https://ffmpeg.org/releases/$FFMPEG.tar.xz
  https://github.com/webmproject/libvpx/archive/refs/tags/v1.15.2.tar.gz
  https://github.com/xiph/opus/releases/download/v1.5.2/$OPUS.tar.gz
Built with tools/ffmpeg/build.sh of the port's repository (all options are in it).

TXT
  echo "==== FFmpeg: LGPL 2.1 ===="; cat "$W/$FFMPEG/COPYING.LGPLv2.1"
  echo; echo "==== libvpx ===="; cat "$W/$VPX/LICENSE"; echo; cat "$W/$VPX/PATENTS"
  echo; echo "==== Opus ===="; cat "$W/$OPUS/COPYING"
} > "$OUT/LICENSE.txt"
echo "built: $OUT/ffmpeg$E ($(du -h "$OUT/ffmpeg$E" | cut -f1))"
