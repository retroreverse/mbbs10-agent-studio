@echo off
setlocal enabledelayedexpansion
cd /d "%~dp0" || exit /b 1
if not exist out mkdir out || exit /b 1

if not defined MBBS_SDK_INC (
    echo [SKIP] wgsrvcln.exe requires MBBS v10 SDK headers ^(set MBBS_SDK_INC to enable^)
    exit /b 0
)

rem Prefer original Borland C++ 5.0 toolchain when installed
if not defined FORCE_MSVC (
    call "%~dp0..\..\build_bc5_env.cmd" >nul 2>&1
    if not errorlevel 1 (
        pushd "..\.." || exit /b 1
        call build_bc5_utils.cmd wgsrvcln
        set "BC5_RC=!errorlevel!"
        popd
        if not "!BC5_RC!"=="0" exit /b !BC5_RC!
        copy /y "..\..\build\bc5-utils\wgsrvcln\wgsrvcln.exe" out\ >nul || exit /b 1
        if exist "..\..\build\bc5-utils\wgsrvcln\wgsrvcln.map" copy /y "..\..\build\bc5-utils\wgsrvcln\wgsrvcln.map" out\ >nul
        echo BUILD OK ^(Borland C++ 5.0^): out\wgsrvcln.exe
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
    echo [SKIP] wgsrvcln.exe: Borland C++ 5.0 not found ^(set FALLBACK_MSVC=1 to build with MSVC^).
    exit /b 0
)



if not defined VSCMD_VER (
    call "..\..\build_env.cmd" || exit /b 1
)

lib /nologo /def:..\gcommlib\gcommlib.def /machine:x86 /out:out\gcommlib.lib
if errorlevel 1 exit /b 1
cl /I..\gcommlib /nologo /W3 /O2 /D_CRT_SECURE_NO_WARNINGS ^
   /I"%MBBS_SDK_INC%" ^
   /Foout\ /Feout\wgsrvcln.exe ^
   wgsrvcln.c out\gcommlib.lib user32.lib advapi32.lib
if errorlevel 1 exit /b 1
echo BUILD OK: out\wgsrvcln.exe
