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

cl /I..\..\msginc /nologo /c /O2 /Ob2 /J /Oy- /GS /Gy /GF /Zi /MD /W3 /Foout\ /Fdout\vc142.pdb fsechi.c wgsfse.c || exit /b 1
link /nologo @wgsfse.rsp /DLL /DEF:wgsfse.def /OUT:out\wgsfse.dll /IMPLIB:out\wgsfse.lib ^
    /MAP:out\wgsfse.map /DEBUG /PDBALTPATH:wgsfse.pdb /OPT:REF /OPT:NOICF /DYNAMICBASE /NXCOMPAT /SAFESEH:NO /INCREMENTAL:NO /ORDER:@wgsfse.ord /MANIFEST:EMBED ^
    out\fsechi.obj out\wgsfse.obj out\wgserver.lib out\galgsbl.lib || exit /b 1
