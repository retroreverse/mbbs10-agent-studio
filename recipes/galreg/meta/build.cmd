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

cl /I..\..\msginc /nologo /c /O2 /Ob2 /J /Oy- /GS /Gy /GF /Zi /MD /W3 /Foout\ /Fdout\vc142.pdb galregis.c galreg.c || exit /b 1
link /INCLUDE:__imp__shortFDA /INCLUDE:__imp__rtextFDA /INCLUDE:__imp__usaptr /INCLUDE:__imp__rsptmp /INCLUDE:__imp__namtmp /nologo /DLL /DEF:galreg.def /OUT:out\galreg.dll /IMPLIB:out\galreg.lib ^
    /MAP:out\galreg.map /DEBUG /PDBALTPATH:galreg.pdb /OPT:REF /OPT:NOICF /DYNAMICBASE /NXCOMPAT /INCREMENTAL:NO /ORDER:@galreg.ord /MANIFEST:EMBED ^
    out\galregis.obj out\galreg.obj out\wgserver.lib out\galgsbl.lib || exit /b 1
