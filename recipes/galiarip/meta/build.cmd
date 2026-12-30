@echo off
setlocal enabledelayedexpansion
cd /d "%~dp0" || exit /b 1
if not exist out mkdir out || exit /b 1

if not defined MBBS_SDK_INC (
    echo [SKIP] galiarip.exe requires MBBS v10 SDK headers ^(set MBBS_SDK_INC to enable^)
    exit /b 0
)

rem Prefer original Borland C++ 5.0 toolchain when installed
if not defined FORCE_MSVC (
    call "%~dp0..\..\build_bc5_env.cmd" >nul 2>&1
    if not errorlevel 1 (
        call "%~dp0build_bc5.cmd"
        if errorlevel 1 exit /b 1
        echo BUILD OK ^(Borland C++ 5.0^): out\galiarip.exe
        exit /b 0
    )
)

rem Borland C++ 5.0 not found -> offer MSVC fallback
if not defined FALLBACK_MSVC (
    set "_ANS="
    set /p "_ANS=No Borland found, should I build them with MSVC? (will not be byte exact on compile, but source is byte exact) [Y/N]: "
    if /i "!_ANS!"=="Y" (set "FALLBACK_MSVC=1") else if /i "!_ANS!"=="YES" (set "FALLBACK_MSVC=1") else (set "FALLBACK_MSVC=0")
)
if not "%FALLBACK_MSVC%"=="1" (
    echo [SKIP] galiarip.exe: Borland C++ 5.0 not found ^(set FALLBACK_MSVC=1 to build with MSVC^).
    exit /b 0
)



if not defined VSCMD_VER (
    call "..\..\build_env.cmd" || exit /b 1
)

if not exist out\gcommlib.lib (
    lib /nologo /def:..\gcommlib\gcommlib.def /machine:x86 /out:out\gcommlib.lib || exit /b 1
)
set "CFLAGS=/nologo /c /O2 /Oy- /GS /Gy /GF /J /Zi /FS /MD /W3 /DGCWINNT /I..\gcommlib /I%MBBS_SDK_INC%"
cl /I..\gcommlib %CFLAGS% /Foout\galiarip.obj /Fdout\vc144.pdb galiarip.c || exit /b 1
cl /I..\gcommlib %CFLAGS% /DBUILD_CANRUN /Foout\canrun.obj /Fdout\vc144.pdb galiarip.c || exit /b 1
echo extern void canRunUtil(void); void * const _imp__canRunUtil = (void *)canRunUtil; > out\canrun_imp.c
cl /nologo /c /MD /Foout\canrun_imp.obj out\canrun_imp.c || exit /b 1
cl /I..\gcommlib %CFLAGS% /Foout\galiarip_scn.obj /Fdout\vc144.pdb galiarip_scn.c || exit /b 1
link /nologo /SUBSYSTEM:CONSOLE /OUT:out\galiarip.exe ^
    /MAP:out\galiarip.map /DEBUG /PDBALTPATH:galiarip.pdb /OPT:REF /OPT:NOICF /MANIFEST:EMBED ^
    out\galiarip.obj out\canrun.obj out\canrun_imp.obj out\galiarip_scn.obj ^
    out\gcommlib.lib user32.lib kernel32.lib advapi32.lib || exit /b 1
echo BUILD OK: out\galiarip.exe
