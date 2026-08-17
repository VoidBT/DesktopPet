@echo off
echo Building Desktop Pet...

g++ -std=c++20 src\main.cpp src\CommandManager.cpp -Iinclude -o DesktopPet.exe

if %errorlevel% neq 0 (
    echo Build failed.
    exit /b %errorlevel%
)

echo Build successful.