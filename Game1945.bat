@echo off
clang -I include -o .\bin\raylib.exe .\src\*.c -Llib -lraylibdll
if %errorlevel% neq 0 exit /b %errorlevel%
.\bin\raylib.exe