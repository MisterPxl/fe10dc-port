<#
Stages a self-contained Windows x64 distribution folder from an existing build.

.\tools\windows\package.ps1
.\tools\windows\package.ps1 -BuildDir build\port-gfx -OutDir "dist\Radiant Dawn"

The folder holds fe10_host.exe, its DLLs, dtk.exe (used on first start to extract the user's own
disc image), LICENSE and README.txt. It never contains game data.

.PARAMETER BuildDir     build folder with fe10_host.exe (default build\port-gfx)
.PARAMETER OutDir       output folder (default dist\Radiant Dawn); files are copied over it
.PARAMETER DtkExe       dtk.exe to bundle (default build\tools\dtk.exe)
.PARAMETER PipelineCache  optional local Aurora pipeline_cache.db to seed a cold start
.PARAMETER NoVcRuntime  do not copy the app-local VC++ runtime DLLs (vcruntime140, msvcp140, ...) from System32
.PARAMETER LlvmBin      folder with llvm-strip.exe (default: PATH). The packaged exe has no debug info: it is 12 MB
                        instead of 55 and does not carry the build paths of this machine
.PARAMETER IncludeMods  also copy build\mods-out\* to mods-optional\. Those mods are generated from the
                        user's own game files and must not be shared; leave this off for anything you distribute.
#>
param(
    [string]$BuildDir = "build\port-gfx",
    [string]$OutDir = "dist\Radiant Dawn",
    [string]$DtkExe = "build\tools\dtk.exe",
    [string]$PipelineCache = "",
    [string]$LlvmBin = "",
    [switch]$IncludeMods,
    [switch]$NoVcRuntime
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

$exe = Join-Path $BuildDir "fe10_host.exe"
if (-not (Test-Path -LiteralPath $exe)) { throw "fe10_host.exe not found in $BuildDir (build it first with tools\windows\build.ps1)" }
if (-not (Test-Path -LiteralPath $DtkExe)) { throw "dtk.exe not found at $DtkExe (build it first with tools\windows\build.ps1)" }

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
Copy-Item -LiteralPath (Join-Path $Root "LICENSE") -Destination $OutDir -Force
Copy-Item -LiteralPath (Join-Path $Root "port/ui/RmlUi-LICENSE.txt") -Destination $OutDir -Force

$readme = @'
Radiant Dawn (native PC port, Windows x64)
==========================================

This folder does NOT contain the game. You need your own copy of Fire Emblem: Radiant Dawn
(Wii, USA, region code RFEE01, revision 0 or 1).

How to start
  1. Run fe10_host.exe.
  2. On first start it asks for your disc image (.iso, .wbfs, ...) or an already extracted
     disc folder, and extracts the game files with the bundled dtk.exe. This takes a few minutes
     and needs about 3 GB of free space.
  3. Select Play once the disc is verified. Later starts remember your disc.

User folder (settings, game files, saves, caches, crash reports, mods):
  %APPDATA%\Radiant Dawn
Set the FE10_USER_DIR environment variable to use another folder. The program does not write
next to the exe.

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

Write-Host "Staged $OutDir"
Get-ChildItem -LiteralPath $OutDir | ForEach-Object { "{0,-24} {1,12:N0}" -f $_.Name, $(if ($_.PSIsContainer) { 0 } else { $_.Length }) }
