@echo off
setlocal
cd /d "%~dp0"
if not exist out mkdir out

if not defined MBBS_SDK_INC (
    echo [SKIP] wgsumenu.exe requires MBBS v10 SDK headers ^(set MBBS_SDK_INC to enable^)
    exit /b 0
)

if not defined VSCMD_VER (
    call "..\..\build_env.cmd" || exit /b 1
)

if not exist out\gcommlib.lib (
    lib /nologo /def:..\gcommlib\gcommlib.def /machine:x86 /out:out\gcommlib.lib || exit /b 1
)
set "CFLAGS=/nologo /c /O2 /Oy- /Gy /GF /J /Zi /MD /W3 /EHsc /DGCWINNT /I%MBBS_SDK_INC%"
cl %CFLAGS% /Foout\ /Fdout\vc144.pdb fileutil.cpp anychg.cpp threadshell.cpp shellcmd.cpp wgsumenu.cpp || exit /b 1
link /nologo /SUBSYSTEM:WINDOWS /OUT:out\wgsumenu.exe ^
    /MAP:out\wgsumenu.map /DEBUG /PDBALTPATH:wgsumenu.pdb /OPT:REF /OPT:NOICF /MANIFEST:EMBED ^
    out\fileutil.obj out\anychg.obj out\threadshell.obj out\shellcmd.obj out\wgsumenu.obj wgsumenu.res ^
    out\gcommlib.lib user32.lib gdi32.lib comctl32.lib || exit /b 1
echo BUILD OK: out\wgsumenu.exe
