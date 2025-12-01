@echo off
setlocal

:: 设置编译器路径和参数
set GCC_PATH=g++
set CXXFLAGS=-std=c++14 -shared -fPIC -I..
set LDFLAGS=-Wl,--out-implib,libexample.a

:: 编译插件
%GCC_PATH% %CXXFLAGS% example_plugin.cpp -o example.dll %LDFLAGS%

if %errorlevel% equ 0 (
    echo Plugin compiled successfully: example.dll
) else (
    echo Error compiling plugin
    exit /b 1
)

endlocal