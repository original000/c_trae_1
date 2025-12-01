@echo off
setlocal

:: 设置编译器路径和参数
set GCC_PATH=g++
set CXXFLAGS=-std=c++14 -I.
set LDFLAGS=-lstdc++ -lkernel32 -luser32 -lgdi32 -lwinspool -lcomdlg32 -ladvapi32 -lshell32 -lole32 -loleaut32 -luuid -lodbc32 -lodbccp32

:: 编译主程序
%GCC_PATH% %CXXFLAGS% main.cpp PluginReloader.cpp -o plugin_demo.exe %LDFLAGS%

if %errorlevel% equ 0 (
    echo Main program compiled successfully: plugin_demo.exe
) else (
    echo Error compiling main program
    exit /b 1
)

endlocal