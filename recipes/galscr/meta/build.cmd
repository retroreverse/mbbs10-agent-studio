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

cl /I..\..\msginc /nologo /c /O2 /Ob2 /J /Oy- /GS /Gy /GF /Zi /MD /W3 /Foout\galscr.obj /Fdout\vc142.pdb galscr.c || exit /b 1
link /nologo @galscr.rsp /DLL /DEF:galscr.def /OUT:out\galscr.dll /IMPLIB:out\galscr.lib ^
    /MAP:out\galscr.map /DEBUG /PDBALTPATH:galscr.pdb /OPT:REF /OPT:NOICF /DYNAMICBASE /NXCOMPAT /INCREMENTAL:NO /ORDER:@galscr.ord /MANIFEST:EMBED ^
    out\galscr.obj out\wgserver.lib out\galgsbl.lib || exit /b 1
