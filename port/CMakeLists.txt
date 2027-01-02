# Native host build of game code (milestone M1: headless FE10Data loader).
#   cmake -S port -B build/port -G Ninja && ninja -C build/port
# Options: -DFE10_SANITIZE=ON  (AddressSanitizer + UndefinedBehaviorSanitizer)
cmake_minimum_required(VERSION 3.20)
project(fe10_port C CXX)

set(CMAKE_C_STANDARD 99)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
get_filename_component(FE10_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/.." ABSOLUTE)
find_package(Python3 REQUIRED COMPONENTS Interpreter)
option(FE10_SANITIZE "build with -fsanitize=address,undefined" OFF)
option(FE10_STACK_CHECK "diagnostic: name the function whose stack frame is overrun (rvl-extra/stackcheck.c)" OFF)

# Honest-experiment flags: optimised, no strict aliasing, wrapping signed overflow.
# char is signed on Apple arm64, as with MWCC (no -char unsigned in configure.py).
set(FE10_COMMON -O2 -g -fno-strict-aliasing -fwrapv -fno-exceptions)
if(FE10_SANITIZE)
  list(APPEND FE10_COMMON -fsanitize=address,undefined -fno-omit-frame-pointer -fno-sanitize-recover=undefined)
  add_link_options(-fsanitize=address,undefined)
endif()
if(FE10_STACK_CHECK)
  list(APPEND FE10_COMMON -fstack-protector-strong)
endif()

# MWCC dialect for the game sources: MS extensions (pointer truncation casts are
# warnings, not errors), the compat header, no RTTI (MWCC -RTTI off). -fno-strict-return: a function that
# runs off its end without a value returns, as on the Wii (clang puts a trap there in C++).
# -fno-delete-null-pointer-checks: NULL is readable on the Wii; without it clang puts a trap on NULL paths and
# drops NULL checks that follow an access.
set(FE10_GAME_FLAGS ${FE10_COMMON} -fno-strict-return -fno-delete-null-pointer-checks -fms-extensions -fms-compatibility -include mwcc_compat.h
    -Wno-unknown-pragmas -Wno-deprecated-non-prototype -Wno-microsoft-cast
    -Wno-int-conversion -Wno-incompatible-pointer-types -Wno-implicit-function-declaration
    -Wno-return-type -Wno-main-return-type -Wno-pointer-sign -Wno-register
    -Wpointer-to-int-cast -Wint-to-pointer-cast -Wvoid-pointer-to-int-cast)
# Linux x86-64 (docs/port/LINUX.md): ELF, the Windows memory model (window at 0, executable
# linked at 0x40000000) and the Windows fault emulation with Zydis
if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
  set(FE10_LINUX ON)
  # (no -fgnuc-version as on Windows: with __GNUC__ but without __STDC__, which -fms-compatibility
  # drops in C, glibc's <sys/cdefs.h> refuses to compile)
  list(APPEND FE10_GAME_FLAGS -Wno-ignored-attributes "-Wno-#warnings")
endif()
if(WIN32)
  list(APPEND FE10_GAME_FLAGS -fgnuc-version=4.2.1 -Wno-ignored-attributes)
endif()
if(WIN32 OR FE10_LINUX)
  include(FetchContent)
  set(ZYDIS_BUILD_TOOLS OFF CACHE BOOL "" FORCE)
  set(ZYDIS_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
  set(ZYDIS_BUILD_MAN OFF CACHE BOOL "" FORCE)
  set(ZYDIS_BUILD_DOXYGEN OFF CACHE BOOL "" FORCE)
  set(ZYDIS_BUILD_TESTS OFF CACHE BOOL "" FORCE)
  set(ZYDIS_BUILD_SHARED_LIB OFF CACHE BOOL "" FORCE)
  set(ZYCORE_BUILD_SHARED_LIB OFF CACHE BOOL "" FORCE)
  FetchContent_Declare(
    Zydis
    GIT_REPOSITORY https://github.com/zyantific/zydis.git
    GIT_TAG v4.1.0
    GIT_SHALLOW TRUE
  )
  FetchContent_MakeAvailable(Zydis)
  set_target_properties(Zydis Zycore PROPERTIES POSITION_INDEPENDENT_CODE ON)
endif()
if(FE10_LINUX)
  get_filename_component(_fe10_cc_dir "${CMAKE_C_COMPILER}" DIRECTORY)
  find_program(FE10_NM_EXE NAMES llvm-nm nm HINTS "${_fe10_cc_dir}")
  find_program(FE10_OBJCOPY_EXE NAMES llvm-objcopy objcopy HINTS "${_fe10_cc_dir}")
  set(FE10_LINUX_LINK_ENV ${CMAKE_COMMAND} -E env
      "FE10_CC=${CMAKE_C_COMPILER}"
      "FE10_NM=${FE10_NM_EXE}"
      "FE10_OBJCOPY=${FE10_OBJCOPY_EXE}"
      "FE10_TARGET_OS=linux")
  # the executable sits below 4 GB at a fixed address, like the Windows build (fe10/host.h)
  set(FE10_LINUX_LINK_OPTS -fuse-ld=lld -no-pie -Wl,--image-base=0x40000000 -rdynamic)
endif()
if(WIN32)
  set(FE10_NM_EXE "${CMAKE_NM}")
  if(NOT FE10_NM_EXE)
    get_filename_component(_fe10_cc_dir "${CMAKE_C_COMPILER}" DIRECTORY)
    find_program(FE10_NM_EXE NAMES llvm-nm nm HINTS "${_fe10_cc_dir}")
  endif()
  set(FE10_WIN_LINK_ENV ${CMAKE_COMMAND} -E env
      "FE10_CC=${CMAKE_C_COMPILER}"
      "FE10_NM=${FE10_NM_EXE}"
      "FE10_TARGET_OS=windows")
endif()

# M1 game sources: call closure of fn_80109B18 (tools/port/closure.py), plus the
# functions it reaches only through vtables/function pointers and the init it needs.
set(FE10_M1_SOURCES
  # closure of fn_80109B18
  rO_80065D64/fn_80075AC0.cpp            # fn_80075874 fn_80075FB4 fn_80076F54 fn_80077064 (+ fn_80076C28 init)
  rO_80065D64/equiv/fn_80076D48.cpp      # fn_80076D48
  rJ_800799AC/fn_80077F98.cpp            # fn_80077F98 fn_80078218 fn_80078E24 fn_800791B0 (+ fn_800784E0 init)
  auto/80070000/fn_80078484.c
  rD_8008E3B4/fn_80089AA8.cpp            # fn_8008A1DC
  auto/80080000/fn_8008A48C.c
  auto/80100000/fn_80109A18.c
  rP_80105B04/fn_80109A2C.cpp            # fn_80109A50 fn_80109A88
  rP_80105B04/fn_80109B18.cpp            # fn_80109B18 fn_8010AF44
  rP_80105B04/equiv/fn_80109DF8.cpp      # PersonData
  rP_80105B04/wip/fn_8010A2FC.cpp        # JobData (draft)
  rP_80105B04/equiv/fn_8010A958.cpp      # ItemData
  auto/80100000/fn_8010B1D8.c
  auto/80100000/fn_8010B23C.c
  auto/80100000/fn_8010B240.c
  rP_80105B04/fn_8010F73C.cpp            # fn_8010F73C fn_801109FC
  rP_80105B04/fn_8010F988.cpp            # fn_8010F988 fn_8010FFFC
  rP_80105B04/fn_8010F64C.cpp            # fn_8010FE38
  rP_80105B04/fn_80110F08.cpp            # fn_801115A8
  rP_80105B04/fn_80108660.cpp            # fn_80112980
  auto/80110000/fn_8011097C.c
  auto/80110000/fn_801112A8.c
  rH_80112B48/fn_80112C84.cpp
  rH_80112B48/fn_80118F48.cpp            # fn_80119258 fn_801192F0 fn_80119358 fn_8011936C fn_801194FC fn_801198C8
  rH_80112B48/fn_8011ABCC.cpp            # fn_8011AEA0
  rH_80112B48/fn_8011B32C.cpp            # fn_8011B77C
  rH_80112B48/fn_8011D17C.cpp
  rH_80112B48/fn_empty.cpp               # fn_801221E4
  rF_8017F400/fn_8017F400.c              # fn_8017F44C (+ fn_8017F658 LZ size)
  rI_801DD7D4/fn_802383F4.cpp            # fn_8023B5B0
  rI_801DD7D4/equiv/fn_8023DCC0.cpp
  auto/80230000/fn_8023F19C.c
  auto/80230000/fn_8023F1A4.c
  auto/80230000/fn_8023F7EC.c
  auto/80230000/fn_8023FC18.c
  # reached indirectly (vtables lbl_80380940/lbl_803810B0, constructor pointers)
  rJ_800799AC/fn_800799AC.cpp            # fn_8007A454 fn_8007A4DC fn_8007A4F4 fn_80079CE0 fn_8007A3D8
  rH_80112B48/fn_80118D24.cpp            # person/job constructors
  auto/80100000/fn_8010AECC.c            # item constructor
  # start-up the host runs before fn_80109B18, and the file loader's decompressor
  rJ_800799AC/equiv/fn_800785FC.cpp      # heap create
  auto/80070000/fn_80079940.c
  rF_8017F400/wip/fn_8017F4C8.c          # LZ77 decompress (draft)
)
list(TRANSFORM FE10_M1_SOURCES PREPEND "${FE10_ROOT}/src/game/")

add_library(fe10game STATIC ${FE10_M1_SOURCES})
target_include_directories(fe10game PRIVATE ${FE10_ROOT}/src ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_options(fe10game PRIVATE ${FE10_GAME_FLAGS} $<$<COMPILE_LANGUAGE:CXX>:-fno-rtti>)

add_library(fe10host STATIC rvl-extra/os_min.cpp rvl-extra/m1_mem.cpp rvl-extra/dvd_folder.cpp)
target_include_directories(fe10host PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_options(fe10host PRIVATE ${FE10_COMMON} -DTARGET_PC=1 -fno-rtti -DFE10_M1_LOADER=1)
if(WIN32)
  target_link_libraries(fe10host PUBLIC Zydis dbghelp)
elseif(FE10_LINUX)
  target_link_libraries(fe10host PUBLIC Zydis)
endif()

add_library(fe10dumpobj OBJECT tools/fe10data_dump.cpp)
target_include_directories(fe10dumpobj PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_options(fe10dumpobj PRIVATE ${FE10_COMMON} -DTARGET_PC=1 -fno-rtti)

# Data objects and abort stubs for whatever the objects above leave undefined.
set(GEN ${CMAKE_CURRENT_BINARY_DIR}/gen)
set(FE10_M1_ENV)
if(WIN32)
  set(FE10_M1_ENV ${FE10_WIN_LINK_ENV} "FE10_WIN_BASE=0")
elseif(FE10_LINUX)
  set(FE10_M1_ENV ${FE10_LINUX_LINK_ENV} "FE10_WIN_BASE=0")
endif()
add_custom_command(
  OUTPUT ${GEN}/m1_data.c ${GEN}/m1_stubs.c ${GEN}/m1_report.txt
  COMMAND ${CMAKE_COMMAND} -E make_directory ${GEN}
  COMMAND ${FE10_M1_ENV} ${Python3_EXECUTABLE} -I ${FE10_ROOT}/tools/port/gen_data.py
          --out-data ${GEN}/m1_data.c --out-stubs ${GEN}/m1_stubs.c --report ${GEN}/m1_report.txt
          $<TARGET_FILE:fe10game> $<TARGET_FILE:fe10host> $<TARGET_OBJECTS:fe10dumpobj>
  DEPENDS fe10game fe10host fe10dumpobj ${FE10_ROOT}/tools/port/gen_data.py
  COMMAND_EXPAND_LISTS
  COMMENT "Generating game data objects and stubs")
add_library(fe10gen STATIC ${GEN}/m1_data.c ${GEN}/m1_stubs.c)
target_compile_options(fe10gen PRIVATE ${FE10_COMMON} -Wno-pointer-to-int-cast)

add_executable(fe10data_dump $<TARGET_OBJECTS:fe10dumpobj>)
# the generated data references game functions and vice versa: link the archives as a group
if(WIN32)
  target_link_libraries(fe10data_dump PRIVATE
    -Wl,--whole-archive fe10game fe10host fe10gen -Wl,--no-whole-archive Zydis dbghelp)
  target_link_options(fe10data_dump PRIVATE
    -Wl,--image-base,0x40000000 -Wl,--disable-dynamicbase -Wl,--disable-high-entropy-va)
elseif(FE10_LINUX)
  target_link_libraries(fe10data_dump PRIVATE
    -Wl,--whole-archive fe10game fe10host fe10gen -Wl,--no-whole-archive Zydis dl pthread)
  target_link_options(fe10data_dump PRIVATE ${FE10_LINUX_LINK_OPTS})
else()
  target_link_libraries(fe10data_dump PRIVATE
    -Wl,-all_load fe10game fe10host fe10gen)
endif()

# ---------------------------------------------------------------------------------------
# P2: the whole game linked natively (fe10_host). Off by default so the M1 build above
# stays as it is; tools/port/host_build.sh configures build/port-host with
#   -DFE10_HOST=ON -DFE10_HOST_SOURCES_FILE=<sources.cmake from tools/port/host_sources.py>
# See docs/port/P2_LINK.md.
# ---------------------------------------------------------------------------------------
option(FE10_HOST "build fe10_host: all game code + generated data + stubs" OFF)
set(FE10_WIN_BASE "" CACHE STRING "host address of the 4 GB game window (empty: 0x500000000000, fe10/host.h)")
if(FE10_HOST)
  if(WIN32)
    enable_language(RC)
    set(launcher_icon_dir "${FE10_ROOT}/assets/launcher")
    set(launcher_icon_rc "${launcher_icon_dir}/AppIcon.rc")
    set_source_files_properties("${launcher_icon_rc}" PROPERTIES
      INCLUDE_DIRECTORIES "${launcher_icon_dir}"
      OBJECT_DEPENDS "${launcher_icon_dir}/AppIcon.ico")
  endif()
  if(NOT FE10_HOST_SOURCES_FILE)
    message(FATAL_ERROR "FE10_HOST needs -DFE10_HOST_SOURCES_FILE=... (tools/port/host_sources.py)")
  endif()
  include(${FE10_HOST_SOURCES_FILE})
  # every compilable src/game file (exact, equiv/, wip/); duplicates are resolved at link prep
  add_library(fe10_game_all OBJECT ${FE10_HOST_SOURCES})
  if(FE10_WIN64_ABI_INC)
    target_include_directories(fe10_game_all PRIVATE ${FE10_WIN64_ABI_INC})
  endif()
  target_include_directories(fe10_game_all PRIVATE ${FE10_ROOT}/src ${CMAKE_CURRENT_SOURCE_DIR}/include)
  if(WIN32 OR FE10_LINUX)
    # Windows (and Linux) compiles generated copies of many game sources (build/port-host/win64_abi,
    # tools/port/win64_abi.py), so an edit under src/game only counts once host_sources.py has run
    # again. This rule makes ninja do it: sources.cmake is included above, so ninja regenerates it
    # (and runs CMake again) before it looks at the rest of the build.
    file(GLOB_RECURSE FE10_GAME_INPUTS ${FE10_ROOT}/src/game/*.c ${FE10_ROOT}/src/game/*.cpp ${FE10_ROOT}/src/game/*.h)
    add_custom_command(OUTPUT ${FE10_HOST_SOURCES_FILE}
      COMMAND ${Python3_EXECUTABLE} ${FE10_ROOT}/tools/port/host_sources.py --clang ${CMAKE_C_COMPILER} --out ${FE10_HOST_SOURCES_FILE}
      DEPENDS ${FE10_GAME_INPUTS} ${FE10_ROOT}/tools/port/host_sources.py ${FE10_ROOT}/tools/port/win64_abi.py
      COMMENT "Game sources changed: regenerating the Win64 copies (host_sources.py)" VERBATIM)
    add_custom_target(fe10_host_sources DEPENDS ${FE10_HOST_SOURCES_FILE})
  endif()
  # zero-initialised globals in __data, not zerofill: ld64 ignores N_WEAK_DEF on zerofill
  # (__common) symbols, and host_link.py resolves duplicate definitions by weakening
  # -Wno-#warnings: -fms-compatibility leaves __GNUC__ undefined, so the SDK's sys/cdefs.h
  # (through <stdint.h> in fe10/endian.h) warns "Unsupported compiler detected" in every file
  target_compile_options(fe10_game_all PRIVATE ${FE10_GAME_FLAGS} -fno-zero-initialized-in-bss "-Wno-#warnings"
                         $<$<COMPILE_LANGUAGE:CXX>:-fno-rtti>)
  foreach(e ${FE10_HOST_FILE_DEFS})
    string(REPLACE "|" ";" parts "${e}")
    list(GET parts 0 f)
    list(SUBLIST parts 1 -1 opts)
    set_source_files_properties(${f} TARGET_DIRECTORY fe10_game_all PROPERTIES COMPILE_OPTIONS "${opts}")
  endforeach()

  # replacement movies (docs/port/HD_MOVIES.md): WebM reader and VP8/VP9 decoder
  option(FE10_HD_MOVIES "play videos/<name>.webm of a mod instead of Movie/<name>.thp" ON)
  if(FE10_HD_MOVIES)
    include(libvpx/libvpx.cmake)
  endif()

  add_library(fe10_host_rt OBJECT rvl-extra/os_min.cpp rvl-extra/os_rvl.cpp rvl-extra/exit_now.cpp rvl-extra/game_cxx.cpp rvl-extra/dvd_rvl.cpp rvl-extra/dvd_folder.cpp
              rvl-extra/host_main.cpp rvl-extra/nand_host.cpp rvl-extra/card_host.cpp rvl-extra/heapcheck.cpp rvl-extra/fmt_gs.cpp rvl-extra/game_ps.cpp
              rvl-extra/snd_nw4r.cpp rvl-extra/snd_engine.cpp rvl-extra/snd_archive.cpp rvl-extra/snd_output.cpp rvl-extra/snd_fx.cpp
              rvl-extra/settings.cpp rvl-extra/gameplay.cpp rvl-extra/ironman.cpp rvl-extra/rewind.cpp rvl-extra/restart.cpp rvl-extra/checkpoints.cpp rvl-extra/leave.cpp rvl-extra/battlemodels.cpp rvl-extra/bmlineup.cpp rvl-extra/heapover.cpp rvl-extra/save_io.cpp rvl-extra/cloud.cpp rvl-extra/crashreport.cpp rvl-extra/crashissue.cpp
              rvl-extra/gamesetup.cpp rvl-extra/disc_image.cpp rvl-extra/texpack.cpp
              rvl-extra/modtools.cpp rvl-extra/hdmovie.cpp rvl-extra/moviesubs.cpp
              mods/registry.cpp mods/services.cpp mods/fe_services.cpp mods/save_service.cpp mods/texture_service.cpp
              mods/ui_service.cpp
              # Fire Emblem domain services (fe_common.hpp); one file per module or lot
              # (docs/port/DOMAIN_SERVICES_PLAN.md), registered here up front so lots never edit this list
              mods/fe_data.cpp mods/fe_data_tables.cpp mods/fe_game.cpp mods/fe_units.cpp mods/fe_map.cpp mods/fe_deploy.cpp mods/fe_rng.cpp
              mods/fe_battle.cpp mods/fe_battle_resolve.cpp mods/fe_events.cpp mods/fe_events_base.cpp mods/fe_events_cmb.cpp)
  target_include_directories(fe10_host_rt PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
  target_compile_options(fe10_host_rt PRIVATE ${FE10_COMMON} -DTARGET_PC=1 -fno-rtti)

  # Script runtime for mods (docs/port/SCRIPTING.md): Luau, MIT, pinned by archive hash.
  # Offline builds: -DFETCHCONTENT_SOURCE_DIR_LUAU=<checkout of the same tag>.
  if(IOS)
    option(FE10_LUAU "embed the Luau script runtime for mods" OFF)
  else()
    option(FE10_LUAU "embed the Luau script runtime for mods" ON)
  endif()
  if(FE10_LUAU)
    include(FetchContent)
    set(LUAU_BUILD_CLI OFF CACHE BOOL "" FORCE)
    set(LUAU_BUILD_TESTS OFF CACHE BOOL "" FORCE)
    # SOURCE_SUBDIR names no CMake project, so MakeAvailable only downloads; the subdirectory
    # is added by hand to keep Luau's unused targets (analysis, CLI) out of the default build.
    FetchContent_Declare(luau
      URL https://github.com/luau-lang/luau/archive/refs/tags/0.750.tar.gz
      URL_HASH SHA256=a9606cd79527923a1c9fb05678e81bee8fa4b3acc7e15085b965ebfbec2bf99c
      DOWNLOAD_EXTRACT_TIMESTAMP TRUE
      SOURCE_SUBDIR fe10-no-cmake-project)
    FetchContent_MakeAvailable(luau)
    add_subdirectory(${luau_SOURCE_DIR} ${luau_BINARY_DIR} EXCLUDE_FROM_ALL)
    # luau_runtime.cpp and the domain modules split from it (luau_internal.hpp), one file per
    # module or lot (docs/port/DOMAIN_SERVICES_PLAN.md).
    set(FE10_LUAU_SOURCES mods/luau_runtime.cpp
        mods/luau_fe_data.cpp mods/luau_fe_data_tables.cpp mods/luau_fe_game.cpp mods/luau_fe_units.cpp
        mods/luau_fe_map.cpp mods/luau_fe_rng.cpp mods/luau_fe_battle.cpp mods/luau_fe_battle_resolve.cpp
        mods/luau_fe_events.cpp mods/luau_fe_events_base.cpp mods/luau_fe_events_cmb.cpp)
    target_sources(fe10_host_rt PRIVATE ${FE10_LUAU_SOURCES})
    # The VM reports script errors with C++ exceptions. Only these files talk to the VM, so
    # only they are built with exceptions; nothing is thrown across their entry points.
    set_source_files_properties(${FE10_LUAU_SOURCES} PROPERTIES COMPILE_OPTIONS "-fexceptions;-frtti")
    target_link_libraries(fe10_host_rt PRIVATE Luau.VM Luau.Compiler)
    target_compile_definitions(fe10_host_rt PRIVATE FE10_LUAU=1)
  else()
    target_sources(fe10_host_rt PRIVATE mods/script_stub.cpp)
    target_compile_definitions(fe10_host_rt PRIVATE FE10_LUAU=0)
  endif()
  target_include_directories(fe10_host_rt PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/mods)
  if(WIN32 OR FE10_LINUX)
    target_link_libraries(fe10_host_rt PRIVATE Zydis)
  endif()
  set(FE10_ICLOUD_CONTAINER "iCloud.local.fe10.host" CACHE STRING "iCloud container of the cloud saves (cloud.cpp)")
  # modtools.cpp: "Generate Battle Models" runs tools/mods/build_battle_models.py from this checkout
  set_source_files_properties(rvl-extra/cloud.cpp PROPERTIES COMPILE_DEFINITIONS "FE10_ICLOUD_CONTAINER=\"${FE10_ICLOUD_CONTAINER}\"")
  # crashissue.cpp: the commit in a crash issue, to find its build again (configure time)
  find_package(Git QUIET)
  set(FE10_BUILD_ID "")
  if(GIT_FOUND)
    execute_process(COMMAND ${GIT_EXECUTABLE} -c safe.directory=* log -1 --format=%h WORKING_DIRECTORY ${FE10_ROOT}
                    OUTPUT_VARIABLE FE10_BUILD_ID OUTPUT_STRIP_TRAILING_WHITESPACE ERROR_QUIET)
  endif()
  if(NOT FE10_BUILD_ID)
    set(FE10_BUILD_ID "unknown")
  endif()
  set_source_files_properties(rvl-extra/crashissue.cpp PROPERTIES COMPILE_DEFINITIONS "FE10_BUILD_ID=\"${FE10_BUILD_ID}\"")
  # the release's number (docs/port/UPDATE.md): the updater compares it with the releases on GitHub
  file(STRINGS version.txt FE10_VERSION LIMIT_COUNT 1)
  set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/version.txt)
  set_source_files_properties(rvl-extra/host_main.cpp PROPERTIES COMPILE_DEFINITIONS "FE10_VERSION=\"${FE10_VERSION}\"")
  if(IOS)
    target_compile_definitions(fe10_host_rt PRIVATE FE10_IOS=1)
    enable_language(OBJCXX)
    target_sources(fe10_host_rt PRIVATE rvl-extra/cloud_apple.mm)
  endif()
  if(FE10_HD_MOVIES)
    target_link_libraries(fe10_host_rt PRIVATE fe10_vpx opus)
    set_source_files_properties(rvl-extra/hdmovie.cpp PROPERTIES COMPILE_DEFINITIONS "FE10_HD_MOVIES=1")
  endif()
  # P3: SDK library sources from lib/ compiled for the host (docs/port/P3_BOOT.md 1), with a
  # host types.h (32-bit u32/s32) ahead of lib/ogws/include
  set(FE10_SDK ${FE10_ROOT}/lib/ogws/src/revolution)
  add_library(fe10_host_sdk OBJECT rvl-extra/os_mem.c
              ${FE10_SDK}/MEM/mem_heapCommon.c ${FE10_SDK}/MEM/mem_frameHeap.c ${FE10_SDK}/MEM/mem_list.c)
  # ogws frame-heap/list entry points under sdk_* names: os_mem.c wraps them (pointer rebasing)
  set_source_files_properties(${FE10_SDK}/MEM/mem_frameHeap.c ${FE10_SDK}/MEM/mem_list.c
    ${FE10_SDK}/MEM/mem_heapCommon.c TARGET_DIRECTORY fe10_host_sdk PROPERTIES COMPILE_DEFINITIONS
    "MEMCreateFrmHeapEx=sdk_MEMCreateFrmHeapEx;MEMDestroyFrmHeap=sdk_MEMDestroyFrmHeap;MEMAllocFromFrmHeapEx=sdk_MEMAllocFromFrmHeapEx;MEMFreeToFrmHeap=sdk_MEMFreeToFrmHeap;MEMGetAllocatableSizeForFrmHeapEx=sdk_MEMGetAllocatableSizeForFrmHeapEx;MEMRecordStateForFrmHeap=sdk_MEMRecordStateForFrmHeap;MEMFreeByStateToFrmHeap=sdk_MEMFreeByStateToFrmHeap;MEMAdjustFrmHeap=sdk_MEMAdjustFrmHeap;MEMResizeForMBlockFrmHeap=sdk_MEMResizeForMBlockFrmHeap;MEMInitList=sdk_MEMInitList;MEMAppendListObject=sdk_MEMAppendListObject;MEMRemoveListObject=sdk_MEMRemoveListObject;MEMGetNextListObject=sdk_MEMGetNextListObject")
  target_include_directories(fe10_host_sdk PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include-sdk
                             ${FE10_ROOT}/lib/ogws/include ${CMAKE_CURRENT_SOURCE_DIR}/include)
  target_compile_options(fe10_host_sdk PRIVATE ${FE10_COMMON} -DTARGET_PC=1 -std=gnu99 -fms-extensions
                         -Wno-macro-redefined -Wno-ignored-pragmas -Wno-incompatible-library-redeclaration
                         -Wno-int-to-void-pointer-cast -Wno-return-type)
  if(WIN32 OR FE10_LINUX)
    target_compile_options(fe10_host_sdk PRIVATE -fcommon -fgnu89-inline)
  endif()

  # P4: graphics through Aurora (docs/port/P4_GFX.md): -DFE10_AURORA_DIR=<aurora checkout>
  set(FE10_AURORA_DIR "" CACHE PATH "Aurora checkout (GX/VI on WebGPU/Metal); empty: inert GX stubs")
  set(FE10_AURORA_FETCHCONTENT_DIR "" CACHE PATH "Pre-populated FetchContent _deps directory for Aurora")
  set(FE10_GFX_OBJECTS)
  set(FE10_EXTERN_LIBS)
  if(FE10_AURORA_DIR)
    if(APPLE)
      enable_language(OBJC OBJCXX)
    endif()
    set(AURORA_RVL ON CACHE BOOL "" FORCE)
    set(AURORA_ENABLE_DVD OFF CACHE BOOL "" FORCE)
    set(AURORA_ENABLE_CARD OFF CACHE BOOL "" FORCE)
    set(AURORA_ENABLE_THP ON CACHE BOOL "" FORCE)   # movies: rvl-extra/thp_host.cpp
    if(IOS)
      set(AURORA_ENABLE_RMLUI OFF CACHE BOOL "" FORCE)
    else()
      set(AURORA_ENABLE_RMLUI ON CACHE BOOL "" FORCE)
    endif()
    set(AURORA_ENABLE_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(AURORA_ENABLE_TESTS OFF CACHE BOOL "" FORCE)
    if(WIN32)
      set(AURORA_CACHE_USE_ZSTD OFF CACHE BOOL "" FORCE)
      set(TRACY_ENABLE OFF CACHE BOOL "" FORCE)
    endif()
    if(IOS)
      # the prebuilt Dawn package links Threads::Threads (docs/port/IOS.md)
      find_package(Threads REQUIRED)
    endif()
    if(FE10_AURORA_FETCHCONTENT_DIR)
      set(_fe10_saved_fc_base "${FETCHCONTENT_BASE_DIR}")
      set(FETCHCONTENT_BASE_DIR "${FE10_AURORA_FETCHCONTENT_DIR}" CACHE PATH "" FORCE)
    endif()
    add_subdirectory(${FE10_AURORA_DIR} aurora EXCLUDE_FROM_ALL)
    if(FE10_AURORA_FETCHCONTENT_DIR)
      set(FETCHCONTENT_BASE_DIR "${_fe10_saved_fc_base}" CACHE PATH "" FORCE)
    endif()
    add_library(fe10_gfx OBJECT rvl-extra/gx_aurora.cpp rvl-extra/bot.cpp rvl-extra/statedump.cpp rvl-extra/verify.cpp rvl-extra/verify_tables.cpp rvl-extra/mods.cpp rvl-extra/unitsprites.cpp rvl-extra/thp_host.cpp rvl-extra/touch.cpp rvl-extra/input.cpp rvl-extra/bindings.cpp rvl-extra/mouse.cpp rvl-extra/pointer.cpp rvl-extra/rewind_ui.cpp rvl-extra/checkpointmenu.cpp rvl-extra/restart_ui.cpp rvl-extra/gamemenu.cpp rvl-extra/savetransfer.cpp rvl-extra/save_transfer.cpp rvl-extra/setupui.cpp rvl-extra/modbuild.cpp rvl-extra/update.cpp)
    set_target_properties(fe10_gfx PROPERTIES CXX_STANDARD 20)
    target_compile_options(fe10_gfx PRIVATE ${FE10_COMMON} -fno-rtti)
    target_include_directories(fe10_gfx PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
    target_link_libraries(fe10_gfx PRIVATE aurora::gx aurora::thp aurora::vi aurora::mtx aurora::kpad aurora::wpad aurora::pad aurora::core)
    target_compile_definitions(fe10_host_rt PRIVATE FE10_AURORA=1)
    if(AURORA_ENABLE_RMLUI AND (APPLE OR WIN32))
      # Embed the document and theme so packaged launches do not depend on the cwd.
      set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
                   ui/theme.rcss ui/launcher.rcss ui/prelaunch.rml ui/game_settings.rml ui/game_settings.rcss)
      file(READ ui/theme.rcss FE10_THEME)
      file(READ ui/launcher.rcss FE10_LAUNCHER_STYLE)
      file(READ ui/prelaunch.rml FE10_HOME)
      string(CONFIGURE "${FE10_HOME}" FE10_HOME)
      configure_file(ui/prelaunch_rml.hpp.in prelaunch_rml.hpp @ONLY)
      file(READ ui/game_settings.rcss FE10_GAME_STYLE)
      file(READ ui/game_settings.rml FE10_GAME_SETTINGS)
      string(CONFIGURE "${FE10_GAME_SETTINGS}" FE10_GAME_SETTINGS)
      configure_file(ui/game_settings_rml.hpp.in game_settings_rml.hpp @ONLY)
      # The launcher's own artwork (tools/launcher_art), read by the assembler.
      file(GLOB launcher_pictures CONFIGURE_DEPENDS "${FE10_ROOT}/assets/launcher/ui/*.png")
      set(FE10_PICTURE_DATA "")
      set(FE10_PICTURE_TABLE "")
      foreach(picture IN LISTS launcher_pictures)
        get_filename_component(name "${picture}" NAME_WE)
        string(MAKE_C_IDENTIFIER "fe10_picture_${name}" symbol)
        file(SIZE "${picture}" size)
        string(APPEND FE10_PICTURE_DATA "PICTURE(${symbol}, \"${picture}\")\n")
        string(APPEND FE10_PICTURE_TABLE "        {\"${name}\", {${symbol}, ${size}}},\n")
      endforeach()
      configure_file(ui/launcher_pictures.cpp.in launcher_pictures.cpp @ONLY)
      set_property(SOURCE "${CMAKE_CURRENT_BINARY_DIR}/launcher_pictures.cpp" PROPERTY OBJECT_DEPENDS "${launcher_pictures}")
      set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${launcher_pictures}) # For their sizes.
      add_library(fe10_ui OBJECT "${CMAKE_CURRENT_BINARY_DIR}/launcher_pictures.cpp" ui/prelaunch.cpp ui/launcher.cpp ui/launcher_settings.cpp
                  ui/launcher_screens.cpp ui/launcher_input.cpp ui/desktop.cpp ui/launcher_art.cpp ui/launcher_audio.cpp
                  ui/appearance.cpp ui/controllers.cpp ui/diagnostics.cpp ui/mod_manager.cpp
                  ui/mod_install.cpp ui/mod_installer.cpp ui/campaigns.cpp ui/save_manager.cpp ui/disc_progress.cpp)
      set_target_properties(fe10_ui PROPERTIES CXX_STANDARD 20)
      target_compile_options(fe10_ui PRIVATE ${FE10_COMMON} -fno-rtti)
      target_include_directories(fe10_ui PRIVATE include ui ${CMAKE_CURRENT_BINARY_DIR})
      target_link_libraries(fe10_ui PRIVATE aurora::core ZLIB::ZLIB fe10_campaign)
      target_compile_definitions(fe10_host_rt PRIVATE FE10_PRELAUNCH=1)
      target_compile_definitions(fe10_gfx PRIVATE FE10_PRELAUNCH=1)
      target_sources(fe10_gfx PRIVATE ui/game_settings.cpp)
      target_include_directories(fe10_gfx PRIVATE ui ${CMAKE_CURRENT_BINARY_DIR})
      set(launcher_saves rvl-extra/save_transfer.cpp rvl-extra/nand_host.cpp rvl-extra/exit_now.cpp rvl-extra/cloud.cpp)
      set(launcher_runtime ${launcher_saves} rvl-extra/settings.cpp rvl-extra/gamesetup.cpp ui/disc_image_stub.cpp rvl-extra/bindings.cpp
                           $<TARGET_OBJECTS:fe10_ui>)
      add_executable(fe10_launcher EXCLUDE_FROM_ALL ui/preview.cpp ${launcher_runtime})
      if(WIN32)
        target_sources(fe10_launcher PRIVATE "${launcher_icon_rc}")
      endif()
      add_executable(fe10_launcher_session_tests EXCLUDE_FROM_ALL ui/launcher_session_tests.cpp ${launcher_runtime})
      # Preview tool, not a test: renders the launcher screens to PNG files without a window or GPU.
      add_executable(fe10_launcher_shots EXCLUDE_FROM_ALL ui/launcher_shots.cpp ${launcher_runtime})
      target_include_directories(fe10_launcher_shots PRIVATE ${FE10_AURORA_DIR}/lib/rmlui)
      target_compile_definitions(fe10_launcher_shots PRIVATE
        FE10_SAMPLE_CAMPAIGN="${CMAKE_CURRENT_SOURCE_DIR}/../sdk/campaigns/river-post-2")
      foreach(launcher IN ITEMS fe10_launcher fe10_launcher_session_tests fe10_launcher_shots)
        target_include_directories(${launcher} PRIVATE include)
        target_compile_features(${launcher} PRIVATE cxx_std_20)
        target_link_libraries(${launcher} PRIVATE aurora::gx aurora::vi aurora::core ZLIB::ZLIB fe10_campaign)
        if(APPLE)
          target_link_libraries(${launcher} PRIVATE "-framework CoreFoundation" "-framework ApplicationServices")
        elseif(WIN32)
          target_link_libraries(${launcher} PRIVATE bcrypt shell32 user32)
        endif()
      endforeach()
      add_executable(fe10_desktop_tests EXCLUDE_FROM_ALL ui/desktop_tests.cpp ui/desktop.cpp
                     rvl-extra/settings.cpp rvl-extra/gamesetup.cpp ui/disc_image_stub.cpp rvl-extra/nand_host.cpp rvl-extra/exit_now.cpp rvl-extra/cloud.cpp)
      target_include_directories(fe10_desktop_tests PRIVATE include)
      target_compile_features(fe10_desktop_tests PRIVATE cxx_std_20)
      if(APPLE)
        target_link_libraries(fe10_desktop_tests PRIVATE "-framework CoreFoundation" "-framework ApplicationServices")
      elseif(WIN32)
        target_link_libraries(fe10_desktop_tests PRIVATE bcrypt shell32 user32 comdlg32)
      endif()
      # No game, GPU, SDL window or external test framework required.
      add_executable(fe10_launcher_tests EXCLUDE_FROM_ALL ui/launcher_tests.cpp ui/controllers.cpp ui/diagnostics.cpp
                     ui/disc_progress.cpp ui/mod_manager.cpp rvl-extra/bindings.cpp rvl-extra/cloud.cpp rvl-extra/settings.cpp)
      target_link_libraries(fe10_launcher_tests PRIVATE aurora::gx aurora::vi aurora::core)
      # Source archives may not include a Git checkout.
      execute_process(COMMAND git rev-parse --short=12 HEAD WORKING_DIRECTORY "${FE10_ROOT}"
                      OUTPUT_VARIABLE launcher_revision OUTPUT_STRIP_TRAILING_WHITESPACE ERROR_QUIET)
      if(launcher_revision MATCHES "^[0-9a-f]+$")
        foreach(target IN ITEMS fe10_ui fe10_launcher_tests)
          target_compile_definitions(${target} PRIVATE FE10_BUILD_REVISION="${launcher_revision}")
        endforeach()
      endif()
      add_executable(fe10_mod_install_tests EXCLUDE_FROM_ALL ui/mod_install_tests.cpp ui/mod_install.cpp
                     ui/mod_installer.cpp)
      target_include_directories(fe10_mod_install_tests PRIVATE include)
      target_compile_features(fe10_mod_install_tests PRIVATE cxx_std_20)
      target_link_libraries(fe10_mod_install_tests PRIVATE ZLIB::ZLIB fe10_campaign)
      foreach(suite IN ITEMS fe10_mod_install_tests fe10_launcher_session_tests)
        target_compile_definitions(${suite} PRIVATE
          FE10_SAMPLE_CAMPAIGN="${CMAKE_CURRENT_SOURCE_DIR}/../sdk/campaigns/river-post-2")
      endforeach()
      add_executable(fe10_services_tests EXCLUDE_FROM_ALL mods/services_tests.cpp mods/registry.cpp mods/services.cpp
                     mods/save_service.cpp mods/texture_service.cpp mods/ui_service.cpp
                     rvl-extra/settings.cpp)
      target_include_directories(fe10_services_tests PRIVATE include mods)
      target_compile_features(fe10_services_tests PRIVATE cxx_std_17)
      if(WIN32)
        target_link_libraries(fe10_services_tests PRIVATE shell32)
      endif()
      # Pure logic of the domain services (validation, clamping, tables) without game globals:
      # one file per module under mods/tests/ (docs/port/DOMAIN_SERVICES_PLAN.md).
      add_executable(fe10_fe_logic_tests EXCLUDE_FROM_ALL mods/tests/fe_logic_tests.cpp
                     mods/tests/fe_data_tests.cpp mods/tests/fe_units_tests.cpp mods/tests/fe_map_tests.cpp
                     mods/tests/fe_battle_tests.cpp mods/tests/fe_events_tests.cpp mods/tests/fe_rng_tests.cpp)
      target_include_directories(fe10_fe_logic_tests PRIVATE include mods)
      target_compile_features(fe10_fe_logic_tests PRIVATE cxx_std_17)
      add_executable(fe10_json_tests EXCLUDE_FROM_ALL ui/json_tests.cpp)
      target_include_directories(fe10_json_tests PRIVATE include)
      target_compile_features(fe10_json_tests PRIVATE cxx_std_17)
      target_include_directories(fe10_launcher_tests PRIVATE include)
      target_compile_features(fe10_launcher_tests PRIVATE cxx_std_20)
      add_executable(fe10_save_manager_tests EXCLUDE_FROM_ALL ui/save_manager_tests.cpp
                     rvl-extra/settings.cpp ${launcher_saves})
      target_include_directories(fe10_save_manager_tests PRIVATE include)
      target_compile_features(fe10_save_manager_tests PRIVATE cxx_std_20)
      if(APPLE)
        target_link_libraries(fe10_save_manager_tests PRIVATE "-framework CoreFoundation")
      elseif(WIN32)
        target_link_libraries(fe10_save_manager_tests PRIVATE user32)
      endif()
      add_executable(fe10_map_interpolation_tests EXCLUDE_FROM_ALL rvl-extra/map_interpolation_tests.cpp)
      add_executable(fe10_unit_sprites_tests EXCLUDE_FROM_ALL rvl-extra/unitsprites_tests.cpp rvl-extra/unitsprites.cpp
                     rvl-extra/settings.cpp)
      target_include_directories(fe10_unit_sprites_tests PRIVATE include)
      target_compile_features(fe10_unit_sprites_tests PRIVATE cxx_std_20)
      target_link_libraries(fe10_unit_sprites_tests PRIVATE aurora::gx aurora::core)
      set(fe10_graphics_tests fe10_desktop_tests fe10_launcher_tests fe10_launcher_session_tests
                             fe10_mod_install_tests fe10_save_manager_tests fe10_json_tests
                             fe10_services_tests fe10_fe_logic_tests fe10_unit_sprites_tests fe10_map_interpolation_tests)
      enable_testing()
      add_subdirectory(campaign EXCLUDE_FROM_ALL)
      add_subdirectory(editor EXCLUDE_FROM_ALL)
      target_sources(fe10_gfx PRIVATE editor/host.cpp editor/campaign_host.cpp editor/campaign_shop.cpp editor/campaign_arena.cpp)
      target_include_directories(fe10_gfx PRIVATE campaign)
      add_custom_target(fe10_graphics_tests DEPENDS ${fe10_graphics_tests} fe10_editor_tests fe10_editor_formats_tests
          fe10_editor_texture_tests fe10_editor_model_tests fe10_editor_picture_tests fe10_editor_music_tests fe10_editor_ui_tests)
      foreach(suite IN LISTS fe10_graphics_tests)
        string(REGEX REPLACE "_tests$" "" test_name "${suite}")
        add_test(NAME ${test_name} COMMAND ${suite})
        set_tests_properties(${test_name} PROPERTIES LABELS graphics TIMEOUT 30)
      endforeach()
      # The standalone preview skips the game's DOL split, which normally
      # installs dtk. Stage the same disc reader beside the preview executable.
      set(launcher_dtk "${CMAKE_CURRENT_BINARY_DIR}/dtk${CMAKE_EXECUTABLE_SUFFIX}")
      set(build_dtk "${FE10_ROOT}/build/tools/dtk${CMAKE_EXECUTABLE_SUFFIX}")
      if(EXISTS "${build_dtk}")
        add_custom_command(OUTPUT "${launcher_dtk}"
          COMMAND ${CMAKE_COMMAND} -E copy "${build_dtk}" "${launcher_dtk}"
          DEPENDS "${build_dtk}" VERBATIM)
      else()
        set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${FE10_ROOT}/configure.py")
        file(STRINGS "${FE10_ROOT}/configure.py" dtk_version REGEX "^config[.]dtk_tag = ")
        string(REGEX MATCH "v[0-9.]+" dtk_tag "${dtk_version}")
        add_custom_command(OUTPUT "${launcher_dtk}"
          COMMAND ${Python3_EXECUTABLE} "${FE10_ROOT}/tools/download_tool.py" dtk "${launcher_dtk}.tmp" --tag "${dtk_tag}"
          COMMAND ${CMAKE_COMMAND} -E rename "${launcher_dtk}.tmp" "${launcher_dtk}"
          DEPENDS "${FE10_ROOT}/tools/download_tool.py" VERBATIM)
      endif()
      add_custom_target(fe10_launcher_dtk DEPENDS "${launcher_dtk}")
      add_dependencies(fe10_launcher fe10_launcher_dtk)
    endif()
    if(IOS)
      target_compile_definitions(fe10_gfx PRIVATE FE10_IOS=1)
      target_link_libraries(fe10_host_rt PRIVATE ${AURORA_SDL3_TARGET})
    endif()
    if(FE10_LINUX)
      # Linux: snd_output.cpp (SDL3 audio), gamesetup/crashreport (SDL message boxes), Zydis (crashreport.cpp)
      target_link_libraries(fe10_host_rt PRIVATE ${AURORA_SDL3_TARGET})
      target_link_libraries(fe10_gfx PRIVATE Zydis)
    endif()
    set(FE10_GFX_OBJECTS $<TARGET_OBJECTS:fe10_gfx>)
    if(WIN32)
      set(FE10_EXTERN_LIBS --extern-libs $<TARGET_FILE:aurora_gx> $<TARGET_FILE:aurora_thp> $<TARGET_FILE:aurora_vi> $<TARGET_FILE:aurora_mtx> $<TARGET_FILE:aurora_kpad> $<TARGET_FILE:aurora_wpad> $<TARGET_FILE:aurora_pad> $<TARGET_FILE:aurora_core> $<TARGET_FILE:imgui>
          $<TARGET_LINKER_FILE:${AURORA_SDL3_TARGET}>)
    else()
      set(FE10_EXTERN_LIBS --extern-libs $<TARGET_FILE:aurora_gx> $<TARGET_FILE:aurora_thp> $<TARGET_FILE:aurora_vi> $<TARGET_FILE:aurora_mtx> $<TARGET_FILE:aurora_kpad> $<TARGET_FILE:aurora_wpad> $<TARGET_FILE:aurora_pad> $<TARGET_FILE:aurora_core> $<TARGET_FILE:imgui>
          $<TARGET_FILE:${AURORA_SDL3_TARGET}>)   # touch.cpp / iOS main call SDL directly
    endif()
    if(TARGET fe10_ui)
      list(APPEND FE10_GFX_OBJECTS $<TARGET_OBJECTS:fe10_ui>)
      # Include the editor bridge in host_link's scan too. Otherwise the
      # generated stubs shadow its static library even on a successful link.
      list(APPEND FE10_EXTERN_LIBS $<TARGET_FILE:rmlui_core> $<TARGET_FILE:fe10_radiant> $<TARGET_FILE:fe10_campaign>)
      set(FE10_EDITOR_DEPS fe10_radiant fe10_campaign)
      # On Windows scan the import library, not the DLL, for host symbols.
      if(WIN32)
        list(APPEND FE10_EXTERN_LIBS $<TARGET_LINKER_FILE:ZLIB::ZLIB>)
      else()
        list(APPEND FE10_EXTERN_LIBS $<TARGET_FILE:ZLIB::ZLIB>)
      endif()
    endif()
  else()
    target_sources(fe10_host_rt PRIVATE rvl-extra/interpolation_null.cpp)
  endif()

  if(WIN32 OR FE10_LINUX)
    if(FE10_EXTERN_LIBS)
      list(APPEND FE10_EXTERN_LIBS $<TARGET_FILE:Zydis> $<TARGET_FILE:Zycore>)
    else()
      set(FE10_EXTERN_LIBS --extern-libs $<TARGET_FILE:Zydis> $<TARGET_FILE:Zycore>)
    endif()
  endif()
  if(FE10_LUAU)
    # host_link.py stubs every symbol it cannot find: it must see the VM and the compiler.
    if(FE10_EXTERN_LIBS)
      list(APPEND FE10_EXTERN_LIBS $<TARGET_FILE:Luau.VM> $<TARGET_FILE:Luau.Compiler>)
    else()
      set(FE10_EXTERN_LIBS --extern-libs $<TARGET_FILE:Luau.VM> $<TARGET_FILE:Luau.Compiler>)
    endif()
  endif()

  if(FE10_HD_MOVIES)
    if(NOT FE10_EXTERN_LIBS)
      set(FE10_EXTERN_LIBS --extern-libs)
    endif()
    list(APPEND FE10_EXTERN_LIBS $<TARGET_FILE:fe10_vpx> $<TARGET_FILE:opus>)
  endif()

  set(HGEN ${CMAKE_CURRENT_BINARY_DIR}/hostgen)
  # A different extract may have older timestamps. Key the generated tables
  # on DOL contents when configuring a native build. Object-only CI has no disc.
  set(FE10_DOL "${FE10_ROOT}/orig/RFEE01/sys/main.dol")
  if(EXISTS "${FE10_DOL}")
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${FE10_DOL}")
    file(SHA1 "${FE10_DOL}" FE10_DOL_HASH)
    file(GENERATE OUTPUT ${HGEN}/disc.sha1 CONTENT "${FE10_DOL_HASH}")
    set(FE10_DISC_DEPS ${HGEN}/disc.sha1 "${FE10_DOL}")
    # The launcher compares the selected disc with the one behind these tables.
    set_source_files_properties(rvl-extra/gamesetup.cpp rvl-extra/disc_image.cpp PROPERTIES
      COMPILE_DEFINITIONS "FE10_BUILD_DOL_SHA1=\"${FE10_DOL_HASH}\"")
  endif()
  file(GENERATE OUTPUT ${HGEN}/game_objects.txt CONTENT "$<JOIN:$<TARGET_OBJECTS:fe10_game_all>,\n>\n")
  set(FE10_LINK_ENV)
  if(NOT "${FE10_WIN_BASE}" STREQUAL "")
    # game window address (fe10/host.h; gen_data.py reads it from the environment)
    set(FE10_LINK_ENV ${CMAKE_COMMAND} -E env FE10_WIN_BASE=${FE10_WIN_BASE})
    foreach(t fe10_host_rt fe10_host_sdk fe10_gfx)
      if(TARGET ${t})
        target_compile_definitions(${t} PRIVATE FE10_WIN_BASE=${FE10_WIN_BASE}ull)
      endif()
    endforeach()
  endif()
  if(FE10_LINUX)
    set(FE10_LINK_ENV ${FE10_LINUX_LINK_ENV} "FE10_WIN_BASE=0")
  endif()
  if(WIN32)
    set(FE10_LINK_ENV ${FE10_WIN_LINK_ENV})
    if(NOT "${FE10_WIN_BASE}" STREQUAL "")
      list(APPEND FE10_LINK_ENV "FE10_WIN_BASE=${FE10_WIN_BASE}")
    else()
      list(APPEND FE10_LINK_ENV "FE10_WIN_BASE=0")
    endif()
  endif()
  if(IOS)
    # docs/port/IOS.md: system symbols from the iOS SDK, marker objects for the iOS target
    set(FE10_LINK_ENV ${CMAKE_COMMAND} -E env FE10_WIN_BASE=${FE10_WIN_BASE} SDKROOT=${CMAKE_OSX_SYSROOT}
        "FE10_MARKER_CFLAGS=-target arm64-apple-ios${CMAKE_OSX_DEPLOYMENT_TARGET}${FE10_IOS_TRIPLE_SUFFIX} -isysroot ${CMAKE_OSX_SYSROOT}")
  endif()
  add_custom_command(
    OUTPUT ${HGEN}/objects.txt ${HGEN}/host_data.c ${HGEN}/host_stubs.c ${HGEN}/link_report.txt
    COMMAND ${FE10_LINK_ENV} ${Python3_EXECUTABLE} -I ${FE10_ROOT}/tools/port/host_link.py
            --objects-list ${HGEN}/game_objects.txt --out-dir ${HGEN}
            --host $<TARGET_OBJECTS:fe10_host_rt> $<TARGET_OBJECTS:fe10_host_sdk> ${FE10_GFX_OBJECTS}
            ${FE10_EXTERN_LIBS}
    DEPENDS $<TARGET_OBJECTS:fe10_game_all> $<TARGET_OBJECTS:fe10_host_rt> $<TARGET_OBJECTS:fe10_host_sdk>
            ${FE10_GFX_OBJECTS} ${FE10_EDITOR_DEPS}
            ${HGEN}/game_objects.txt ${FE10_DISC_DEPS}
            ${FE10_ROOT}/tools/port/rfee01.py
            ${FE10_ROOT}/config/RFEE01/config.yml ${FE10_ROOT}/config/RFEE01/splits.txt
            ${FE10_ROOT}/config/RFEE01/symbols.txt
            ${FE10_ROOT}/tools/port/host_link.py ${FE10_ROOT}/tools/port/gen_data.py
            ${FE10_ROOT}/tools/port/wii_data.txt ${FE10_ROOT}/tools/port/wii_pools.txt
    COMMAND_EXPAND_LISTS
    COMMENT "Selecting definitions, generating game data and stubs (host_link.py)")
  add_custom_target(fe10_host_prep DEPENDS ${HGEN}/objects.txt)
  add_library(fe10_host_gen OBJECT ${HGEN}/host_data.c ${HGEN}/host_stubs.c)
  target_compile_options(fe10_host_gen PRIVATE ${FE10_COMMON} -Wno-pointer-to-int-cast -Wno-incompatible-library-redeclaration
                         -Wno-builtin-requires-header)

  add_executable(fe10_host $<TARGET_OBJECTS:fe10_host_rt> $<TARGET_OBJECTS:fe10_host_sdk>
                 $<TARGET_OBJECTS:fe10_host_gen> ${FE10_GFX_OBJECTS})
  if(TARGET fe10_ui)
    target_link_libraries(fe10_host PRIVATE ZLIB::ZLIB)
    if(APPLE)
      target_link_libraries(fe10_host PRIVATE "-framework ApplicationServices")
    endif()
  endif()
  if(APPLE)
    # P4 audio output (snd_output.cpp): CoreAudio output unit
    target_link_libraries(fe10_host PRIVATE "-framework AudioToolbox" "-framework CoreFoundation")
  endif()
  if(WIN32)
    target_sources(fe10_host PRIVATE "${launcher_icon_rc}")
    target_link_libraries(fe10_host PRIVATE Zydis dbghelp winmm ole32 shell32 bcrypt comdlg32 user32)
    # the manifest makes UTF-8 the program's code page (paths with umlauts etc.)
    enable_language(RC)
    target_sources(fe10_host PRIVATE rvl-extra/windows_app.rc)
    set_source_files_properties(rvl-extra/windows_app.rc PROPERTIES
      OBJECT_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/rvl-extra/windows_app.manifest)
  endif()
  if(FE10_LINUX)
    target_link_libraries(fe10_host PRIVATE Zydis dl pthread)
  endif()
  if(IOS)
    # iOS/iPadOS app bundle (docs/port/IOS.md, tools/ios/ios_build.sh)
    set(FE10_IOS_BUNDLE_ID "local.fe10.host" CACHE STRING "bundle identifier of the iOS app")
    configure_file(ios/Info.plist.in ${CMAKE_CURRENT_BINARY_DIR}/Info.plist @ONLY)
    set_target_properties(fe10_host PROPERTIES MACOSX_BUNDLE ON
      MACOSX_BUNDLE_INFO_PLIST ${CMAKE_CURRENT_BINARY_DIR}/Info.plist)
    target_link_libraries(fe10_host PRIVATE "-framework AVFAudio" "-framework UIKit" "-framework Foundation")
  endif()
  if(FE10_AURORA_DIR)
    target_link_libraries(fe10_host PRIVATE aurora::gx aurora::thp aurora::vi aurora::mtx aurora::kpad aurora::wpad aurora::pad aurora::core)
    add_dependencies(fe10_host_prep aurora_gx aurora_vi aurora_mtx aurora_kpad aurora_wpad aurora_pad aurora_core)
  endif()
  if(FE10_HD_MOVIES)
    target_link_libraries(fe10_host PRIVATE fe10_vpx opus)
    add_dependencies(fe10_host_prep fe10_vpx opus)
  endif()
  if(FE10_LUAU)
    target_link_libraries(fe10_host PRIVATE Luau.VM Luau.Compiler)
    add_dependencies(fe10_host_prep Luau.VM Luau.Compiler)
  endif()
  add_dependencies(fe10_host fe10_host_prep)
  if(TARGET fe10_radiant)
    target_link_libraries(fe10_host PRIVATE fe10_radiant)
  endif()
  if(FE10_STACK_CHECK AND (WIN32 OR FE10_LINUX))
    target_sources(fe10_host PRIVATE rvl-extra/stackcheck.c)
  endif()
  if(WIN32)
    target_link_options(fe10_host PRIVATE
      -mwindows   # no console window; host_main.cpp opens the missing standard streams
      "@${HGEN}/objects.txt"
      -Wl,--image-base,0x40000000 -Wl,--disable-dynamicbase -Wl,--disable-high-entropy-va)
  elseif(FE10_LINUX)
    target_link_options(fe10_host PRIVATE "@${HGEN}/objects.txt" ${FE10_LINUX_LINK_OPTS})
    if(FE10_AURORA_DIR)
      target_link_libraries(fe10_host PRIVATE ${AURORA_SDL3_TARGET})
    endif()
  else()
    target_link_options(fe10_host PRIVATE -Wl,-filelist,${HGEN}/objects.txt)
  endif()
  set_target_properties(fe10_host PROPERTIES LINK_DEPENDS ${HGEN}/objects.txt)
endif()
