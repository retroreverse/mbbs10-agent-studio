@echo off
setlocal
cd /d "%~dp0" || exit /b 1
if not exist out mkdir out
if not defined VSCMD_VER call "%~dp0..\..\build_env.cmd" || exit /b 1
if not exist out\wgserver.lib (
    lib /nologo /def:wgserver.def /machine:x86 /out:out\wgserver.lib || exit /b 1
)
cl /I..\..\msginc /nologo /c /O2 /Ob1 /Oi- /Oy- /GS /Gy /GF /Zi /MD /W3 /TC /Foout\galgsbl.obj /Fdout\vc142.pdb galgsbl.c || exit /b 1
link /nologo /DLL /DEF:galgsbl.def /OUT:out\galgsbl.dll /IMPLIB:out\galgsbl.lib ^
    /MAP:out\galgsbl.map /DEBUG /PDBALTPATH:galgsbl.pdb /OPT:REF /OPT:NOICF /DYNAMICBASE /NXCOMPAT /INCREMENTAL:NO /ORDER:@galgsbl.ord /MANIFEST:EMBED ^
    out\galgsbl.obj out\wgserver.lib kernel32.lib || exit /b 1
