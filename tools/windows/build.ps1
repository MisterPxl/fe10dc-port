#Requires -Version 5.1
<#
.SYNOPSIS
One-step Windows x64 build of the native Fire Emblem: Radiant Dawn PC port.

.EXAMPLE
.\tools\windows\build.ps1 -Disc C:\path\to\RFEE01 -LlvmBin C:\llvm-mingw\bin

.EXAMPLE
.\tools\windows\build.ps1 -Editor

.DESCRIPTION
Steps (each skipped when already present):
  1. Verify orig\RFEE01\sys\main.dol (US Rev 0 or 1).
  2. Split main.dol with dtk (revision-specific assembly).
  3. Checkout Aurora at the pinned commit and apply port\aurora-patches\*.patch.
  4. Generate build\port-host\sources.cmake (with Win64 F/I ABI shims via win64_abi.py).
  5. Configure and build build\port-gfx\fe10_host.exe with LLVM-MinGW (Clang + lld + Ninja).
  6. Copy runtime DLLs (webgpu_dawn, dxcompiler, dxil, SDL3, libpng16, libzlib1, libc++, libunwind)
     into the output directory alongside fe10_host.exe.
With -Editor, step 5 also builds Campaign Studio (fe10_editor.exe, same directory) and its
engine test (docs\port\EDITOR.md).
#>
param(
    [string]$Disc = "",
    [string]$LlvmBin = "",
    [string]$Cmake = "cmake",
    [string]$Ninja = "ninja",
    [string]$Python = "python",
    [string]$Dtk = "",
    [string]$AuroraRepo = "https://github.com/encounter/aurora.git",
    [string]$AuroraFetchContentDir = "",
    [string]$OutDir = "",
    [switch]$Editor,
    [int]$Jobs = [Environment]::ProcessorCount
)

$ErrorActionPreference = "Stop"

# Runs a native program. Windows PowerShell 5.1 turns every stderr line of a native program into an
# error record when the output is redirected (`*>&1 | Out-File`), and "Stop" makes the first one (e.g. a
# CMake deprecation warning) abort the build. Native steps are judged by their exit code instead.
function Invoke-Native([scriptblock]$Block) {
    $prev = $ErrorActionPreference
    $ErrorActionPreference = "Continue"
    try { & $Block } finally { $ErrorActionPreference = $prev }
}

# The real Python interpreter for a name or path. On a fresh Windows, `python` on PATH is often the
# Microsoft Store placeholder (WindowsApps\python.exe), which only opens the Store; it prints nothing and
# fails, so ask each candidate for sys.executable; only the default name falls back to the `py` launcher.
function Resolve-Python([string]$Name) {
    foreach ($cand in @(@($Name) + @(if ($Name -eq "python") { "py" }))) {
        $pre = @(if ($cand -eq "py") { "-3" })
        if (-not (Get-Command $cand -ErrorAction SilentlyContinue)) { continue }
        $exe = Invoke-Native { & $cand @pre -c "import sys; print(sys.executable)" 2>$null }
        if ($LASTEXITCODE -eq 0 -and $exe -and (Test-Path ([string]$exe).Trim())) { return ([string]$exe).Trim() }
    }
    throw "No working Python 3 found ('$Name'). Install Python 3 from python.org (the Microsoft Store placeholder in WindowsApps is not Python) or pass -Python <path to python.exe>."
}
$AuroraCommit = "f77492f74b0a81895511220bafa6bdc7e8bb9734"

