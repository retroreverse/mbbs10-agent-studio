@echo off
setlocal
cd /d "%~dp0"
if not exist out mkdir out

if not defined VSCMD_VER call "%~dp0..\..\build_env.cmd" || exit /b 1

if not exist out\wgserver.lib (
    lib /nologo /def:wgserver.def /machine:x86 /out:out\wgserver.lib || exit /b 1
)

cl /I..\..\msginc /nologo /c /O2 /Ob2 /J /Oy- /GS /Gy /GF /Zi /MD /W3 /Foout\galinv.obj /Fdout\vc142.pdb galinv.c || exit /b 1
link /nologo /DLL /DEF:galinv.def /OUT:out\galinv.dll /IMPLIB:out\galinv.lib ^
    /MAP:out\galinv.map /DEBUG /PDBALTPATH:galinv.pdb /OPT:REF /OPT:NOICF /DYNAMICBASE /NXCOMPAT /INCREMENTAL:NO /ORDER:@galinv.ord /MANIFEST:EMBED ^
    out\galinv.obj out\wgserver.lib || exit /b 1
