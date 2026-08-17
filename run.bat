@echo off

if not exist DesktopPet.exe (
    echo DesktopPet.exe not found.
    echo Please run build.bat first.
    pause
    exit /b 1
)

DesktopPet.exe