$Root = (Resolve-Path (Join-Path $PSScriptRoot "..\..")).Path
Push-Location $Root
try {
    if ($LlvmBin) {
        $env:PATH = "$LlvmBin;$env:PATH"
    }
    $Clang = if ($LlvmBin) { Join-Path $LlvmBin "clang.exe" } else { (Get-Command clang.exe).Source }
    $ClangXX = if ($LlvmBin) { Join-Path $LlvmBin "clang++.exe" } else { (Get-Command clang++.exe).Source }
    if (-not $LlvmBin) { $LlvmBin = Split-Path -Parent $Clang }

    # --- 1. Game files ---
    $DolPath = Join-Path $Root "orig\RFEE01\sys\main.dol"
    if (-not (Test-Path $DolPath)) {
        if (-not $Disc) {
            throw "orig\RFEE01\sys\main.dol not found. Pass -Disc <path to extracted RFEE01 folder or ISO>."
        }
        if (Test-Path (Join-Path $Disc "sys\main.dol")) {
            New-Item -ItemType Directory -Force -Path (Join-Path $Root "orig") | Out-Null
            New-Item -ItemType Junction -Path (Join-Path $Root "orig\RFEE01") -Target (Resolve-Path $Disc).Path | Out-Null
        } else {
            if (-not $Dtk) { $Dtk = Join-Path $Root "build\tools\dtk.exe" }
            if (-not (Test-Path $Dtk)) { throw "dtk.exe not found; pass -Dtk <path to dtk.exe> to extract a disc image." }
            Invoke-Native { & $Dtk disc extract -q $Disc (Join-Path $Root "orig\RFEE01") }
            if ($LASTEXITCODE -ne 0) { throw "dtk disc extract failed ($LASTEXITCODE)" }
        }
    }
    # --- 2. Verify and split the native build's DOL ---
    if (-not $Dtk) { $Dtk = Join-Path $Root "build\tools\dtk.exe" }
    Invoke-Native { & $Python -I (Join-Path $Root "tools\port\rfee01.py") --dtk $Dtk }
    if ($LASTEXITCODE -ne 0) { throw "Disc verification or DOL split failed ($LASTEXITCODE)" }

    # --- 3. Aurora checkout + patches ---
    $AuroraDir = Join-Path $Root "deps\aurora"
    function Test-AuroraPatched {
        if ($env:FE10_AURORA_UNCHECKED) { return $true }   # your own Aurora
        if (-not (Test-Path (Join-Path $AuroraDir ".git"))) { return $false }
        $head = Invoke-Native { git -C $AuroraDir rev-parse HEAD 2>$null }
        if ("$head".Trim() -ne $AuroraCommit) { return $false }
        $ok = $true
        foreach ($p in (Get-ChildItem (Join-Path $Root "port\aurora-patches\*.patch") | Sort-Object Name)) {
            Invoke-Native { git -C $AuroraDir apply -R --check $p.FullName 2>$null } | Out-Null
            if ($LASTEXITCODE -ne 0) { Write-Host "   $($p.Name) is not applied"; $ok = $false }
        }
        return $ok
    }
    # Checked on every build (like tools/port/check_aurora.sh): an existing checkout lacks patches that
    # are newer than it. If anything is missing, Aurora is reset and gets all patches again.
    if (-not (Test-AuroraPatched)) {
        Write-Host "== 3. preparing Aurora ($AuroraCommit)"
        New-Item -ItemType Directory -Force -Path (Join-Path $Root "deps") | Out-Null
        # git writes progress to stderr; with $ErrorActionPreference = "Stop", Windows PowerShell 5.1
        # turns that into a terminating error when output is redirected. Check exit codes instead.
        $PrevEap = $ErrorActionPreference
        $ErrorActionPreference = "Continue"
        try {
            if (-not (Test-Path (Join-Path $AuroraDir ".git"))) {
                git clone --quiet $AuroraRepo $AuroraDir
                if ($LASTEXITCODE -ne 0) { throw "git clone Aurora failed" }
            }
            # Reset any partially applied patches before applying the series again.
            git -C $AuroraDir checkout --quiet --force $AuroraCommit
            if ($LASTEXITCODE -ne 0) { throw "git checkout $AuroraCommit failed" }
            git -C $AuroraDir clean --quiet -fd
            if ($LASTEXITCODE -ne 0) { throw "git clean in deps\aurora failed" }
            foreach ($p in (Get-ChildItem (Join-Path $Root "port\aurora-patches\*.patch") | Sort-Object Name)) {
                Write-Host "   applying $($p.Name)"
                git -C $AuroraDir apply $p.FullName
                if ($LASTEXITCODE -ne 0) { throw "Failed to apply $($p.Name)" }
            }
        } finally {
            $ErrorActionPreference = $PrevEap
        }
        if (-not (Test-AuroraPatched)) { throw "deps\aurora does not have all of port\aurora-patches" }
    } else {
        Write-Host "== 3. deps\aurora has all patches"
    }

    # --- 4. Game source list + Win64 F/I ABI shims ---
    $SourcesFile = Join-Path $Root "build\port-host\sources.cmake"
    New-Item -ItemType Directory -Force -Path (Split-Path -Parent $SourcesFile) | Out-Null
    Write-Host "== 4. generating sources.cmake (tools\port\host_sources.py)"
    $Python = Resolve-Python $Python
    if (-not (Test-Path (Join-Path $Root "build\tools\nod\nod.dll"))) {
        Invoke-Native { & $Python -I (Join-Path $Root "tools\port\fetch_nod.py") }   # reads disc images
        if ($LASTEXITCODE -ne 0) { throw "fetch_nod.py failed ($LASTEXITCODE)" }
    }
    Invoke-Native { & $Python (Join-Path $Root "tools\port\host_sources.py") --clang $Clang --out $SourcesFile -j $Jobs }
    if ($LASTEXITCODE -ne 0) { throw "host_sources.py failed ($LASTEXITCODE)" }

    # --- 5. Configure + build fe10_host.exe ---
    $BuildDir = Join-Path $Root "build\port-gfx"
    $CmakeArgs = @(
        "-S", (Join-Path $Root "port"),
        "-B", $BuildDir,
        "-G", "Ninja",
        "-DCMAKE_MAKE_PROGRAM=$Ninja",
        "-DCMAKE_C_COMPILER=$Clang",
        "-DCMAKE_CXX_COMPILER=$ClangXX",
        "-DPython3_EXECUTABLE=$Python",
        "-DFE10_HOST=ON",
        "-DFE10_HOST_SOURCES_FILE=$($SourcesFile -replace '\\','/')",
        "-DFE10_AURORA_DIR=$($AuroraDir -replace '\\','/')"
    )
    if ($AuroraFetchContentDir) {
        $CmakeArgs += "-DFE10_AURORA_FETCHCONTENT_DIR=$($AuroraFetchContentDir -replace '\\','/')"
    }
    Write-Host "== 5. configuring and building fe10_host.exe"
    Invoke-Native { & $Cmake @CmakeArgs }
    if ($LASTEXITCODE -ne 0) { throw "CMake configure failed ($LASTEXITCODE)" }
    $Targets = @("fe10_host")
    if ($Editor) { $Targets += "fe10_editor", "fe10_editor_engine_tests" }
    Invoke-Native { & $Ninja -C $BuildDir -j $Jobs @Targets }
    if ($LASTEXITCODE -ne 0) { throw "Ninja build failed ($LASTEXITCODE)" }

    # --- 6. Stage runtime DLLs ---
    $DepsDir = if ($AuroraFetchContentDir) { $AuroraFetchContentDir } else { Join-Path $BuildDir "_deps" }
    $StageDir = if ($OutDir) { $OutDir } else { $BuildDir }
    New-Item -ItemType Directory -Force -Path $StageDir | Out-Null
    if ($StageDir -ne $BuildDir) {
        Copy-Item (Join-Path $BuildDir "fe10_host.exe") $StageDir -Force
    }
    $DllCandidates = @(
        (Join-Path $DepsDir "dawn_prebuilt-src\bin\webgpu_dawn.dll"),
        (Join-Path $DepsDir "dawn_prebuilt-src\bin\dxcompiler.dll"),
        (Join-Path $DepsDir "dawn_prebuilt-src\bin\dxil.dll"),
        (Join-Path $DepsDir "sdl3_prebuilt-src\bin\SDL3.dll"),
        (Join-Path $DepsDir "png-build\libpng16.dll"),
        (Join-Path $DepsDir "zlib-build\libzlib1.dll"),
        (Join-Path $BuildDir "aurora\extern\libpng16.dll"),
        (Join-Path $BuildDir "aurora\extern\libzlib1.dll"),
        (Join-Path $LlvmBin "libc++.dll"),
        (Join-Path $LlvmBin "libunwind.dll")
    )
    foreach ($d in $DllCandidates) {
        if (Test-Path $d) {
            Copy-Item $d $StageDir -Force
        }
    }
    Write-Host "== Done: $(Join-Path $StageDir 'fe10_host.exe')"
    Write-Host "Optional enhancement mods (sharp font, button icons, battle models, round props):"
    Write-Host "  .\tools\windows\make_mods.ps1"
} finally {
    Pop-Location
}
