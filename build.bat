@echo off
setlocal
g++ -std=c++17 -Wall -Wextra -Iinclude ^
    src\main.cpp src\menu.cpp src\list.cpp src\util.cpp src\file.cpp ^
    src\query.cpp src\crud.cpp src\sort.cpp src\borrow.cpp src\stats.cpp ^
    -static -o cpp_pre.exe
if errorlevel 1 (
    echo Build failed.
    exit /b 1
)
echo Build OK: cpp_pre.exe
endlocal
