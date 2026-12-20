@echo off
setlocal

cd /d "%~dp0"

set "PATH=C:\msys64\mingw64\bin;%PATH%"

echo ======================================
echo  ARCHIPELAGO - BUILD SYSTEM
echo ======================================

cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release

if errorlevel 1 goto error

cmake --build build --parallel

if errorlevel 1 goto error

echo.
echo BUILD SUCCESSFUL
pause
exit /b 0

:error
echo.
echo BUILD FAILED
pause
exit /b 1
