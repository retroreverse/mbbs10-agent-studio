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

cl /I..\..\msginc /nologo /c /O2 /Ob2 /J /Oy- /GS /Gy /GF /Zi /MD /W3 /D_CRT_NONSTDC_NO_DEPRECATE /Foout\uinagent.obj /Fdout\vc142.pdb uinagent.c || exit /b 1
cl /I..\..\msginc /nologo /c /O2 /Ob2 /J /Oy- /GS /Gy /GF /Zi /MD /W3 /D_CRT_NONSTDC_NO_DEPRECATE /Foout\galuie.obj /Fdout\vc142.pdb galuie.c || exit /b 1
link /nologo /DLL /DEF:galuie.def /OUT:out\galuie.dll /IMPLIB:out\galuie.lib ^
    /MAP:out\galuie.map /DEBUG /PDBALTPATH:galuie.pdb /OPT:REF /OPT:NOICF /DYNAMICBASE /NXCOMPAT /INCREMENTAL:NO /ORDER:@galuie.ord /MANIFEST:EMBED ^
    out\uinagent.obj out\galuie.obj @galuie.rsp out\wgserver.lib out\galgsbl.lib || exit /b 1
