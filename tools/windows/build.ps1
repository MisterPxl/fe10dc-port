#Requires -Version 5.1
<#
.SYNOPSIS
One-step Windows x64 build of the native Fire Emblem: Radiant Dawn PC port.

.EXAMPLE
.\tools\windows\build.ps1 -Disc C:\path\to\RFEE01 -LlvmBin C:\llvm-mingw\bin

.DESCRIPTION
Steps (each skipped when already present):
  1. Verify orig\RFEE01\sys\main.dol (US Rev 1 SHA-1: d1b8deabfec5a96bf38945665ffe203867612c1c).
  2. Split main.dol with dtk (build\RFEE01\asm).
  3. Checkout Aurora at the pinned commit and apply port\aurora-patches\*.patch.
  4. Generate build\port-host\sources.cmake (with Win64 F/I ABI shims via win64_abi.py).
  5. Configure and build build\port-gfx\fe10_host.exe with LLVM-MinGW (Clang + lld + Ninja).
  6. Copy runtime DLLs (webgpu_dawn, dxcompiler, dxil, SDL3, libpng16, libzlib1, libc++, libunwind)
     into the output directory alongside fe10_host.exe.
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
$DolSha1 = "D1B8DEABFEC5A96BF38945665FFE203867612C1C"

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
    $ActualSha1 = (Get-FileHash -Algorithm SHA1 $DolPath).Hash
    if ($ActualSha1 -ne $DolSha1) {
        throw "orig\RFEE01\sys\main.dol SHA-1 mismatch ($ActualSha1 != $DolSha1). US Rev 1 (RFEE01) is required."
    }
    Write-Host "== 1. game files: orig\RFEE01 (main.dol = US Rev 1)"

    # --- 2. DOL split ---
    $AsmDir = Join-Path $Root "build\RFEE01\asm"
    if (-not (Test-Path $AsmDir)) {
        if (-not $Dtk) { $Dtk = Join-Path $Root "build\tools\dtk.exe" }
        if (-not (Test-Path $Dtk)) { throw "dtk.exe not found at $Dtk; pass -Dtk <path>" }
        Write-Host "== 2. splitting main.dol with dtk"
        Invoke-Native { & $Dtk dol split (Join-Path $Root "config\RFEE01\config.yml") (Join-Path $Root "build\RFEE01") }
        if ($LASTEXITCODE -ne 0) { throw "dtk dol split failed ($LASTEXITCODE)" }
    } else {
        Write-Host "== 2. build\RFEE01\asm already present"
    }

    # --- 3. Aurora checkout + patches ---
    $AuroraDir = Join-Path $Root "deps\aurora"
    # Written only after every patch applied, so an interrupted step 3 is redone on the next run.
    $AuroraMarker = Join-Path $AuroraDir ".fe10-patched"
    if (-not (Test-Path $AuroraMarker)) {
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
            Set-Content -Path $AuroraMarker -Value $AuroraCommit -Encoding ascii
        } finally {
            $ErrorActionPreference = $PrevEap
        }
    } else {
        Write-Host "== 3. deps\aurora already present"
    }

    # --- 4. Game source list + Win64 F/I ABI shims ---
    $SourcesFile = Join-Path $Root "build\port-host\sources.cmake"
    New-Item -ItemType Directory -Force -Path (Split-Path -Parent $SourcesFile) | Out-Null
    Write-Host "== 4. generating sources.cmake (tools\port\host_sources.py)"
    $Python = Resolve-Python $Python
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
    Invoke-Native { & $Ninja -C $BuildDir -j $Jobs fe10_host }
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
