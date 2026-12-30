@echo off
setlocal
cd /d "%~dp0"
if not exist out mkdir out

if not defined VSCMD_VER call "%~dp0..\..\build_env.cmd" || exit /b 1

if not exist out\wgserver.lib (
    lib /nologo /def:wgserver.def /machine:x86 /out:out\wgserver.lib || exit /b 1
)
if not exist out\galgsbl.lib (
    lib /nologo /def:galgsbl.def /machine:x86 /out:out\galgsbl.lib || exit /b 1
)
if not exist out\galchdir.lib (
    lib /nologo /def:galchdir.def /machine:x86 /out:out\galchdir.lib || exit /b 1
)
if not exist out\galme.lib (
    lib /nologo /def:galme.def /machine:x86 /out:out\galme.lib || exit /b 1
)

cl /D_CRT_NONSTDC_NO_DEPRECATE /I..\..\msginc /nologo /c /O2 /Ob2 /J /Oy- /GS /Gy /GF /Zi /MD /W3 /Foout\galqwk.obj /Fdout\vc142.pdb galqwk.c || exit /b 1
link /nologo /DLL /DEF:galqwk.def /OUT:out\galqwk.dll /IMPLIB:out\galqwk.lib ^
    /MAP:out\galqwk.map /DEBUG /PDBALTPATH:galqwk.pdb /OPT:REF /OPT:NOICF /DYNAMICBASE /NXCOMPAT /INCREMENTAL:NO /ORDER:@galqwk.ord /MANIFEST:EMBED ^
    out\galqwk.obj out\wgserver.lib out\galgsbl.lib out\galchdir.lib out\galme.lib || exit /b 1
