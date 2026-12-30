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

cl /D_CRT_NONSTDC_NO_DEPRECATE /I..\..\msginc /nologo /c /O2 /Ob2 /J /Oy- /GS /Gy /GF /Zi /MD /W3 /Foout\galtxv.obj /Fdout\vc142.pdb galtxv.c || exit /b 1
link /SAFESEH:NO /nologo /DLL /DEF:galtxv.def /OUT:out\galtxv.dll /IMPLIB:out\galtxv.lib ^
    /MAP:out\galtxv.map /DEBUG /PDBALTPATH:galtxv.pdb /OPT:REF /OPT:NOICF /DYNAMICBASE /NXCOMPAT /INCREMENTAL:NO /ORDER:@galtxv.ord /MANIFEST:EMBED ^
    out\galtxv.obj out\wgserver.lib out\galgsbl.lib || exit /b 1
