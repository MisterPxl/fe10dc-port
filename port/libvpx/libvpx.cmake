# VP8/VP9 decoder (libvpx), Opus decoder (libopus) and WebM reader (nestegg) for replacement movies
# (rvl-extra/hdmovie.cpp, docs/port/HD_MOVIES.md).
#
# libvpx's own build needs a POSIX shell, make and an assembler. This file compiles the decoder
# sources with CMake instead, the same way on every platform: portable C only, no assembly.
# generated/ is the output of libvpx's configure for the pinned tag:
#   configure --target=generic-gnu --disable-examples --disable-tools --disable-docs
#     --disable-unit-tests --disable-vp8-encoder --disable-vp9-encoder --enable-multithread
#     --disable-webm-io --disable-libyuv --disable-postproc --disable-vp9-postproc
# (then `make` for the *_rtcd.h files), except for HAVE_PTHREAD_H, which is 0 on Windows (vpx_config.h).
# Redo it, and the source list, when the tag changes.
include(FetchContent)
FetchContent_Declare(libvpx
  GIT_REPOSITORY https://github.com/webmproject/libvpx.git
  GIT_TAG v1.15.2
  GIT_SHALLOW TRUE)
FetchContent_Declare(nestegg
  GIT_REPOSITORY https://github.com/mozilla/nestegg.git
  GIT_TAG 767aab25013acefbdcc6d68a2a7a2c9081303e3f)
FetchContent_Declare(opus
  GIT_REPOSITORY https://github.com/xiph/opus.git
  GIT_TAG v1.5.2
  GIT_SHALLOW TRUE)
set(OPUS_BUILD_SHARED_LIBRARY OFF CACHE BOOL "" FORCE)
set(OPUS_INSTALL_PKG_CONFIG_MODULE OFF CACHE BOOL "" FORCE)
set(OPUS_INSTALL_CMAKE_CONFIG_MODULE OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(libvpx nestegg opus)
# optimised whatever the build type; its run-time checks name the source file: without this machine's folders
target_compile_options(opus PRIVATE -O2 -w "-ffile-prefix-map=${opus_SOURCE_DIR}=opus")
set_target_properties(opus PROPERTIES POSITION_INDEPENDENT_CODE ON)

set(FE10_VPX_SOURCES
  vp8/common/alloccommon.c
  vp8/common/blockd.c
  vp8/common/dequantize.c
  vp8/common/entropy.c
  vp8/common/entropymode.c
  vp8/common/entropymv.c
  vp8/common/extend.c
  vp8/common/filter.c
  vp8/common/findnearmv.c
  vp8/common/generic/systemdependent.c
  vp8/common/idct_blk.c
  vp8/common/idctllm.c
  vp8/common/loopfilter_filters.c
  vp8/common/mbpitch.c
  vp8/common/modecont.c
  vp8/common/quant_common.c
  vp8/common/reconinter.c
  vp8/common/reconintra.c
  vp8/common/reconintra4x4.c
  vp8/common/rtcd.c
  vp8/common/setupintrarecon.c
  vp8/common/swapyv12buffer.c
  vp8/common/treecoder.c
  vp8/common/vp8_loopfilter.c
  vp8/decoder/dboolhuff.c
  vp8/decoder/decodeframe.c
  vp8/decoder/decodemv.c
  vp8/decoder/detokenize.c
  vp8/decoder/onyxd_if.c
  vp8/decoder/threading.c
  vp8/vp8_dx_iface.c
  vp9/common/vp9_alloccommon.c
  vp9/common/vp9_blockd.c
  vp9/common/vp9_common_data.c
  vp9/common/vp9_entropy.c
  vp9/common/vp9_entropymode.c
  vp9/common/vp9_entropymv.c
  vp9/common/vp9_filter.c
  vp9/common/vp9_frame_buffers.c
  vp9/common/vp9_idct.c
  vp9/common/vp9_loopfilter.c
  vp9/common/vp9_mvref_common.c
  vp9/common/vp9_pred_common.c
  vp9/common/vp9_quant_common.c
  vp9/common/vp9_reconinter.c
  vp9/common/vp9_reconintra.c
  vp9/common/vp9_rtcd.c
  vp9/common/vp9_scale.c
  vp9/common/vp9_scan.c
  vp9/common/vp9_seg_common.c
  vp9/common/vp9_thread_common.c
  vp9/common/vp9_tile_common.c
  vp9/decoder/vp9_decodeframe.c
  vp9/decoder/vp9_decodemv.c
  vp9/decoder/vp9_decoder.c
  vp9/decoder/vp9_detokenize.c
  vp9/decoder/vp9_dsubexp.c
  vp9/decoder/vp9_job_queue.c
  vp9/vp9_dx_iface.c
  vp9/vp9_iface_common.c
  vpx/src/vpx_codec.c
  vpx/src/vpx_decoder.c
  vpx/src/vpx_encoder.c
  vpx/src/vpx_image.c
  vpx_dsp/bitreader.c
  vpx_dsp/bitreader_buffer.c
  vpx_dsp/intrapred.c
  vpx_dsp/inv_txfm.c
  vpx_dsp/loopfilter.c
  vpx_dsp/prob.c
  vpx_dsp/skin_detection.c
  vpx_dsp/vpx_convolve.c
  vpx_dsp/vpx_dsp_rtcd.c
  vpx_mem/vpx_mem.c
  vpx_scale/generic/gen_scalers.c
  vpx_scale/generic/vpx_scale.c
  vpx_scale/generic/yv12config.c
  vpx_scale/generic/yv12extend.c
  vpx_scale/vpx_scale_rtcd.c
  vpx_util/vpx_thread.c
  vpx_util/vpx_write_yuv_frame.c
)
list(TRANSFORM FE10_VPX_SOURCES PREPEND "${libvpx_SOURCE_DIR}/")
add_library(fe10_vpx STATIC ${FE10_VPX_SOURCES} ${CMAKE_CURRENT_LIST_DIR}/generated/vpx_config.c
            ${nestegg_SOURCE_DIR}/src/nestegg.c)
target_include_directories(fe10_vpx PRIVATE ${CMAKE_CURRENT_LIST_DIR}/generated)
target_include_directories(fe10_vpx PUBLIC ${libvpx_SOURCE_DIR} ${nestegg_SOURCE_DIR}/include)
# -O3 whatever the build type: a plain or debug build would be too slow for 1080p
target_compile_options(fe10_vpx PRIVATE -O3 -w)
target_compile_definitions(fe10_vpx PRIVATE NDEBUG)   # assert() would put this machine's paths in the binary
set_target_properties(fe10_vpx PROPERTIES POSITION_INDEPENDENT_CODE ON)
