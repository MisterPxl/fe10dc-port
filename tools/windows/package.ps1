<#
Stages a self-contained Windows x64 distribution folder from an existing build.

.\tools\windows\package.ps1
.\tools\windows\package.ps1 -BuildDir build\port-gfx -OutDir "dist\Radiant Dawn"

The folder holds fe10_host.exe, its DLLs, dtk.exe (the launcher extracts disc images with it), LICENSE, THIRD_PARTY.txt and README.txt. It never contains game data.

.PARAMETER BuildDir     build folder with fe10_host.exe (default build\port-gfx)
.PARAMETER OutDir       output folder (default dist\Radiant Dawn); files are copied over it
.PARAMETER DtkExe       dtk.exe to bundle (default build\tools\dtk.exe)
.PARAMETER PipelineCache  optional local Aurora pipeline_cache.db to seed a cold start
.PARAMETER NoVcRuntime  do not copy the app-local VC++ runtime DLLs (vcruntime140, msvcp140, ...) from System32
.PARAMETER LlvmBin      folder with llvm-strip.exe (default: PATH). The packaged exe has no debug info: it is 12 MB
                        instead of 55 and does not carry the build paths of this machine
.PARAMETER IncludeMods  also copy build\mods-out\* to mods-optional\. Those mods are generated from the
                        user's own game files and must not be shared; leave this off for anything you distribute.
.PARAMETER Release      a package that can be shared (docs/port/RELEASE.md): refuses a build with embedded game
                        data and -IncludeMods; bundles the mod builder in modbuilder\ (pinned python-build-standalone
                        CPython 3.11 with Pillow and numpy, the builder scripts, pre-rendered button glyphs, xxh64.dll,
                        free fonts for the sharp font); runs check_release.py and check_paths.py over the folder and
                        writes dist\ferd-windows-x86_64.zip. Downloads (pinned, SHA-256 checked) stay in build\release-dl.
.PARAMETER Ffmpeg       folder with the small ffmpeg.exe and LICENSE.txt for the Blu-ray movies (default build\ffmpeg-windows;
                        cross-built on Linux: tools/ffmpeg/build.sh --windows -o build/ffmpeg-windows)
.PARAMETER Python       Python for check_release.py, check_paths.py and the glyph pre-render (default: python)
.PARAMETER GlyphPython  Python with cairosvg or resvg_py for prerender.py (default: -Python with resvg_py installed
                        into build\release-dl\glyph-site by pip)
#>
param(
    [string]$BuildDir = "build\port-gfx",
    [string]$OutDir = "dist\Radiant Dawn",
    [string]$DtkExe = "build\tools\dtk.exe",
    [string]$PipelineCache = "",
    [string]$LlvmBin = "",
    [switch]$IncludeMods,
    [switch]$NoVcRuntime,
    [switch]$Release,
    [string]$Ffmpeg = "build\ffmpeg-windows",
    [string]$Python = "python",
    [string]$GlyphPython = ""
)
$ErrorActionPreference = "Stop"

$Root = (Resolve-Path (Join-Path $PSScriptRoot "..\..")).Path
function Resolve-InRoot([string]$p) {
    if ([System.IO.Path]::IsPathRooted($p)) { return $p }
    return Join-Path $Root $p
}
$BuildDir = Resolve-InRoot $BuildDir
$OutDir = Resolve-InRoot $OutDir
$DtkExe = Resolve-InRoot $DtkExe
$NodDll = Resolve-InRoot "build\tools\nod\nod.dll"
$Ffmpeg = Resolve-InRoot $Ffmpeg

$exe = Join-Path $BuildDir "fe10_host.exe"
if (-not (Test-Path -LiteralPath $exe)) { throw "fe10_host.exe not found in $BuildDir (build it first with tools\windows\build.ps1)" }
if (-not (Test-Path -LiteralPath $DtkExe)) { throw "dtk.exe not found at $DtkExe (build it first with tools\windows\build.ps1)" }
if (-not (Test-Path -LiteralPath $NodDll)) { throw "nod.dll not found at $NodDll (python -I tools\port\fetch_nod.py)" }

