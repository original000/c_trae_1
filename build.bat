@echo off
echo Building the project...

:: Check if g++ is available
g++ --version >nul 2>&1
if errorlevel 1 (
    echo g++ compiler not found. Please install a C++ compiler.
    echo You can download MinGW from: https://sourceforge.net/projects/mingw-w64/
    pause
    exit /b 1
)

:: Compile the project
g++ -std=c++14 -Wall -Wextra -O2 main.cpp lz77.cpp lz78.cpp lzw.cpp -o compressor.exe

if errorlevel 1 (
    echo Compilation failed.
    pause
    exit /b 1
)

echo Compilation successful!
echo.
echo To run the program, execute: compressor.exe
pause