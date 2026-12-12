@echo off
setlocal
cd /d "%~dp0"

where cmake >nul 2>nul
if errorlevel 1 (
    echo CMake was not found. Please install it from https://cmake.org/download/
    echo Choose "Add CMake to the system PATH" during setup, then run this again.
    goto :fail
)

echo === Configuring ===
cmake -S . -B build
if errorlevel 1 goto :fail

echo === Building ===
cmake --build build --config Release
if errorlevel 1 goto :fail

echo === Running ===
if exist "build\Release\AxiomRenderer.exe" (
    "build\Release\AxiomRenderer.exe"
) else if exist "build\AxiomRenderer.exe" (
    "build\AxiomRenderer.exe"
) else (
    echo Build finished, but AxiomRenderer.exe was not found.
    goto :fail
)
exit /b 0

:fail
echo.
echo Something went wrong. Please read the messages above.
pause
exit /b 1