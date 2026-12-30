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
if not exist out\galdns.lib (
    lib /nologo /def:galdns.def /machine:x86 /out:out\galdns.lib || exit /b 1
)

cl /I..\..\msginc /nologo /c /O2 /Ob2 /J /Oy- /GS /Gy /GF /Zi /MD /W3 /Foout\galfing.obj /Fdout\vc142.pdb galfing.c || exit /b 1
rem Resolve imported data before function thunks to preserve the R34 IAT order.
link /nologo /DLL /DEF:galfing.def /OUT:out\galfing.dll /IMPLIB:out\galfing.lib ^
    /include:__imp__usrnum /include:__imp__usrptr /include:__imp__lngtck /include:__imp__margv ^
    /include:__imp__margc /include:__imp__status /include:__imp__vdaptr /include:__imp__vdatmp ^
    /include:__imp__outbsz /include:__imp__actdet /include:__imp__ipaddr /include:__imp__rcvwin ^
    /include:__imp__sndact /include:__imp__dnsemg ^
    /MAP:out\galfing.map /DEBUG /PDBALTPATH:galfing.pdb /OPT:REF /OPT:NOICF /DYNAMICBASE /NXCOMPAT /INCREMENTAL:NO /ORDER:@galfing.ord /MANIFEST:EMBED ^
    out\galfing.obj out\wgserver.lib out\galgsbl.lib out\galtcpip.lib out\galdns.lib ws2_32.lib || exit /b 1
