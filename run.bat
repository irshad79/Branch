@echo off
setlocal
cd /d "%~dp0"
where g++ >nul 2>&1
if errorlevel 1 (
 echo Cannot find g++. Open Branch.exe to use the included build.
 pause
 exit /b 1
)
echo Building Branch with C++14...
g++ --version
g++ -std=c++14 -O0 main.cpp -o BranchLocal.exe -lws2_32
if errorlevel 1 (
 echo Build failed. Open Branch.exe to use the included Windows build.
 pause
 exit /b 1
)
BranchLocal.exe
if errorlevel 1 pause
