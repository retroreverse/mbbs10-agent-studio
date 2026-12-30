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

cl /I..\..\msginc /nologo /c /O2 /Ob2 /J /Oy- /GS /Gy /GF /Zi /MD /W3 /Foout\galmhs.obj /Fdout\vc142.pdb galmhs.c || exit /b 1
link /nologo @galmhs.rsp /DLL /DEF:galmhs.def /OUT:out\galmhs.dll /IMPLIB:out\galmhs.lib ^
    /MAP:out\galmhs.map /DEBUG /PDBALTPATH:galmhs.pdb /OPT:REF /OPT:NOICF /DYNAMICBASE /NXCOMPAT /SAFESEH:NO /INCREMENTAL:NO /ORDER:@galmhs.ord /MANIFEST:EMBED ^
    out\galmhs.obj out\wgserver.lib out\galgsbl.lib out\galme.lib || exit /b 1
