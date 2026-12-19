@echo off
rem Runs test-saves.ps1 even when script execution is disabled (this process only).
powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0test-saves.ps1" %*
