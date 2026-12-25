#Requires -Version 5.1
<#
.SYNOPSIS
Builds the optional enhancement mods from YOUR game files (Windows counterpart of tools/macos/make_mods.sh).

.EXAMPLE
.\tools\windows\make_mods.ps1 -Files D:\RFEE01\files -Only font,icons

.DESCRIPTION
Mods (all switchable in the game's mod menu, Select+Start or F1):
  sharp-font     game fonts redrawn at 4x from a vector font. Latin font order: -Font,
                 <mods>\fonts\, Palatino Linotype (C:\Windows\Fonts\pala.ttf / palab.ttf), else
                 TeX Gyre Pagella (free Palatino-like font, GUST Font License) downloaded from CTAN
                 (~0.4 MB). Japanese glyphs: Yu Gothic, else Meiryo, else MS Gothic (Windows fonts).
  button-icons   Xbox / PlayStation / Switch glyphs (Kenney "Input Prompts", CC0, in tools/mods/button_icons/kenney).
                 SVGs are rendered with cairosvg when cairo is installed, else with resvg_py (pip).
  refined-props  round barrels, wheels and columns on the maps (pure Python, ~10 minutes)
  battle-models  map animations for "Battle models on the map" (pure Python, about an hour;
                 $env:FE10_MODELS_ONLY = "a,b" limits it to a few models for tests)
The output is game data: it stays in the mods folder and must never be shared or committed.

.PARAMETER Files   the disc's files\ folder (default: settings.ini [game] root of the app, else orig\RFEE01\files)
.PARAMETER Out     mods folder (default %APPDATA%\Radiant Dawn\mods, or $env:FE10_USER_DIR\mods)
.PARAMETER Only    list of: font, icons, props, models (default: all)
.PARAMETER Font    your own latin font (TTF/OTF/TTC, "file.ttc#N" picks a face) instead of Palatino;
                   a second file after a comma is used for the bold variant.
.PARAMETER Python  Python interpreter (default $env:FE10_MODS_PYTHON, else build\venv, created from python/py on PATH)
.PARAMETER VenvOnly  only prepare the Python environment, then exit
#>
param(
    [string]$Files = "",
    [string]$Out = "",
    [string[]]$Only = @("font", "icons", "props", "models"),
    [string]$Font = "",
    [string]$Python = $env:FE10_MODS_PYTHON,
    [switch]$VenvOnly
)

$ErrorActionPreference = "Continue"   # native stderr must not become a terminating error (PS 5.1)
$Root = (Resolve-Path (Join-Path $PSScriptRoot "..\..")).Path
Set-Location $Root
$Only = @($Only | ForEach-Object { $_ -split "," } | ForEach-Object { $_.Trim() } | Where-Object { $_ })
function Want($n) { return $Only -contains $n }
function Fail($m) { Write-Host "error: $m" -ForegroundColor Red; exit 1 }

# Runs the Python interpreter; stdout is discarded unless -Show. Stops the script on a non-zero exit.
function Run-Py {
    param([switch]$Show, [Parameter(ValueFromRemainingArguments = $true)]$PyArgs)
    if ($Show) { & $script:PY @PyArgs } else { & $script:PY @PyArgs | Out-Null }
    if ($LASTEXITCODE -ne 0) { Fail "python failed ($LASTEXITCODE): $($PyArgs -join ' ')" }
}
function Write-Lf($path, $text) {   # UTF-8 without BOM, LF line ends
    [IO.File]::WriteAllText($path, (($text -replace "`r`n", "`n") + "`n"), (New-Object Text.UTF8Encoding($false)))
}

$UserDir = if ($env:FE10_USER_DIR) { $env:FE10_USER_DIR } else { Join-Path $env:APPDATA "Radiant Dawn" }
if (-not $Out) { $Out = Join-Path $UserDir "mods" }

# --- Python environment -------------------------------------------------------------------------
$Need = "import PIL, numpy, xxhash"
$HaveCairo = $false
if (-not $Python) {
    $Python = Join-Path $Root "build\venv\Scripts\python.exe"
    if (-not (Test-Path $Python)) {
        # `python` on a fresh Windows is often the Microsoft Store placeholder (WindowsApps\python.exe),
        # which prints nothing and fails: ask each candidate for sys.executable, then try the py launcher.
        $base = $null
        foreach ($cand in @("python", "py")) {
            $pre = @(if ($cand -eq "py") { "-3" })
            if (-not (Get-Command $cand -ErrorAction SilentlyContinue)) { continue }
            $exe = & $cand @pre -c "import sys; print(sys.executable)" 2>$null
            if ($LASTEXITCODE -eq 0 -and $exe -and (Test-Path ([string]$exe).Trim())) { $base = ([string]$exe).Trim(); break }
        }
        if (-not $base) { Fail "no working Python 3 found: install it from python.org (the Microsoft Store placeholder is not Python) or pass -Python / set `$env:FE10_MODS_PYTHON" }
        Write-Host "== Python venv -> build\venv"
        & $base -m venv (Join-Path $Root "build\venv")
        if ($LASTEXITCODE -ne 0) { Fail "venv creation failed" }
    }
}
$PY = $Python
& $PY -c $Need *> $null
$ok = ($LASTEXITCODE -eq 0)
if ($ok) {
    & $PY -c "import cairosvg" *> $null
    if ($LASTEXITCODE -ne 0) { & $PY -c "import resvg_py" *> $null; $ok = ($LASTEXITCODE -eq 0) }
}
if (-not $ok) {
    Write-Host "== Python packages (pillow numpy xxhash resvg_py)"
    & $PY -m pip install -q --disable-pip-version-check pillow numpy xxhash resvg_py | Out-Null
    if ($LASTEXITCODE -ne 0) { Fail "pip install failed" }
}
if ($VenvOnly) { Write-Host "venv ready: $PY"; exit 0 }
$env:PYTHONIOENCODING = "utf-8"
$env:PYTHONUTF8 = "1"

# --- game files ------------------------------------------------------------------------------------
if (-not $Files) {
    $Files = Join-Path $Root "orig\RFEE01\files"
    $ini = Join-Path $UserDir "settings.ini"
    if (Test-Path $ini) {
        $m = Select-String -Path $ini -Pattern '^\s*root\s*=\s*(.+?)\s*$' | Select-Object -First 1
        if ($m) {
            $r = $m.Matches[0].Groups[1].Value
            if (Test-Path (Join-Path $r "files")) { $Files = Join-Path $r "files" }
        }
    }
}
if (-not ((Test-Path (Join-Path $Files "Fonts")) -and (Test-Path (Join-Path $Files "window")))) {
    Fail "$Files is not Radiant Dawn's files\ folder (-Files)"
}
$Files = (Resolve-Path $Files).Path
New-Item -ItemType Directory -Force -Path $Out | Out-Null
$Out = (Resolve-Path $Out).Path
$Work = Join-Path $Root "build\mods"
New-Item -ItemType Directory -Force -Path $Work | Out-Null
Write-Host "game files: $Files"
Write-Host "mods:       $Out"

function Publish($tmp, $id) {
    $dst = Join-Path $Out $id
    if (Test-Path $dst) { Remove-Item -Recurse -Force $dst }
    Move-Item $tmp $dst
}

# --- sharp font -------------------------------------------------------------------------------------
if (Want "font") {
    $fonts = Join-Path $env:SystemRoot "Fonts"
    $Reg = ""; $Bold = ""
    $userFonts = @()
    if (Test-Path (Join-Path $Out "fonts")) {
        $userFonts = @(Get-ChildItem (Join-Path $Out "fonts") -File | Where-Object { $_.Extension -match '^\.(ttf|otf|ttc)$' })
    }
    $pal = Join-Path $fonts "pala.ttf"; $palb = Join-Path $fonts "palab.ttf"
    if ($env:FE10_PALATINO) { $pal = $env:FE10_PALATINO }
    if ($Font) {
        $parts = $Font -split ",", 2
        $Reg = $parts[0]; if ($parts.Count -gt 1) { $Bold = $parts[1] }
    } elseif ($userFonts.Count -gt 0) {
        $Reg = ($userFonts | Where-Object { $_.Name -notmatch 'bold' } | Select-Object -First 1).FullName
        $Bold = ($userFonts | Where-Object { $_.Name -match 'bold' } | Select-Object -First 1).FullName
        if (-not $Reg) { $Reg = $Bold }
    } elseif (Test-Path $pal) {
        $Reg = $pal; if (Test-Path $palb) { $Bold = $palb }
    } else {
        $g = Join-Path $Work "fonts"
        New-Item -ItemType Directory -Force -Path $g | Out-Null
        foreach ($f in "texgyrepagella-regular.otf", "texgyrepagella-bold.otf") {
            $dst = Join-Path $g $f
            if (-not (Test-Path $dst) -or (Get-Item $dst).Length -eq 0) {
                Write-Host "downloading $f (TeX Gyre Pagella, GUST Font License) from CTAN"
                try {
                    [Net.ServicePointManager]::SecurityProtocol = [Net.SecurityProtocolType]::Tls12
                    Invoke-WebRequest -UseBasicParsing -Uri "https://mirrors.ctan.org/fonts/tex-gyre/opentype/$f" -OutFile $dst
                } catch {
                    if (Test-Path $dst) { Remove-Item $dst -Force }
                    Fail "no Palatino Linotype ($pal) and TeX Gyre Pagella could not be downloaded ($($_.Exception.Message)). Install one of them or pass -Font FILE[,BOLDFILE]."
                }
            }
        }
        $Reg = Join-Path $g "texgyrepagella-regular.otf"; $Bold = Join-Path $g "texgyrepagella-bold.otf"
    }
    if (-not $Reg -or -not (Test-Path ($Reg -replace '#.*$', ''))) { Fail "font '$Reg' not found" }
    if (-not $Bold -or -not (Test-Path ($Bold -replace '#.*$', ''))) { $Bold = $Reg }

    $JP = ""; $JPName = ""
    foreach ($c in @(@("YuGothR.ttc", "Yu Gothic"), @("meiryo.ttc", "Meiryo"), @("msgothic.ttc", "MS Gothic"))) {
        if (Test-Path (Join-Path $fonts $c[0])) { $JP = Join-Path $fonts $c[0]; $JPName = $c[1]; break }
    }
    if (-not $JP) { $JP = $Reg -replace '#.*$', ''; $JPName = "none found, Latin font used"; Write-Host "warning: no Japanese Windows font found; Japanese glyphs will be missing" }

    $name = [IO.Path]::GetFileNameWithoutExtension(($Reg -replace '#.*$', ''))
    $name = $name -replace '[-_ ][Rr]egular$', ''
    if ($name -eq "texgyrepagella") { $name = "TeX Gyre Pagella" }
    elseif ($name -eq "pala") { $name = "Palatino Linotype" }
    Write-Host "== sharp-font: $Reg (bold: $Bold), Japanese: $JP"
    $T = Join-Path $Work "sharp-font"
    if (Test-Path $T) { Remove-Item -Recurse -Force $T }
    New-Item -ItemType Directory -Force -Path $T | Out-Null
    foreach ($v in @(@("Regular", $Reg), @("Bold", $Bold))) {
        foreach ($f in "alpha", "alpha_w", "bigkana", "bigkana_w", "ruby", "system", "system_w", "talk", "talk_w") {
            Run-Py (Join-Path $Root "tools\mods\font_build.py") (Join-Path $Files "Fonts\$f.cms") (Join-Path $T $v[0]) $JP --latin $v[1]
        }
    }
    # the Ancient Language script (fe_font): traced from the game's own glyphs
    Run-Py (Join-Path $Root "tools\mods\font_trace.py") (Join-Path $Files "Fonts") (Join-Path $T "Regular") (Join-Path $T "Bold")
    Write-Lf (Join-Path $T "mod.ini") @"
[mod]
name = Sharp Font
description = Game fonts redrawn at 4x ($name; Japanese in $JPName)
default = on
variants = Regular, Bold
labels = $name, $name Bold
"@
    Run-Py (Join-Path $Root "tools\mods\mod_versions.py") stamp $T
    Publish $T "sharp-font"
}

# --- button icons -------------------------------------------------------------------------------------
if (Want "icons") {
    Write-Host "== button-icons"
    Run-Py (Join-Path $Root "tools\mods\texkeys.py") --files $Files (Join-Path $Work "texkeys_window.tsv") "window/"
    Run-Py (Join-Path $Root "tools\mods\extract_textures.py") --files $Files (Join-Path $Work "src") "window/icon" "window/ctrlinfo"
    $T = Join-Path $Work "button-icons"
    if (Test-Path $T) { Remove-Item -Recurse -Force $T }
    Run-Py -Show (Join-Path $Root "tools\mods\button_icons\build_button_icons.py") --kenney (Join-Path $Root "tools\mods\button_icons\kenney") `
        --keys (Join-Path $Work "texkeys_window.tsv") --src (Join-Path $Work "src") --out $T
    Run-Py (Join-Path $Root "tools\mods\mod_versions.py") stamp $T
    Publish $T "button-icons"
}

# --- refined props ------------------------------------------------------------------------------------
if (Want "props") {
    Write-Host "== refined-props (about 10 minutes)"
    $T = Join-Path $Work "refined-props"
    if (Test-Path $T) { Remove-Item -Recurse -Force $T }
    Run-Py (Join-Path $Root "tools\mods\refined_props.py") $Files $T
    Run-Py (Join-Path $Root "tools\mods\mod_versions.py") stamp $T
    Publish $T "refined-props"
}

# --- battle models on the map ---------------------------------------------------------------------
if (Want "models") {
    Write-Host "== battle-models (about an hour)"
    $T = Join-Path $Work "battle-models"
    if (Test-Path $T) { Remove-Item -Recurse -Force $T }
    New-Item -ItemType Directory -Force -Path $T | Out-Null
    $extra = @()
    if ($env:FE10_MODELS_ONLY) { $extra = @("--only", $env:FE10_MODELS_ONLY) }
    Run-Py (Join-Path $Root "tools\mods\battle_retarget.py") (Join-Path $T "motions") --files $Files @extra
    Write-Lf (Join-Path $T "mod.ini") @"
[mod]
name = Battle Models: Map Animations
description = Poses and animations of the map models, carried over to the battle models (setting Graphics > Battle models on the map). Built with tools/mods/battle_retarget.py.
"@
    Run-Py (Join-Path $Root "tools\mods\mod_versions.py") stamp $T
    Publish $T "battle-models"
}
Write-Host "done: $Out"
