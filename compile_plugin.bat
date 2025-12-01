@echo off
setlocal

g++ -std=c++14 -shared -fPIC -I.. plugins/example_plugin.cpp -o plugins/example.dll -Wl,--out-implib,plugins/libexample.a

if %errorlevel% equ 0 (
    echo Plugin compiled successfully: plugins/example.dll
) else (
    echo Error compiling plugin
    exit /b 1
)

endlocal