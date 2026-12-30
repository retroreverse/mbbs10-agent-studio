@echo off
setlocal
cd /d "%~dp0"
if not exist out mkdir out

if not defined VSCMD_VER call "%~dp0..\..\build_env.cmd" || exit /b 1

if not exist out\wgserver.lib (
    lib /nologo /def:wgserver.def /machine:x86 /out:out\wgserver.lib || exit /b 1
)

cl /I..\..\msginc /nologo /c /O2 /Ob2 /J /Oy- /GS /Gy /GF /Zi /MD /W3 /Foout\wgsuext.obj /Fdout\vc142.pdb wgsuext.c || exit /b 1
link /nologo /SAFESEH:NO /DLL /DEF:wgsuext.def /OUT:out\wgsuext.dll /IMPLIB:out\wgsuext.lib ^
    /MAP:out\wgsuext.map /DEBUG /PDBALTPATH:wgsuext.pdb /OPT:REF /OPT:NOICF /DYNAMICBASE /NXCOMPAT /INCREMENTAL:NO /ORDER:@wgsuext.ord /MANIFEST:EMBED ^
    out\wgsuext.obj out\wgserver.lib || exit /b 1
