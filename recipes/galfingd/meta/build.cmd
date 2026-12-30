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
if not exist out\galalias.lib (
    lib /nologo /def:galalias.def /machine:x86 /out:out\galalias.lib || exit /b 1
)

cl /I..\..\msginc /nologo /c /O2 /Ob2 /J /Oy- /GS /Gy /GF /Zi /MD /W3 /Foout\galfingd.obj /Fdout\vc142.pdb galfingd.c || exit /b 1
rem Resolve imported data before function thunks to preserve the R34 IAT order.
link /nologo /DLL /DEF:galfingd.def /OUT:out\galfingd.dll /IMPLIB:out\galfingd.lib ^
    /include:__imp__usaptr /include:__imp__uidxrf /include:__imp__nterms /include:__imp__usrnum ^
    /include:__imp__othusn /include:__imp__usrptr /include:__imp__input /include:__imp__margv ^
    /include:__imp__margc /include:__imp__status /include:__imp__vdaptr /include:__imp__outbsz ^
    /include:__imp__tcpipinf ^
    /MAP:out\galfingd.map /DEBUG /PDBALTPATH:galfingd.pdb /OPT:REF /OPT:NOICF /DYNAMICBASE /NXCOMPAT /INCREMENTAL:NO /ORDER:@galfingd.ord /MANIFEST:EMBED ^
    out\galfingd.obj out\wgserver.lib out\galgsbl.lib out\galtcpip.lib out\galalias.lib ws2_32.lib || exit /b 1
