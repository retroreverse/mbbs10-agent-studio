@echo off
setlocal enabledelayedexpansion
cd /d "%~dp0" || exit /b 1
if not exist out mkdir out || exit /b 1

if not defined MBBS_SDK_INC (
    echo [SKIP] wgsisvc.exe requires MBBS v10 SDK headers ^(set MBBS_SDK_INC to enable^)
    exit /b 0
)

rem Prefer original Borland C++ 5.0 toolchain when installed
if not defined FORCE_MSVC (
    call "%~dp0..\..\build_bc5_env.cmd" >nul 2>&1
    if not errorlevel 1 (
        call "%~dp0build_bc5.cmd"
        if errorlevel 1 exit /b 1
        echo BUILD OK ^(Borland C++ 5.0^): out\wgsisvc.exe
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
    echo [SKIP] wgsisvc.exe: Borland C++ 5.0 not found ^(set FALLBACK_MSVC=1 to build with MSVC^).
    exit /b 0
)



if not defined VSCMD_VER (
    call "..\..\build_env.cmd" || exit /b 1
)

if not exist out\gcommlib.lib (
    lib /nologo /def:..\gcommlib\gcommlib.def /machine:x86 /out:out\gcommlib.lib || exit /b 1
)
set "CFLAGS=/nologo /c /O2 /Oy- /GS /Gy /GF /J /Zi /FS /MD /W3 /DGCWINNT /I..\gcommlib /I%MBBS_SDK_INC%"
cl /I..\gcommlib %CFLAGS% /Foout\wgsisvc.obj /Fdout\vc144.pdb wgsisvc.c || exit /b 1
echo #include ^<windows.h^> > out\wgsisvcd_shim.c
echo typedef short (WINAPI *p_ins)(LPCSTR, DWORD, char *, size_t); >> out\wgsisvcd_shim.c
echo typedef short (WINAPI *p_uni)(char *, size_t); >> out\wgsisvcd_shim.c
echo short WINAPI installWGSService(LPCSTR a, DWORD b, char *c, size_t d) { HMODULE h = LoadLibraryA("wgsisvcd.dll"); p_ins f = h ? (p_ins)GetProcAddress(h, "installWGSService") : NULL; return f ? f(a, b, c, d) : 0; } >> out\wgsisvcd_shim.c
echo short WINAPI uninstallWGSService(char *a, size_t b) { HMODULE h = LoadLibraryA("wgsisvcd.dll"); p_uni f = h ? (p_uni)GetProcAddress(h, "uninstallWGSService") : NULL; return f ? f(a, b) : 0; } >> out\wgsisvcd_shim.c
cl /nologo /c /MD /Foout\wgsisvcd_shim.obj out\wgsisvcd_shim.c || exit /b 1
link /nologo /SUBSYSTEM:CONSOLE /OUT:out\wgsisvc.exe ^
    /MAP:out\wgsisvc.map /DEBUG /PDBALTPATH:wgsisvc.pdb /OPT:REF /OPT:NOICF /MANIFEST:EMBED ^
    out\wgsisvc.obj out\wgsisvcd_shim.obj ^
    out\gcommlib.lib kernel32.lib advapi32.lib || exit /b 1
echo BUILD OK: out\wgsisvc.exe
