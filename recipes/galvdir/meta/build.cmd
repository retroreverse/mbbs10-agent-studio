@echo off
setlocal
cd /d "%~dp0"
if not exist out mkdir out

if not defined VSCMD_VER call "%~dp0..\..\build_env.cmd" || exit /b 1

if not exist out\wgserver.lib (
    lib /nologo /def:wgserver.def /machine:x86 /out:out\wgserver.lib || exit /b 1
)
if not exist out\galfil.lib (
    lib /nologo /def:galfil.def /machine:x86 /out:out\galfil.lib || exit /b 1
)

cl /I..\..\msginc /nologo /c /O2 /Ob2 /J /Oy- /GS /Gy /GF /Zi /MD /W3 /Foout\ /Fdout\vc142.pdb galvdir.c vdirlib.c vdiros.c || exit /b 1
link /nologo @galvdir.rsp /DLL /DEF:galvdir.def /OUT:out\galvdir.dll /IMPLIB:out\galvdir.lib ^
    /MAP:out\galvdir.map /DEBUG /PDBALTPATH:galvdir.pdb /OPT:REF /OPT:NOICF /DYNAMICBASE /NXCOMPAT /INCREMENTAL:NO /ORDER:@galvdir.ord /MANIFEST:EMBED ^
    out\galvdir.obj out\vdirlib.obj out\vdiros.obj out\wgserver.lib out\galfil.lib || exit /b 1
