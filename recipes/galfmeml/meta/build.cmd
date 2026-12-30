@echo off
setlocal
cd /d "%~dp0"
if not exist out mkdir out

if not defined VSCMD_VER call "%~dp0..\..\build_env.cmd" || exit /b 1

if not exist out\wgserver.lib (
    lib /nologo /def:wgserver.def /machine:x86 /out:out\wgserver.lib || exit /b 1
)
if not exist out\galme.lib (
    lib /nologo /def:galme.def /machine:x86 /out:out\galme.lib || exit /b 1
)
if not exist out\galwebd.lib (
    lib /nologo /def:galwebd.def /machine:x86 /out:out\galwebd.lib || exit /b 1
)
if not exist out\galsmtp.lib (
    lib /nologo /def:galsmtp.def /machine:x86 /out:out\galsmtp.lib || exit /b 1
)
if not exist out\galmimeu.lib (
    lib /nologo /def:galmimeu.def /machine:x86 /out:out\galmimeu.lib || exit /b 1
)

cl /I..\..\msginc /nologo /c /O2 /Ob2 /J /Oy- /GS /Gy /GF /Zi /MD /W3 /D_CRT_NONSTDC_NO_DEPRECATE /Foout\galfmeml.obj /Fdout\vc142.pdb galfmeml.c || exit /b 1
link /nologo /DLL /DEF:galfmeml.def /OUT:out\galfmeml.dll /IMPLIB:out\galfmeml.lib ^
    /MAP:out\galfmeml.map /DEBUG /PDBALTPATH:galfmeml.pdb /OPT:REF /OPT:NOICF /DYNAMICBASE /NXCOMPAT /INCREMENTAL:NO /ORDER:@galfmeml.ord /MANIFEST:EMBED ^
    out\galfmeml.obj out\wgserver.lib out\galme.lib out\galwebd.lib out\galsmtp.lib out\galmimeu.lib || exit /b 1
