@echo off
setlocal
cd /d "%~dp0"
if not exist out mkdir out

if not defined VSCMD_VER call "%~dp0..\..\build_env.cmd" || exit /b 1

if not exist out\wgserver.lib (
    lib /nologo /def:wgserver.def /machine:x86 /out:out\wgserver.lib || exit /b 1
)
if not exist out\wgsmainm.lib (
    lib /nologo /def:wgsmainm.def /machine:x86 /out:out\wgsmainm.lib || exit /b 1
)

cl /I..\..\msginc /nologo /c /O2 /Ob2 /Oy- /GS /Gy /GF /J /Zi /MD /W3 /Foout\wgsmed.obj /Fdout\vc142.pdb wgsmed.c || exit /b 1
link /nologo @wgsmed.rsp /DLL /OUT:out\wgsmed.dll ^
    /MAP:out\wgsmed.map /DEBUG /PDBALTPATH:wgsmed.pdb /OPT:REF /OPT:NOICF /DYNAMICBASE /NXCOMPAT /INCREMENTAL:NO /ORDER:@wgsmed.ord /MANIFEST:EMBED ^
    out\wgsmed.obj out\wgserver.lib out\wgsmainm.lib || exit /b 1
