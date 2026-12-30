@echo off
setlocal
cd /d "%~dp0" || exit /b 1

if not defined VSCMD_VER call "%~dp0..\..\build_env.cmd" || exit /b 1
if /I not "%VSCMD_ARG_TGT_ARCH%"=="x86" (
    echo WGSERVER requires the x86 MSVC environment.
    exit /b 1
)
if not defined MBBS_SDK_INC if exist "sdkinc\majorbbs.h" set "MBBS_SDK_INC=%~dp0sdkinc"
if not defined MBBS_SDK_INC (
    echo [SKIP] wgserver.exe requires MBBS v10 SDK headers ^(set MBBS_SDK_INC to enable^)
    exit /b 0
)
if not exist "%MBBS_SDK_INC%\majorbbs.h" (
    echo The MajorBBS SDK headers were not found in MBBS_SDK_INC.
    exit /b 1
)
if not exist out\obj mkdir out\obj || exit /b 1
(for %%F in (src\*.c) do @echo "out\obj\%%~nF.obj") > out\objects.rsp
set "CFLAGS=/nologo /c /O2 /Ob2 /Oy- /GS /Gy /GF /J /Zi /FS /MD /W3 /DGCWINNT /wd4996 /D__BUILDWGSERVER /DUSE_DEF_FILE"

cl %CFLAGS% /MP /I. /I"%MBBS_SDK_INC%" /I..\..\msginc /Foout\obj\ /Fdout\vc.pdb src\*.c || exit /b 1
(echo short __stdcall BTRCALL^(unsigned short a, void *b, void *c, unsigned long *d, void *e, unsigned char f, char g^)^{return 0;^}) > out\wbtrv32_imp.c
cl /nologo /c /Foout\wbtrv32_imp.obj out\wbtrv32_imp.c || exit /b 1

lib /nologo /machine:x86 /def:galgsbl.def /out:out\galgsbl.lib || exit /b 1
lib /nologo /machine:x86 /def:galme.def /out:out\galme.lib || exit /b 1
lib /nologo /machine:x86 /def:wbtrv32.def /out:out\wbtrv32.lib out\wbtrv32_imp.obj || exit /b 1

set "RES="
set "MANIFEST=/MANIFEST:EMBED"
if exist wgserver.res (
    set "RES=wgserver.res"
    set "MANIFEST=/MANIFEST:NO"
)
link /nologo /MACHINE:X86 /SUBSYSTEM:WINDOWS /DEF:wgserver.def /ORDER:@wgserver.ord ^
    /OUT:out\wgserver.exe /IMPLIB:out\wgserver.lib /MAP:out\wgserver.map ^
    /DEBUG:FULL /PDB:out\wgserver.pdb /PDBALTPATH:wgserver.pdb /INCREMENTAL:NO ^
    /OPT:REF /OPT:NOICF %MANIFEST% @out\objects.rsp %RES% ^
    out\galgsbl.lib out\galme.lib out\wbtrv32.lib ^
    kernel32.lib user32.lib gdi32.lib advapi32.lib shell32.lib comctl32.lib ^
    winmm.lib shlwapi.lib ws2_32.lib || exit /b 1
exit /b 0
