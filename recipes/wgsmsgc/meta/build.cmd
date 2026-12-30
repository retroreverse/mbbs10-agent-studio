@echo off
setlocal
cd /d "%~dp0"
if not exist out mkdir out

if not defined MBBS_SDK_INC (
    echo [SKIP] wgsmsgc.dll requires MBBS v10 SDK headers ^(set MBBS_SDK_INC to enable^)
    exit /b 0
)

if not defined VSCMD_VER (
    call "..\..\build_env.cmd" || exit /b 1
)

cl /nologo /c /O2 /Ob2 /Oy- /GS /Gy /GF /J /Z7 /MD /W3 /D_CRT_SECURE_NO_WARNINGS /Foout\wgsmsgc_util.obj wgsmsgc_util.c || exit /b 1
cl /nologo /c /O2 /Ob2 /Oy- /GS /Gy /GF /J /GL /Z7 /MD /W3 /DGCWINNT /DWORLDGROUP /I. /FIwgsmsgc_pre.h /D_CRT_SECURE_NO_WARNINGS /D_CRT_NONSTDC_NO_WARNINGS /I..\..\msginc /I%MBBS_SDK_INC% /Foout\wgsmsgc.obj /Fdout\vc142.pdb wgsmsgc.c || exit /b 1
rem Retain the static library import contract in the standalone build.
link /nologo ^
    /INCLUDE:__imp__isspace ^
    /DLL /SUBSYSTEM:CONSOLE /DEF:wgsmsgc.def /OUT:out\wgsmsgc.dll /IMPLIB:out\wgsmsgc.lib ^
    /MAP:out\wgsmsgc.map /DEBUG /PDBALTPATH:wgsmsgc.pdb /LTCG /OPT:REF /OPT:ICF /DYNAMICBASE /NXCOMPAT /INCREMENTAL:NO /MANIFEST:EMBED ^
    out\wgsmsgc.obj out\wgsmsgc_util.obj user32.lib kernel32.lib || exit /b 1
echo BUILD OK: out\wgsmsgc.dll
