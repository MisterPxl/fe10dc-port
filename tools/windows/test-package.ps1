<#
.SYNOPSIS
Runs the Windows package for a manual launcher test with a fresh profile.

.EXAMPLE
.\tools\windows\test-package.ps1

.EXAMPLE
.\tools\windows\test-package.ps1 -Build -Disc 'D:\Wii\Radiant Dawn.iso' -LlvmBin 'C:\llvm-mingw\bin' -DtkExe 'C:\tools\dtk.exe'

.PARAMETER PackageDir
Package folder, relative to the repository or absolute. Defaults to dist\Radiant Dawn.

.PARAMETER Build
Build and package the current checkout before launching it. Uses the existing toolchain.

.PARAMETER Disc
Local RFEE01 image or extracted folder for the build. Select the disc again in the
launcher to exercise the first-start flow.

.PARAMETER LlvmBin
Directory containing LLVM-MinGW. With -Build, defaults to discovery via PATH.

.PARAMETER DtkExe
Disc tool used and bundled by -Build. Defaults to build\tools\dtk.exe.

.PARAMETER PipelineCache
With -Build, a pipeline_cache.db captured on this machine to bundle as the shader seed.
#>
[CmdletBinding()]
param(
    [string]$PackageDir = "dist\Radiant Dawn",
    [switch]$Build,
    [string]$Disc = "",
    [string]$LlvmBin = "",
    [string]$DtkExe = "",
    [string]$PipelineCache = ""
)

$ErrorActionPreference = "Stop"
if (-not $env:SystemRoot) {
    throw "Run this script in PowerShell on Windows."
}

$repoDir = (Resolve-Path -LiteralPath (Join-Path $PSScriptRoot "..\..")).Path
if (-not [System.IO.Path]::IsPathRooted($PackageDir)) {
    $PackageDir = Join-Path $repoDir $PackageDir
}

if ($Build) {
    if ($Disc) { $Disc = (Resolve-Path -LiteralPath $Disc).Path }
    if ($PipelineCache) { $PipelineCache = (Resolve-Path -LiteralPath $PipelineCache).Path }
    if ($LlvmBin) { $LlvmBin = (Resolve-Path -LiteralPath $LlvmBin).Path }
    if ($DtkExe) {
        $DtkExe = (Resolve-Path -LiteralPath $DtkExe).Path
    } else {
        $DtkExe = Join-Path $repoDir "build\tools\dtk.exe"
    }
    & (Join-Path $PSScriptRoot "build.ps1") -Disc $Disc -LlvmBin $LlvmBin -Dtk $DtkExe
    & (Join-Path $PSScriptRoot "package.ps1") -OutDir $PackageDir -LlvmBin $LlvmBin -DtkExe $DtkExe -PipelineCache $PipelineCache
}

$launcherExe = Join-Path $PackageDir "fe10_host.exe"
$discTool = Join-Path $PackageDir "dtk.exe"
if (-not (Test-Path -LiteralPath $launcherExe -PathType Leaf) -or
    -not (Test-Path -LiteralPath $discTool -PathType Leaf)) {
    throw "Package incomplete at '$PackageDir'. Build it with -Build or pass an existing package via -PackageDir."
}
$PackageDir = (Resolve-Path -LiteralPath $PackageDir).Path

$profileDir = Join-Path ([System.IO.Path]::GetTempPath()) ("fe10-qa-" + [guid]::NewGuid().ToString("N"))
$nandDir = Join-Path $profileDir "nand"
[System.IO.Directory]::CreateDirectory($nandDir) | Out-Null

$startInfo = New-Object System.Diagnostics.ProcessStartInfo
$startInfo.FileName = Join-Path $PackageDir "fe10_host.exe"
$startInfo.WorkingDirectory = $PackageDir
$startInfo.UseShellExecute = $false
foreach ($name in @($startInfo.EnvironmentVariables.Keys)) {
    if ($name -like "FE10_*") { $startInfo.EnvironmentVariables.Remove($name) }
}
$startInfo.EnvironmentVariables["FE10_USER_DIR"] = $profileDir
$startInfo.EnvironmentVariables["FE10_NAND_DIR"] = $nandDir
$startInfo.EnvironmentVariables["PATH"] = "$(Join-Path $env:SystemRoot 'System32');$env:SystemRoot"

Write-Host "Package      $PackageDir"
Write-Host "Test profile $profileDir"
Write-Host "Game log     $(Join-Path $profileDir 'last_run.log')"
Write-Host "Reports      $(Join-Path $profileDir 'crash_reports')"
Write-Host @'

1. Open Set up game, cancel the picker once, then choose your US RFEE01 Rev 0 or 1 image.
2. Wait for verification and check that Play becomes available.
3. In Settings > Tools > Controllers, check Port 1 and remap a button if a pad is connected.
4. Select Play, check input at the title screen, use F11, then minimize and restore the game.
5. Press F1 and select Return to launcher, then End session and return.
6. Confirm the disc is still selected, relaunch once, then quit.

See docs\port\RELEASE_CHECKS.md for the full interactive checklist and result fields.

'@

$launcherProcess = [System.Diagnostics.Process]::Start($startInfo)
try {
    $launcherProcess.WaitForExit()
    $launcherExitCode = $launcherProcess.ExitCode
} finally {
    $launcherProcess.Dispose()
}
if ($launcherExitCode -ne 0) {
    throw "The launcher exited with code $launcherExitCode. Check '$profileDir'."
}
Write-Host "The launcher exited normally. The test profile is preserved at '$profileDir'."
