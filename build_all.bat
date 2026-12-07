@echo off
REM Compiles every C++ and Java program in this folder.
REM Needs MinGW-w64 g++ (e.g. MSYS2 UCRT64/MINGW64 or WinLibs, with POSIX threads) and the JDK (javac) on PATH.
REM C++ executables are written next to their source:  <exp>\cpp\<name>.exe
cd /d "%~dp0"
for /d %%D in (*) do (
  if exist "%%D\cpp" (
    for %%F in ("%%D\cpp\*.cpp") do (
      g++ -std=c++17 -pthread "%%F" -o "%%D\cpp\%%~nF.exe" -lws2_32 || echo FAILED: %%F
    )
  )
  if exist "%%D\java" javac "%%D\java\*.java" || echo FAILED: %%D\java
)
echo.
echo Done. (Any line starting with FAILED above needs attention.)
pause
