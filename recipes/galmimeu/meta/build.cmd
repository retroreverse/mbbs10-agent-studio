@echo off
setlocal
cd /d "%~dp0"
if not exist out mkdir out

if not defined VSCMD_VER call "%~dp0..\..\build_env.cmd" || exit /b 1

if not exist out\wgserver.lib (
    lib /nologo /def:wgserver.def /machine:x86 /out:out\wgserver.lib || exit /b 1
)

cl /I..\..\msginc /nologo /c /O2 /Ob2 /J /Oy- /GS /Gy /GF /Zi /MD /W3 /Zc:inline /Foout\ /Fdout\vc142.pdb base64.c galmimeu.c query.c || exit /b 1
link /nologo /DLL /DEF:galmimeu.def /OUT:out\galmimeu.dll /IMPLIB:out\galmimeu.lib ^
    /MAP:out\galmimeu.map /DEBUG /PDBALTPATH:galmimeu.pdb /OPT:NOREF /OPT:NOICF /DYNAMICBASE /NXCOMPAT /INCREMENTAL:NO /ORDER:@galmimeu.ord /MANIFEST:EMBED ^
    out\base64.obj out\galmimeu.obj out\query.obj out\wgserver.lib || exit /b 1
