@echo off
cd /d "%~dp0"
echo === Building 资源多态 project ===
D:\msys64\ucrt64\bin\g++.exe -g -fexec-charset=GBK Fmain.cpp Library.cpp BookResource.cpp Magazine.cpp EBook.cpp -o Fmain.exe
if errorlevel 1 (
    echo BUILD FAILED - see errors above
    pause
    exit /b 1
)
echo BUILD OK, running...
Fmain.exe
pause