if ($Release) {
    foreach ($n in "ffmpeg.exe", "LICENSE.txt") {
        if (-not (Test-Path -LiteralPath (Join-Path $Ffmpeg $n))) { throw "$n not found in $Ffmpeg (build it with tools/ffmpeg/build.sh --windows, or pass -Ffmpeg)" }
    }
    if ($IncludeMods) { throw "-IncludeMods: mods are made from the game, never part of a release" }
    $hd = Join-Path $BuildDir "hostgen\host_data.c"
    if (-not (Test-Path -LiteralPath $hd)) { throw "$hd not found" }
    $nops = Select-String -LiteralPath $hd -Pattern 'fe10_dol_nops = (\d+);' | Select-Object -First 1
    if (-not $nops -or [int]$nops.Matches[0].Groups[1].Value -eq 0) {
        throw "$exe has no data-from-disc ops (built with FE10_DATA_EMBED=1?): never release it"
    }
    # an installed game refuses a package whose program has another number (docs/port/UPDATE.md)
    $want = (Get-Content -LiteralPath (Join-Path $Root "port\version.txt") -TotalCount 1).Trim()
    $got = (& $exe --fe10-version | Out-String).Trim()
    if ($got -ne $want) { throw "$exe says version '$got', port\version.txt $want" }
    # a clean folder: nothing of an earlier (own-use) package may end up in the zip
    if (Test-Path -LiteralPath $OutDir) { Remove-Item -LiteralPath $OutDir -Recurse -Force }
}
New-Item -ItemType Directory -Force -Path $OutDir | Out-Null
$strip = if ($LlvmBin) { Join-Path $LlvmBin "llvm-strip.exe" } else { (Get-Command llvm-strip.exe -ErrorAction SilentlyContinue).Source }
if (-not $strip -or -not (Test-Path -LiteralPath $strip)) { throw "llvm-strip.exe not found: pass -LlvmBin <llvm-mingw\bin>" }
& $strip --strip-debug -o (Join-Path $OutDir "fe10_host.exe") $exe
if ($LASTEXITCODE -ne 0) { throw "llvm-strip failed ($LASTEXITCODE)" }
$dlls = Get-ChildItem -LiteralPath $BuildDir -Filter *.dll -File
foreach ($d in $dlls) { Copy-Item -LiteralPath $d.FullName -Destination $OutDir -Force }
if (-not $NoVcRuntime) {
    foreach ($n in "vcruntime140.dll", "vcruntime140_1.dll", "msvcp140.dll", "msvcp140_atomic_wait.dll") {
        $src = Join-Path $env:SystemRoot "System32\$n"
        if (Test-Path -LiteralPath $src) { Copy-Item -LiteralPath $src -Destination $OutDir -Force }
        else { Write-Warning "$n not found in System32; install the VC++ 2015-2022 x64 redistributable or copy it by hand" }
    }
}
$seed = Join-Path $OutDir "initial_pipeline_cache.db"
if ($PipelineCache) {
    python -I (Join-Path $Root "tools/port/pipeline_seed.py") (Resolve-InRoot $PipelineCache) $seed
    if ($LASTEXITCODE -ne 0) { throw "Could not export initial pipeline cache" }
} elseif (Test-Path -LiteralPath $seed -PathType Leaf) {
    Remove-Item -LiteralPath $seed -Force
}
Copy-Item -LiteralPath $DtkExe -Destination (Join-Path $OutDir "dtk.exe") -Force
Copy-Item -LiteralPath $NodDll -Destination (Join-Path $OutDir "nod.dll") -Force
Copy-Item -LiteralPath (Join-Path $Root "LICENSE") -Destination $OutDir -Force
Copy-Item -LiteralPath (Join-Path $Root "port/ui/RmlUi-LICENSE.txt") -Destination $OutDir -Force
Copy-Item -LiteralPath (Join-Path $Root "tools\windows\THIRD_PARTY.txt") -Destination $OutDir -Force
Copy-Item -LiteralPath (Join-Path $Root "port/mods/Luau-LICENSE.txt") -Destination $OutDir -Force

