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

cl /D_CRT_NONSTDC_NO_DEPRECATE /I..\..\msginc /nologo /c /O2 /Ob2 /J /Oy- /GS /Gy /GF /Zi /MD /W3 /Foout\galdns.obj /Fdout\vc142.pdb galdns.c || exit /b 1
link /INCLUDE:__imp__usrnum /INCLUDE:__imp__usrptr /INCLUDE:__imp__margv /INCLUDE:__imp__margc /INCLUDE:__imp__vdaptr /nologo /DLL /DEF:galdns.def /OUT:out\galdns.dll /IMPLIB:out\galdns.lib ^
    /MAP:out\galdns.map /DEBUG /PDBALTPATH:galdns.pdb /OPT:REF /OPT:NOICF /DYNAMICBASE /NXCOMPAT /INCREMENTAL:NO /ORDER:@galdns.ord /MANIFEST:EMBED ^
    out\galdns.obj out\wgserver.lib out\galgsbl.lib out\galtcpip.lib ws2_32.lib || exit /b 1
