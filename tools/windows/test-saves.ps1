<#
.SYNOPSIS
Starts the game on a scratch profile that holds a prepared test save, so a manual test needs no setup.

.EXAMPLE
.\tools\windows\test-saves.ps1 -Kit Torch

.PARAMETER Kit
Torch: chapter 3-P (a fog map). Save slot 2 is the base camp before the map; Micaiah carries a
Torch and an Unlock staff. In game: Load Game, slot 2, go to the map, open Micaiah's menu, Torch.

Unlock: chapter 1-3 (chapter id 4), turn 1, a suspended game. In game: Resume Chapter. Laura stands
next to the door at 18,12 (north of it) and carries an Unlock staff. Open her menu, Staff, Unlock, pick the door,
before ending the turn (an enemy fighter is next to her).

.PARAMETER Exe
Game executable. Defaults to build\port-gfx\fe10_host.exe.

.PARAMETER Files
Extracted disc files. Defaults to orig\RFEE01\files.

.PARAMETER Dolphin
Open Dolphin instead of the port, on the same save (original game, to compare by eye). Needs -DolphinExe
and -Iso (or the DOLPHIN_EXE and FE10_ISO variables; Rev 1 image). It runs in its own user folder
build\testsaves\dolphin\<Kit>, with your Dolphin Config folder copied in (controls, graphics); your
Dolphin profile and saves are not touched.

.PARAMETER Reset
Copy the kit save over the scratch profile again (otherwise saves made during a test are kept).

The Torch kit save is built from build\oracle\case\<case>\FE10_US.dat (local, from the oracle work) the
first time; the Unlock one is made by hand (docs\port\MANUAL_TESTS.md). Your own saves in %APPDATA%\Radiant Dawn are not touched: the game runs with its own
profile, NAND and an empty mods folder under build\testsaves\run\<Kit>.
#>
[CmdletBinding()]
param(
    [ValidateSet("Torch", "Unlock")][string]$Kit = "Torch",
    [string]$Exe = "build\port-gfx\fe10_host.exe",
    [string]$Files = "orig\RFEE01\files",
    [switch]$Reset,
    [switch]$Dolphin,
    [string]$DolphinExe = $env:DOLPHIN_EXE,
    [string]$Iso = $env:FE10_ISO
)
$ErrorActionPreference = "Stop"
$Root = (Resolve-Path (Join-Path $PSScriptRoot "..\..")).Path
function In-Root([string]$p) { if ([System.IO.Path]::IsPathRooted($p)) { $p } else { Join-Path $Root $p } }
$Exe = In-Root $Exe; $Files = In-Root $Files

$kits = @{ Torch = @{ Case = "staff17" }; Unlock = @{ Case = $null } }
$case = $kits[$Kit].Case
$kitDir = Join-Path $Root "build\testsaves\kits\$Kit"
$kitDat = Join-Path $kitDir "FE10_US.dat"
if (-not (Test-Path $kitDat) -and -not $case) {
    throw "No kit save $kitDat. It is not built from an oracle case: make it as described in docs\port\MANUAL_TESTS.md (Unlock)."
}
if (-not (Test-Path $kitDat)) {
    $src = Join-Path $Root "build\oracle\case\$case\FE10_US.dat"
    if (-not (Test-Path $src)) { throw "No kit save and no source $src" }
    New-Item -ItemType Directory -Force $kitDir | Out-Null
    Copy-Item $src $kitDat
}
if (-not (Test-Path $Exe)) { throw "Build first: $Exe not found." }
if (-not (Test-Path (Join-Path $Files "..\sys\main.dol"))) { Write-Warning "No sys\main.dol next to $Files; the game may not start." }

if ($Dolphin) {
    if (-not $DolphinExe -or -not (Test-Path $DolphinExe)) { throw "Give -DolphinExe (or set DOLPHIN_EXE)." }
    if (-not $Iso -or -not (Test-Path $Iso)) { throw "Give -Iso (or set FE10_ISO)." }
    $du = Join-Path $Root "build\testsaves\dolphin\$Kit\user"
    $dd = Join-Path $du "Wii\title\00010000\52464545\data"
    New-Item -ItemType Directory -Force $dd | Out-Null
    $cfg = Join-Path $env:USERPROFILE "Documents\Dolphin Emulator\Config"
    if ((Test-Path $cfg) -and -not (Test-Path (Join-Path $du "Config"))) { Copy-Item $cfg (Join-Path $du "Config") -Recurse }
    if ($Reset -or -not (Test-Path (Join-Path $dd "FE10_US.dat"))) {
        Copy-Item $kitDat (Join-Path $dd "FE10_US.dat") -Force
        $ban = Join-Path $kitDir "banner.bin"
        if (Test-Path $ban) { Copy-Item $ban $dd -Force }
    }
    Write-Host "Dolphin profile: $du"
    & $DolphinExe -u $du -e $Iso
    return
}
$run = Join-Path $Root "build\testsaves\run\$Kit"
$nandData = Join-Path $run "nand\title\00010000\52464545\data"
$nandDat = Join-Path $nandData "FE10_US.dat"
New-Item -ItemType Directory -Force $nandData, (Join-Path $run "user"), (Join-Path $run "mods") | Out-Null
if ($Reset -or -not (Test-Path $nandDat)) { Copy-Item $kitDat $nandDat -Force; Write-Host "Kit save copied." }

$env:FE10_USER_DIR = Join-Path $run "user"
$env:FE10_NAND_DIR = Join-Path $run "nand"
$env:FE10_MODS_DIR = Join-Path $run "mods"
Write-Host "Profile: $run"
Write-Host "Launching. Close the window when done; the log is in $run\user\last_run.log"
& $Exe $Files