$readme = @'
Radiant Dawn (native PC port, Windows x64)
==========================================

You need your own copy of Fire Emblem: Radiant Dawn (Wii, USA, game ID RFEE01, revision 0 or 1).
The game reads its data tables from your disc files at every start. It accepts only the disc revision it was built from. Set up game names that revision.

How to start
  1. Double-click fe10_host.exe in Explorer. Keep the whole package folder together.
  2. Open Set up game. Choose disc image imports your ISO, WBFS or RVZ using the bundled dtk.exe
     and needs 3.2 GB free in your profile. Use extracted folder selects your files/ and sys/
     folder in place.
  3. Open Settings > Tools > Controllers to check or change the device assigned to Port 1.
  4. Select Play after verification. Save your progress in-game before choosing
     F1 > Return to launcher > End session and return.

Controls and customization
  Move focus with Up/Down, D-pad or left stick. Press Enter or Confirm to select and Escape
  or Cancel to go back. F11 toggles fullscreen during play.
  Drop a folder or ZIP with mod.ini on Home or Mods, then choose Install.
  Open Settings > Tools > Appearance for launcher audio, motion and custom PNGs.
  Hold Shift while opening the app to bypass Direct launch.

User folder (settings, game files, saves, caches, crash reports, mods):
  %APPDATA%\Radiant Dawn
Open Settings > General > Open folder to find these locations in Explorer.
Set the FE10_USER_DIR environment variable to use another profile folder.

Recovery
  After a failed session, use Session recovery to retry, play once without mods, reset graphics
  or view diagnostics. Open Settings > Tools > Saves to transfer saves or restore a backup.
  Settings > Tools > Diagnostics can preview and save a redacted report.

Automation / tests: set FE10_DISC=<disc image or extracted folder> to skip the launcher.
Errors then go to stderr as "fe10-setup: ...".

Optional enhancement mods (sharper font, button icons, ...) are generated from your own game
files with tools\windows\make_mods.ps1 in the source repository; copy the result into the
"mods" folder of the user folder. Do not share them.

Saves keep the console's format; see docs\port\SAVE_TRANSFER.md in the source repository
for importing saves from Dolphin or a Wii.

The Microsoft Visual C++ runtime DLLs (vcruntime140*.dll, msvcp140*.dll) sit next to the exe so
no separate redistributable install is needed.

License: see LICENSE (CC0 1.0). The game itself belongs to its owners and is not included.
'@
Set-Content -LiteralPath (Join-Path $OutDir "README.txt") -Value ($readme -replace "`r?`n", "`r`n") -Encoding ASCII

if ($IncludeMods) {
    $modsOut = Join-Path $Root "build\mods-out"
    if (-not (Test-Path -LiteralPath $modsOut)) { throw "build\mods-out not found (run tools\windows\make_mods.ps1 -Out build\mods-out first)" }
    $dst = Join-Path $OutDir "mods-optional"
    New-Item -ItemType Directory -Force -Path $dst | Out-Null
    Copy-Item -Path (Join-Path $modsOut "*") -Destination $dst -Recurse -Force
    Write-Warning "mods-optional holds data generated from your game files: do not redistribute this folder."
}

