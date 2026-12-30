@echo off
setlocal enabledelayedexpansion
cd /d "%~dp0" || exit /b 1
if not exist out mkdir out || exit /b 1

if not defined MBBS_SDK_INC (
    echo [SKIP] wgsmtree.exe requires MBBS v10 SDK headers ^(set MBBS_SDK_INC to enable^)
    exit /b 0
)

rem Prefer original Borland C++ 5.0 toolchain when installed
if not defined FORCE_MSVC (
    call "%~dp0..\..\build_bc5_env.cmd" >nul 2>&1
    if not errorlevel 1 (
        pushd "..\.." || exit /b 1
        call build_bc5_utils.cmd wgsmtree
        set "BC5_RC=!errorlevel!"
        popd
        if not "!BC5_RC!"=="0" exit /b !BC5_RC!
        copy /y "..\..\build\bc5-utils\wgsmtree\wgsmtree.exe" out\ >nul || exit /b 1
        if exist "..\..\build\bc5-utils\wgsmtree\wgsmtree.map" copy /y "..\..\build\bc5-utils\wgsmtree\wgsmtree.map" out\ >nul
        echo BUILD OK ^(Borland C++ 5.0^): out\wgsmtree.exe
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
    echo [SKIP] wgsmtree.exe: Borland C++ 5.0 not found ^(set FALLBACK_MSVC=1 to build with MSVC^).
    exit /b 0
)



if not defined VSCMD_VER (
    call "..\..\build_env.cmd" || exit /b 1
)

if not exist out\gcommlib.lib (
    lib /nologo /def:..\gcommlib\gcommlib.def /machine:x86 /out:out\gcommlib.lib || exit /b 1
)
set "CFLAGS=/nologo /c /O2 /Oy- /Gy /GF /J /Zi /FS /MD /W3 /DGCWINNT /I..\gcommlib /I%MBBS_SDK_INC%"
cl /I..\gcommlib %CFLAGS% /Foout\wgsmtree_data.obj /Fdout\vc144.pdb wgsmtree_data.c || exit /b 1
cl /I..\gcommlib %CFLAGS% /Foout\wgsmtree_main.obj /Fdout\vc144.pdb wgsmtree_main.c || exit /b 1
link /nologo /SUBSYSTEM:CONSOLE /OUT:out\wgsmtree.exe ^
    /MAP:out\wgsmtree.map /DEBUG /PDBALTPATH:wgsmtree.pdb /OPT:REF /OPT:NOICF /MANIFEST:EMBED ^
    out\wgsmtree_data.obj out\wgsmtree_main.obj ^
    out\gcommlib.lib user32.lib kernel32.lib advapi32.lib || exit /b 1
echo BUILD OK: out\wgsmtree.exe
