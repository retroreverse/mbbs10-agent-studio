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

cl /I..\..\msginc /nologo /c /O2 /Ob2 /J /Oy- /GS /Gy /GF /Zi /MD /W3 /Foout\galxit.obj /Fdout\vc142.pdb galxit.c || exit /b 1
link /nologo /DLL /DEF:galxit.def /OUT:out\galxit.dll /IMPLIB:out\galxit.lib ^
    /MAP:out\galxit.map /DEBUG /PDBALTPATH:galxit.pdb /OPT:REF /OPT:NOICF /DYNAMICBASE /NXCOMPAT /INCREMENTAL:NO /ORDER:@galxit.ord /MANIFEST:EMBED ^
    out\galxit.obj out\wgserver.lib out\galgsbl.lib || exit /b 1
