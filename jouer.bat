@echo off
cd /d "%~dp0"
set PATH=C:\msys64\ucrt64\bin;%PATH%
gcc *.c -o pacman.exe -Wall -Wextra -lSDL3
if errorlevel 1 (
    pause
    exit /b 1
)
.\pacman.exe
