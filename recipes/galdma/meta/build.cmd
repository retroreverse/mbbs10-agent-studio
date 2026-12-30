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
if not exist out\galtcpip.lib (
    lib /nologo /def:galtcpip.def /machine:x86 /out:out\galtcpip.lib || exit /b 1
)

cl /I..\..\msginc /nologo /c /O2 /Ob2 /J /Oy- /GS /Gy /GF /Zi /MD /W3 /D_USE_32BIT_TIME_T /Foout\galdma.obj /Fdout\vc142.pdb galdma.c || exit /b 1
link /nologo @galdma.rsp /DLL /DEF:galdma.def /OUT:out\galdma.dll /IMPLIB:out\galdma.lib ^
    /MAP:out\galdma.map /DEBUG /PDBALTPATH:galdma.pdb /OPT:REF /OPT:NOICF /DYNAMICBASE /NXCOMPAT /INCREMENTAL:NO /ORDER:@galdma.ord /MANIFEST:EMBED ^
    out\galdma.obj out\wgserver.lib out\galgsbl.lib out\galtcpip.lib ws2_32.lib || exit /b 1
