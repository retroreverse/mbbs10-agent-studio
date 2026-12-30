@echo off
setlocal
cd /d "%~dp0"
if not exist out mkdir out

if not defined VSCMD_VER call "%~dp0..\..\build_env.cmd" || exit /b 1

if not exist out\wgserver.lib (
    lib /nologo /def:wgserver.def /machine:x86 /out:out\wgserver.lib || exit /b 1
)

cl /D_CRT_NONSTDC_NO_DEPRECATE /D_CRT_SECURE_NO_WARNINGS /I..\..\msginc /nologo /c /O2 /Ob2 /J /Oy- /GS /Gy /GF /Zi /MD /W3 /Foout\galchdir.obj /Fdout\vc142.pdb galchdir.c || exit /b 1
link /SAFESEH:NO /nologo /DLL /DEF:galchdir.def /OUT:out\galchdir.dll /IMPLIB:out\galchdir.lib ^
    /MAP:out\galchdir.map /DEBUG /PDBALTPATH:galchdir.pdb /OPT:REF /OPT:NOICF /DYNAMICBASE /NXCOMPAT /INCREMENTAL:NO /ORDER:@galchdir.ord /MANIFEST:EMBED ^
    out\galchdir.obj out\wgserver.lib || exit /b 1
