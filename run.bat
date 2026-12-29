@echo off
setlocal

if exist "C:\msys64\ucrt64\bin\g++.exe" (
    set "PATH=C:\msys64\ucrt64\bin;%PATH%"
)

g++ -std=c++14 -Wall -Wextra -Wpedantic -Isrc -static-libgcc -static-libstdc++ src\main.cpp src\models\*.cpp src\services\*.cpp src\storage\*.cpp src\ui\*.cpp -o atm.exe
if errorlevel 1 exit /b %errorlevel%

atm.exe
