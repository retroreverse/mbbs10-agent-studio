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

cl /I..\..\msginc /nologo /c /O2 /Ob2 /J /Oy- /GS /Gy /GF /Zi /MD /W3 /D_CRT_NONSTDC_NO_DEPRECATE /Foout\tlcagent.obj /Fdout\vc142.pdb tlcagent.c || exit /b 1
cl /I..\..\msginc /nologo /c /O2 /Ob2 /J /Oy- /GS /Gy /GF /Zi /MD /W3 /D_CRT_NONSTDC_NO_DEPRECATE /Foout\galtlc.obj /Fdout\vc142.pdb galtlc.c || exit /b 1
cl /I..\..\msginc /nologo /c /O2 /Ob2 /J /Oy- /GS /Gy /GF /Zi /MD /W3 /D_CRT_NONSTDC_NO_DEPRECATE /Foout\tlcchat.obj /Fdout\vc142.pdb tlcchat.c || exit /b 1
link /nologo /DLL /DEF:galtlc.def /OUT:out\galtlc.dll /IMPLIB:out\galtlc.lib ^
    /MAP:out\galtlc.map /DEBUG /PDBALTPATH:galtlc.pdb /OPT:REF /OPT:NOICF /DYNAMICBASE /NXCOMPAT /INCREMENTAL:NO /ORDER:@galtlc.ord /MANIFEST:EMBED ^
    out\tlcagent.obj out\galtlc.obj out\tlcchat.obj @galtlc.rsp out\wgserver.lib out\galgsbl.lib out\galme.lib || exit /b 1
