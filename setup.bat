@echo off
setlocal enabledelayedexpansion
cd /d "%~dp0"

echo ============================================
echo   cs2-cheat setup (Windows)
echo ============================================

REM ---- Check prerequisites
where git >nul 2>nul || (echo [X] git not found in PATH & exit /b 1)
where cmake >nul 2>nul || (echo [X] cmake not found in PATH & exit /b 1)

REM ---- Pick build config (default: Release)
set CONFIG=%1
if "%CONFIG%"=="" set CONFIG=Release

REM ---- Initialize / clone deps
if not exist deps mkdir deps

if not exist deps\imgui\imgui.h (
    echo [+] Cloning ImGui...
    git clone --depth 1 --branch v1.90.5 https://github.com/ocornut/imgui.git deps\imgui || exit /b 1
) else (
    echo [=] ImGui already present
)

if not exist deps\minhook\include\MinHook.h (
    echo [+] Cloning MinHook...
    git clone --depth 1 https://github.com/TsudaKageyu/minhook.git deps\minhook || exit /b 1
) else (
    echo [=] MinHook already present
)

REM ---- Detect Visual Studio generator
set GENERATOR=Visual Studio 17 2022
where devenv >nul 2>nul
if errorlevel 1 (
    echo [!] VS2022 not detected, falling back to default generator
    set GENERATOR=
)

REM ---- Configure
echo [+] Configuring CMake...
if defined GENERATOR (
    cmake -B build -G "%GENERATOR%" -A x64 || exit /b 1
) else (
    cmake -B build || exit /b 1
)

REM ---- Build
echo [+] Building (%CONFIG%)...
cmake --build build --config %CONFIG% --parallel || exit /b 1

REM ---- Result
echo.
echo ============================================
echo   Build complete
echo ============================================
if exist build\%CONFIG%\cs2cheat.dll (
    echo   Output: %CD%\build\%CONFIG%\cs2cheat.dll
) else (
    echo   [!] DLL not found at expected path -- check build output above
)
echo.
echo   To run:
echo     1. Launch CS2 with -untrusted
echo     2. Inject build\%CONFIG%\cs2cheat.dll
echo     3. Press INSERT in-game to toggle menu
echo ============================================
endlocal