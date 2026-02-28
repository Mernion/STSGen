@echo off
setlocal

set BUILD_DIR=build
set CONFIG=Debug

if /i "%1"=="release" set CONFIG=Release
if /i "%1"=="Release" set CONFIG=Release

if exist %BUILD_DIR%\CMakeCache.txt (
    echo Cleaning old build directory...
    rmdir /s /q %BUILD_DIR% 2>nul
)

echo === CMake configure (Visual Studio) ===
cmake -S . -B %BUILD_DIR% -G "Visual Studio 17 2022" -A x64
if errorlevel 1 (
    echo CMake configure failed.
    exit /b 1
)

echo === Build %CONFIG% ===
cmake --build %BUILD_DIR% --config %CONFIG%
if errorlevel 1 (
    echo Build failed.
    exit /b 1
)

echo === Done! ===
echo Executable: %BUILD_DIR%\%CONFIG%\MapGenerator.exe
