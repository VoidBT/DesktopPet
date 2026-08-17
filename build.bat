@echo off
echo Building Desktop Pet...

g++ src\main.cpp -o DesktopPet.exe

if %errorlevel% neq 0 (
    echo Build failed.
    exit /b %errorlevel%
)

echo Build successful.