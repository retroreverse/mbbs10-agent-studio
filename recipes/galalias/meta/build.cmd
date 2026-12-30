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
if not exist out\galme.lib (
    lib /nologo /def:galme.def /machine:x86 /out:out\galme.lib || exit /b 1
)

cl /I..\..\msginc /nologo /c /O2 /Ob2 /J /Oy- /GS /Gy /GF /Zi /MD /W3 /D_CRT_NONSTDC_NO_DEPRECATE /Foout\galalias.obj /Fdout\vc142.pdb galalias.c || exit /b 1
link /nologo /DLL /DEF:galalias.def /OUT:out\galalias.dll /IMPLIB:out\galalias.lib ^
    /MAP:out\galalias.map /DEBUG /PDBALTPATH:galalias.pdb /OPT:REF /OPT:NOICF /DYNAMICBASE /NXCOMPAT /INCREMENTAL:NO /ORDER:@galalias.ord /MANIFEST:EMBED ^
    out\galalias.obj @galalias.rsp out\wgserver.lib out\galgsbl.lib out\galme.lib || exit /b 1
