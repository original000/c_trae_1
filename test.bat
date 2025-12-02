@echo off
echo Testing the compression algorithms...

:: Check if the executable exists
if not exist compressor.exe (
    echo compressor.exe not found. Please build the project first.
    pause
    exit /b 1
)

:: Run the program
compressor.exe

pause