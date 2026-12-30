@echo off
setlocal enabledelayedexpansion
cd /d "%~dp0" || exit /b 1
if not exist out mkdir out || exit /b 1

if not defined FORCE_MSVC (
    call "%~dp0..\..\build_bc5_env.cmd" >nul 2>&1
    if not errorlevel 1 (
        call "%~dp0build_bc5.cmd"
        if errorlevel 1 exit /b 1
        echo BUILD OK ^(Borland C++ 5.0^): out\wgsstart.exe
        exit /b 0
    )
)

if not defined FALLBACK_MSVC (
    set "_ANS="
    set /p "_ANS=No Borland found, should I build them with MSVC? (will not be byte exact on compile, but source is byte exact) [Y/N]: "
    if /i "!_ANS!"=="Y" (set "FALLBACK_MSVC=1") else if /i "!_ANS!"=="YES" (set "FALLBACK_MSVC=1") else (set "FALLBACK_MSVC=0")
)
if not "%FALLBACK_MSVC%"=="1" (
    echo [SKIP] wgsstart.exe: Borland C++ 5.0 not found ^(set FALLBACK_MSVC=1 to build with MSVC^).
    exit /b 0
)

if not defined VSCMD_VER call "..\..\build_env.cmd" || exit /b 1
cl /nologo /TC /c /O2 /J /MD /D_CRT_SECURE_NO_WARNINGS /I..\gcommlib /I%MBBS_SDK_INC% /Foout\wgsstart.obj wgsstart.c || exit /b 1
link /nologo /SUBSYSTEM:WINDOWS /MACHINE:X86 /OUT:out\wgsstart.exe /MAP:out\wgsstart.map ^
    out\wgsstart.obj kernel32.lib advapi32.lib user32.lib || exit /b 1
echo BUILD OK ^(MSVC fallback^): out\wgsstart.exe
exit /b 0
