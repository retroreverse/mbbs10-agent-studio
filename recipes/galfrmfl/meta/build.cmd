@echo off
setlocal
cd /d "%~dp0"
if not exist out mkdir out

if not defined VSCMD_VER call "%~dp0..\..\build_env.cmd" || exit /b 1

if not exist out\wgserver.lib (
    lib /nologo /def:wgserver.def /machine:x86 /out:out\wgserver.lib || exit /b 1
)
if not exist out\galwebd.lib (
    lib /nologo /def:galwebd.def /machine:x86 /out:out\galwebd.lib || exit /b 1
)
if not exist out\galmimeu.lib (
    lib /nologo /def:galmimeu.def /machine:x86 /out:out\galmimeu.lib || exit /b 1
)

cl /D_CRT_NONSTDC_NO_DEPRECATE /I..\..\msginc /nologo /c /O2 /Ob2 /J /Oy- /GS /Gy /GF /Zi /MD /W3 /Foout\galfrmfl.obj /Fdout\vc142.pdb galfrmfl.c || exit /b 1
link /nologo /DLL /DEF:galfrmfl.def /OUT:out\galfrmfl.dll /IMPLIB:out\galfrmfl.lib ^
    /MAP:out\galfrmfl.map /DEBUG /PDBALTPATH:galfrmfl.pdb /OPT:REF /OPT:NOICF /DYNAMICBASE /NXCOMPAT /INCREMENTAL:NO /ORDER:@galfrmfl.ord /MANIFEST:EMBED ^
    out\galfrmfl.obj out\wgserver.lib out\galwebd.lib out\galmimeu.lib || exit /b 1
