@echo off
setlocal
cd /d "%~dp0"
if not exist out mkdir out

if not defined VSCMD_VER call "%~dp0..\..\build_env.cmd" || exit /b 1

if not exist out\wgserver.lib (
    lib /nologo /def:wgserver.def /machine:x86 /out:out\wgserver.lib || exit /b 1
)

cl /I..\..\msginc /nologo /c /O2 /Ob2 /J /Oy- /GS /Gy /GF /Zi /MD /W3 /Foout\rtf.obj /Fdout\vc142.pdb rtf.c || exit /b 1
cl /I..\..\msginc /nologo /c /O2 /Ob2 /J /Oy- /GS /Gy /GF /Zi /MD /W3 /Foout\galtext.obj /Fdout\vc142.pdb galtext.c || exit /b 1
link /nologo /DLL /SAFESEH:NO /DEF:galtext.def /OUT:out\galtext.dll /IMPLIB:out\galtext.lib ^
    /MAP:out\galtext.map /DEBUG /PDBALTPATH:galtext.pdb /OPT:REF /OPT:NOICF /DYNAMICBASE /NXCOMPAT /INCREMENTAL:NO /ORDER:@galtext.ord /MANIFEST:EMBED ^
    out\rtf.obj out\galtext.obj out\wgserver.lib || exit /b 1
