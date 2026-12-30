@echo off
setlocal
cd /d "%~dp0"
if not exist out mkdir out

if not defined MBBS_SDK_INC (
    echo [SKIP] wgsysdn.exe requires MBBS v10 SDK headers ^(set MBBS_SDK_INC to enable^)
    exit /b 0
)

if not defined VSCMD_VER (
    call "..\..\build_env.cmd" || exit /b 1
)

if not exist out\gcommlib.lib (
    lib /nologo /def:..\gcommlib\gcommlib.def /machine:x86 /out:out\gcommlib.lib || exit /b 1
)
set "CFLAGS=/nologo /c /O2 /Oy- /Gy /GF /J /Zi /FS /MD /W3 /DGCWINNT /I%MBBS_SDK_INC%"
cl %CFLAGS% /Foout\wgsysdn.obj /Fdout\vc144.pdb wgsysdn.c || exit /b 1
link /nologo /SUBSYSTEM:WINDOWS /OUT:out\wgsysdn.exe ^
    /MAP:out\wgsysdn.map /DEBUG /PDBALTPATH:wgsysdn.pdb /OPT:REF /OPT:NOICF /MANIFEST:EMBED ^
    out\wgsysdn.obj ^
    out\gcommlib.lib user32.lib kernel32.lib advapi32.lib || exit /b 1
echo BUILD OK: out\wgsysdn.exe
