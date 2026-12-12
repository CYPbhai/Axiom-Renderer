@echo off
if not exist build\Release\AxiomRenderer.exe (
    echo Not built yet. Running build.bat first...
    call build.bat
)
build\Release\AxiomRenderer.exe