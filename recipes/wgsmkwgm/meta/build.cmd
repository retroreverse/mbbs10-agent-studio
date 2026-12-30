@echo off
setlocal
cd /d "%~dp0"
if not exist out mkdir out

if not defined MBBS_SDK_INC (
    echo [SKIP] wgsmkwgm.exe requires MBBS v10 SDK headers ^(set MBBS_SDK_INC to enable^)
    exit /b 0
)

if not defined VSCMD_VER (
    call "..\..\build_env.cmd" || exit /b 1
)

if not exist out\gcommlib.lib (
    lib /nologo /def:..\gcommlib\gcommlib.def /machine:x86 /out:out\gcommlib.lib || exit /b 1
)
set "CFLAGS=/nologo /c /O2 /Oy- /Gy /GF /J /Zi /FS /MD /W3 /DGCWINNT /I%MBBS_SDK_INC%"
cl %CFLAGS% /Foout\wgsmkwgm_run.obj /Fdout\vc144.pdb wgsmkwgm_run.c || exit /b 1
cl %CFLAGS% /Foout\wgsmkwgm_pkg.obj /Fdout\vc144.pdb wgsmkwgm_pkg.c || exit /b 1
cl %CFLAGS% /Foout\wgsmkwgm_ui.obj  /Fdout\vc144.pdb wgsmkwgm_ui.c  || exit /b 1
link /nologo /SUBSYSTEM:WINDOWS /OUT:out\wgsmkwgm.exe ^
    /MAP:out\wgsmkwgm.map /DEBUG /PDBALTPATH:wgsmkwgm.pdb /OPT:REF /OPT:NOICF /MANIFEST:EMBED ^
    out\wgsmkwgm_run.obj out\wgsmkwgm_pkg.obj out\wgsmkwgm_ui.obj wgsmkwgm.res ^
    out\gcommlib.lib user32.lib kernel32.lib advapi32.lib comctl32.lib || exit /b 1
echo BUILD OK: out\wgsmkwgm.exe
