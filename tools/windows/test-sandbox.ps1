<#
.SYNOPSIS
Opens the packaged game in Windows Sandbox: a clean Windows with no LLVM-MinGW, Python or profile.

.EXAMPLE
powershell -ExecutionPolicy Bypass -File .\tools\windows\test-sandbox.ps1 -Disc 'D:\Wii'

.PARAMETER PackageDir
Package from package.ps1. Defaults to dist\Radiant Dawn. Mapped read-only, copied to the Desktop.

.PARAMETER Disc
Folder that holds your RFEE01 image or extracted files, mapped read-only as C:\Disc in the sandbox.
Choose it in the launcher's Set up game.

Needs the Windows Sandbox feature (Pro or Enterprise), once, from an administrator PowerShell,
then a restart:
  Enable-WindowsOptionalFeature -Online -FeatureName Containers-DisposableClientVM -All
Everything in the sandbox is lost when it closes. Record the result in docs\port\RELEASE_CHECKS.md.
#>
[CmdletBinding()]
param([string]$PackageDir = "dist\Radiant Dawn", [string]$Disc = "")
$ErrorActionPreference = "Stop"
$Root = (Resolve-Path (Join-Path $PSScriptRoot "..\..")).Path
if (-not [System.IO.Path]::IsPathRooted($PackageDir)) { $PackageDir = Join-Path $Root $PackageDir }
if (-not (Test-Path (Join-Path $PackageDir "fe10_host.exe"))) { throw "No fe10_host.exe in $PackageDir. Run tools\windows\package.ps1 first." }
if (-not (Get-Command WindowsSandbox.exe -ErrorAction SilentlyContinue)) {
    throw "Windows Sandbox is not installed. In an administrator PowerShell: Enable-WindowsOptionalFeature -Online -FeatureName Containers-DisposableClientVM -All, then restart."
}
function Esc([string]$s) { [System.Security.SecurityElement]::Escape($s) }
$folders = "<MappedFolder><HostFolder>$(Esc $PackageDir)</HostFolder><SandboxFolder>C:\Pkg</SandboxFolder><ReadOnly>true</ReadOnly></MappedFolder>"
if ($Disc) {
    $Disc = (Resolve-Path $Disc).Path
    $folders += "<MappedFolder><HostFolder>$(Esc $Disc)</HostFolder><SandboxFolder>C:\Disc</SandboxFolder><ReadOnly>true</ReadOnly></MappedFolder>"
}
$logon = "powershell -NoProfile -Command ""Copy-Item C:\Pkg 'C:\Users\WDAGUtilityAccount\Desktop\Radiant Dawn' -Recurse; Start-Process 'C:\Users\WDAGUtilityAccount\Desktop\Radiant Dawn\fe10_host.exe'"""
$wsb = "<Configuration><VGpu>Enable</VGpu><Networking>Disable</Networking><MappedFolders>$folders</MappedFolders><LogonCommand><Command>$(Esc $logon)</Command></LogonCommand></Configuration>"
$out = Join-Path $Root "build\testsandbox.wsb"
New-Item -ItemType Directory -Force (Split-Path $out) | Out-Null
Set-Content -Path $out -Value $wsb -Encoding UTF8
Write-Host "Starting Windows Sandbox with $out"
Start-Process $out