if ($Release) {
    $DlDir = Join-Path $Root "build\release-dl"
    New-Item -ItemType Directory -Force -Path $DlDir | Out-Null
    # pinned inputs: name, SHA-256, URL (python-build-standalone 20260901 as on the Mac; SHA256SUMS of that release)
    $Pins = @{
        python = "cpython-3.11.16+20260901-x86_64-pc-windows-msvc-install_only.tar.gz",
            "6be524fa6752af802146a4adc7d098565425b0b1c166e19a5a7a4c8cccb86bf6",
            "https://github.com/astral-sh/python-build-standalone/releases/download/20260901/cpython-3.11.16%2B20260901-x86_64-pc-windows-msvc-install_only.tar.gz"
        latin = "pagella.zip", "e16078d19860d68a54bcaedc00e35c2a81b396cdc36842700f1d556f89cf8ef2",
            "https://www.gust.org.pl/projects/e-foundry/tex-gyre/pagella/qpl2_501otf.zip"
        latinLicense = "latin-LICENSE.txt", "5eb61bb836bb1845ef668717cb15b382e997748ce2629e4388cc5e4c3fa4e433",
            "https://www.gust.org.pl/projects/e-foundry/licenses/GUST-FONT-LICENSE.txt"
        jp = "jp.otf", "dff723ba59d57d136764a04b9b2d03205544f7cd785a711442d6d2d085ac5073",
            "https://raw.githubusercontent.com/notofonts/noto-cjk/Sans2.004/Sans/SubsetOTF/JP/NotoSansJP-Regular.otf"
        jpLicense = "jp-LICENSE.txt", "6a73f9541c2de74158c0e7cf6b0a58ef774f5a780bf191f2d7ec9cc53efe2bf2",
            "https://raw.githubusercontent.com/notofonts/noto-cjk/Sans2.004/LICENSE"
    }
    $PipPkgs = "pillow==13.0.0", "numpy==2.4.6"
    function Get-Pinned([string]$what) {
        $name, $sha, $url = $Pins[$what]
        $f = Join-Path $DlDir $name
        if (-not (Test-Path -LiteralPath $f)) {
            & "$env:SystemRoot\System32\curl.exe" -fsSL --retry 3 -o "$f.part" $url
            if ($LASTEXITCODE) { throw "download failed: $url" }
            Move-Item -LiteralPath "$f.part" -Destination $f
        }
        if ((Get-FileHash -LiteralPath $f -Algorithm SHA256).Hash -ne $sha) { throw "SHA-256 of $f differs from the pinned one" }
        $f
    }
    $tar = "$env:SystemRoot\System32\tar.exe"   # bsdtar: .tar.gz and .zip
    function Expand-To([string]$archive, [string]$dir) {
        New-Item -ItemType Directory -Force -Path $dir | Out-Null
        & $tar -xf $archive -C $dir
        if ($LASTEXITCODE) { throw "cannot unpack $archive" }
    }
    $env:PYTHONDONTWRITEBYTECODE = "1"

    # --- the mod builder (modbuild.cpp: modbuilder\ next to fe10_host.exe, python\python.exe) ---
    $mb = Join-Path $OutDir "modbuilder"
    Expand-To (Get-Pinned python) $mb                       # -> modbuilder\python
    $pyb = Join-Path $mb "python\python.exe"
    & $pyb -I -c "import sys; assert sys.version_info[:2] == (3, 11)"
    if ($LASTEXITCODE) { throw "no CPython 3.11 at $pyb" }
    $site = Join-Path $mb "python\Lib\site-packages"
    & $pyb -I -m pip install -q --disable-pip-version-check --no-cache-dir --only-binary=:all: --target $site @PipPkgs
    if ($LASTEXITCODE) { throw "pip install of $PipPkgs failed" }
    foreach ($p in "include", "libs", "tcl", "Scripts", "Lib\test", "Lib\idlelib", "Lib\tkinter", "Lib\turtledemo",
                   "Lib\lib2to3", "Lib\ensurepip") {
        $q = Join-Path $mb "python\$p"
        if (Test-Path -LiteralPath $q) { Remove-Item -LiteralPath $q -Recurse -Force }
    }
    Get-ChildItem -LiteralPath (Join-Path $mb "python\DLLs") -Filter "_tkinter*" -ErrorAction SilentlyContinue | Remove-Item -Force
    Get-ChildItem -LiteralPath (Join-Path $mb "python\DLLs") -Filter "t*8*.dll" -ErrorAction SilentlyContinue | Remove-Item -Force
    # pip (and its console scripts with this machine's path) is not needed by the player
    Get-ChildItem -LiteralPath $site -Directory | Where-Object { $_.Name -eq "pip" -or $_.Name -like "pip-*.dist-info" -or $_.Name -eq "bin" } |
        Remove-Item -Recurse -Force
    Get-ChildItem -LiteralPath (Join-Path $mb "python\Lib\site-packages") -Directory | Where-Object { $_.Name -like "setuptools*" -or $_.Name -like "_distutils_hack" -or $_.Name -like "pkg_resources" } |
        Remove-Item -Recurse -Force
    Get-ChildItem -LiteralPath $site -Filter "distutils-precedence.pth" | Remove-Item -Force
    & $pyb -I -c "import sys, PIL, PIL.Image, PIL.ImageFont, numpy; print('mod builder Python', sys.version.split()[0], 'Pillow', PIL.__version__, 'numpy', numpy.__version__)"
    if ($LASTEXITCODE) { throw "the bundled Python cannot import Pillow / numpy" }

    # scripts: everything build_all.py runs (tools/mods, its button_icons and the format readers)
    # and the updater (app_update.py)
    $tm = Join-Path $mb "tools\mods"; $tb = Join-Path $tm "button_icons"; $tf = Join-Path $mb "tools\formats"
    New-Item -ItemType Directory -Force -Path $tb, $tf, (Join-Path $mb "fonts") | Out-Null
    Copy-Item -Path (Join-Path $Root "tools\mods\*.py"), (Join-Path $Root "tools\mods\*.json"), (Join-Path $Root "tools\mods\mod_versions.tsv") -Destination $tm
    foreach ($n in "build_button_icons.py", "mapping.tsv", "styles.tsv", "LICENSE.txt", "README.md") {
        Copy-Item -LiteralPath (Join-Path $Root "tools\mods\button_icons\$n") -Destination $tb
    }
    Copy-Item -LiteralPath (Join-Path $Root "tools\mods\button_icons\glyphs") -Destination (Join-Path $tb "glyphs") -Recurse
    Copy-Item -Path (Join-Path $Root "tools\formats\*.py") -Destination $tf
    # button glyphs (Kenney Input Prompts, CC0) pre-rendered to PNG: no SVG renderer on the player's PC
    Copy-Item -LiteralPath (Join-Path $Root "tools\mods\button_icons\kenney") -Destination (Join-Path $mb "glyphs") -Recurse
    $gpy = $GlyphPython
    $oldPP = $env:PYTHONPATH
    if (-not $gpy) {
        $gsite = Join-Path $DlDir "glyph-site"
        if (-not (Test-Path -LiteralPath (Join-Path $gsite "resvg_py"))) {
            & $Python -m pip install -q --disable-pip-version-check --target $gsite resvg_py pillow
            if ($LASTEXITCODE) { throw "pip install resvg_py failed (or pass -GlyphPython)" }
        }
        $gpy = $Python
        $env:PYTHONPATH = $gsite
    }
    & $gpy (Join-Path $Root "tools\mods\button_icons\prerender.py") (Join-Path $mb "glyphs") (Join-Path $tb "glyphs")
    $rc = $LASTEXITCODE
    $env:PYTHONPATH = $oldPP
    if ($rc) { throw "glyphs not pre-rendered (needs a Python with cairosvg or resvg_py)" }

    # texkeys.py's XXH64 helper, prebuilt (the player needs no compiler)
    $llvmDir = if ($LlvmBin) { $LlvmBin } else { Split-Path $strip -Parent }
    $clang = Join-Path $llvmDir "clang.exe"
    $cache = Get-Content -LiteralPath (Join-Path $BuildDir "CMakeCache.txt")
    $xxh = @(@($cache | Select-String '^FETCHCONTENT_SOURCE_DIR_XXHASH:PATH=(.+)$' | ForEach-Object { $_.Matches[0].Groups[1].Value }) +
        @(Get-ChildItem -LiteralPath (Join-Path $BuildDir "_deps") -Recurse -Depth 3 -Filter xxhash.h -ErrorAction SilentlyContinue | ForEach-Object { $_.DirectoryName })) |
        Where-Object { $_ -and (Test-Path -LiteralPath (Join-Path $_ "xxhash.h")) } | Select-Object -First 1
    if (-not $xxh) { throw "no xxhash.h in the dependencies of the build" }
    $tmp = Join-Path $Root "build\release-tmp"
    New-Item -ItemType Directory -Force -Path $tmp | Out-Null
    [IO.File]::WriteAllText("$tmp\xxh64.c", "#define XXH_INLINE_ALL`n#include `"xxhash.h`"`n" +
        "__declspec(dllexport) unsigned long long fe10_xxh64(const void* p, unsigned long n) { return XXH64(p, n, 0); }`n")
    & $clang -O2 -shared -s -I $xxh -o (Join-Path $tm "xxh64.dll") "$tmp\xxh64.c"
    if ($LASTEXITCODE) { throw "xxh64.dll failed" }
    # the C functions of lz10.py and mathfast.py, prebuilt
    & $clang -O2 -shared -s -ffp-contract=off -o (Join-Path $tf "fast.dll") (Join-Path $Root "tools\formats\lz10_fast.c")
    if ($LASTEXITCODE) { throw "fast.dll failed" }
    & $pyb -B -I -c "import sys; sys.path.insert(0, sys.argv[1]); import lz10, mathfast; assert lz10.fast_lib() and mathfast.F" $tf
    if ($LASTEXITCODE) { throw "fast.dll does not work" }
    Remove-Item -LiteralPath $tmp -Recurse -Force

    # the small ffmpeg for the Blu-ray movies (hd_movies.py)
    New-Item -ItemType Directory -Force -Path (Join-Path $mb "ffmpeg") | Out-Null
    foreach ($n in "ffmpeg.exe", "LICENSE.txt") { Copy-Item -LiteralPath (Join-Path $Ffmpeg $n) -Destination (Join-Path $mb "ffmpeg") }
    & (Join-Path $mb "ffmpeg\ffmpeg.exe") -hide_banner -version | Out-Null
    if ($LASTEXITCODE) { throw "ffmpeg.exe does not run" }

    # vector fonts for the sharp font (outside macOS the package ships them)
    Expand-To (Get-Pinned latin) (Join-Path $DlDir "pagella")
    Copy-Item -LiteralPath (Join-Path $DlDir "pagella\qpl2_501otf\texgyrepagella-regular.otf") -Destination (Join-Path $mb "fonts\latin.otf")
    foreach ($n in "latinLicense", "jp", "jpLicense") { Copy-Item -LiteralPath (Get-Pinned $n) -Destination (Join-Path $mb "fonts") }
    Set-Content -LiteralPath (Join-Path $mb "fonts\README.txt") -Encoding ASCII -Value (@'
Fonts for the "Sharp font" mod the game builds from your disc:
  latin.otf  TeX Gyre Pagella Regular 2.501 (GUST e-foundry), GUST Font License: latin-LICENSE.txt
  jp.otf     Noto Sans JP Regular (Noto CJK Sans 2.004, Adobe/Google), SIL Open Font License 1.1: jp-LICENSE.txt
'@ -replace "`r?`n", "`r`n")
    # bytecode written by any Python run above holds this machine's folders: the player's Python writes its own
    Get-ChildItem -LiteralPath $mb -Recurse -Directory -Filter __pycache__ | Remove-Item -Recurse -Force
    # (-Filter, not -Include: Windows PowerShell ignores -Include with -LiteralPath and removes every file)
    Get-ChildItem -LiteralPath $mb -Recurse -File -Filter *.pyc | Remove-Item -Force
    if (-not (Test-Path -LiteralPath $pyb)) { throw "the bundled Python is gone after the cleanup" }

    $readme = @'
Radiant Dawn (native PC port, Windows x64)
==========================================

This folder does NOT contain the game. You need your own copy of Fire Emblem: Radiant Dawn
(Wii, USA, RFEE01, revision 1) as a disc image (.wbfs, .iso, .rvz, ...) or an extracted disc
folder. The game's data is read from it; this package holds none of it.

How to start
  1. Run fe10_host.exe. Windows may warn about an unknown publisher (the program is not
     signed): More info > Run anyway.
  2. On the first start one window asks for everything:
     - your disc image, which is read where it is
     - Generate HD Pack: battle models on the map (your units in full battle detail), plus
       sharp fonts, button icons and other improved 3D models
     - a mod folder (optional): put your HD texture pack (Dolphin format) or your Blu-ray
       "Fire Emblem HD Movie Collection" into it (ISO, BDMV folder, M2TS, MKV, MP4 or a ZIP
       of the disc, without copy protection)
     Press Start, the rest runs by itself. The mod menu (F1) has "Generate HD Pack" and "Set Mod Folder"
     for later.
  Later starts go straight to the game.

The game starts in fullscreen. F11 (or Alt+Return) switches between fullscreen and a window.

Where things are
  Save files: %APPDATA%\Radiant Dawn\nand (backups in save_backups beside it). They stay when
  you delete or update the game.
  Everything else (settings, controls, mods, logs): the folder "Radiant Dawn
  Data" next to fe10_host.exe. Updates from the mod menu (F1, Updates) keep it. When you update
  by hand, put it next to the new fe10_host.exe, or the game asks for your disc and offers to make the HD pack again. Where the game cannot write
  there (or the folder is missing) it uses %APPDATA%\Radiant Dawn for this too.

License: see LICENSE (CC0 1.0). The game itself belongs to its owners and is not included.
'@
    Set-Content -LiteralPath (Join-Path $OutDir "README.txt") -Value ($readme -replace "`r?`n", "`r`n") -Encoding ASCII

    # portable by default (host_main.cpp winDefaultDirs): settings, mods and the game files stay in
    # this folder next to the game; the saves always go to %APPDATA%\Radiant Dawn\nand
    New-Item -ItemType Directory -Force -Path (Join-Path $OutDir "Radiant Dawn Data") | Out-Null
    # --- checks: no bytes of the game, no folders of this machine --------------------------------
    $leaf = [regex]::Escape((Split-Path $OutDir -Leaf))
    & $Python -I (Join-Path $Root "tools\port\check_release.py") --dol (Join-Path $Root "orig\RFEE01\sys\main.dol") `
        --third-party "[\\/]$leaf[\\/][^\\/]+\.dll$" --third-party "[\\/]modbuilder[\\/]python[\\/]" --third-party "[\\/]modbuilder[\\/]ffmpeg[\\/]ffmpeg\.exe$" --third-party "[\\/]$leaf[\\/]dtk\.exe$" $OutDir
    if ($LASTEXITCODE) { throw "check_release.py found game data in ${OutDir}: not packaged" }
    $dep = @($cache | Select-String '^FETCHCONTENT_SOURCE_DIR_[A-Z_]*:PATH=(.+)$' | ForEach-Object { $_.Matches[0].Groups[1].Value } | Where-Object { $_ })
    & $Python -I (Join-Path $Root "tools\port\check_paths.py") $OutDir $Root $env:USERPROFILE $llvmDir @dep
    if ($LASTEXITCODE) { throw "paths of this machine in ${OutDir}: not packaged" }
    $z = Join-Path (Split-Path $OutDir -Parent) "ferd-windows-x86_64.zip"
    if (Test-Path -LiteralPath $z) { Remove-Item -LiteralPath $z -Force }
    & $tar -a -c -f $z -C (Split-Path $OutDir -Parent) (Split-Path $OutDir -Leaf)
    if ($LASTEXITCODE) { throw "writing the zip failed" }
    Write-Host ("zip: {0} ({1:N1} MB)`nSHA-256: {2}" -f $z, ((Get-Item -LiteralPath $z).Length / 1MB), (Get-FileHash -LiteralPath $z -Algorithm SHA256).Hash.ToLower())
}

Write-Host "Staged $OutDir"
Get-ChildItem -LiteralPath $OutDir | ForEach-Object { "{0,-24} {1,12:N0}" -f $_.Name, $(if ($_.PSIsContainer) { 0 } else { $_.Length }) }
