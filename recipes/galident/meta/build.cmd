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

cl /I..\..\msginc /nologo /c /O2 /Ob2 /J /Oy- /GS /Gy /GF /Zi /MD /W3 /Foout\galident.obj /Fdout\vc142.pdb galident.c || exit /b 1
rem Resolve imported data before function thunks to preserve the R34 IAT order.
link /nologo /DLL /DEF:galident.def /OUT:out\galident.dll /IMPLIB:out\galident.lib ^
    /include:__imp__usrnum /include:__imp__usrptr /include:__imp__input /include:__imp__status ^
    /include:__imp__vdaptr /include:__imp__vdatmp /include:__imp__outbsz /include:__imp__tcpipinf ^
    /include:__imp__sktunm ^
    /MAP:out\galident.map /DEBUG /PDBALTPATH:galident.pdb /OPT:REF /OPT:NOICF /DYNAMICBASE /NXCOMPAT /INCREMENTAL:NO /ORDER:@galident.ord /MANIFEST:EMBED ^
    out\galident.obj out\wgserver.lib out\galgsbl.lib out\galtcpip.lib out\galalias.lib ws2_32.lib || exit /b 1
