@echo off
setlocal

set "PATH=C:\msys64\mingw64\bin;%PATH%"

cd /d "%~dp0build\bin"

Archipelago.exe

if errorlevel 1 pause
