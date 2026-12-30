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
if not exist out\galchdir.lib (
    lib /nologo /def:galchdir.def /machine:x86 /out:out\galchdir.lib || exit /b 1
)
if not exist out\galmimeu.lib (
    lib /nologo /def:galmimeu.def /machine:x86 /out:out\galmimeu.lib || exit /b 1
)

cl /D_CRT_NONSTDC_NO_DEPRECATE /I..\..\msginc /nologo /c /O2 /Ob2 /J /Oy- /GS /Gy /GF /Zi /MD /W3 /Foout\ /Fdout\vc142.pdb /Gw inpoly.c || exit /b 1
cl /D_CRT_NONSTDC_NO_DEPRECATE /I..\..\msginc /nologo /c /O2 /Ob2 /J /Oy- /GS /Gy /GF /Zi /MD /W3 /Foout\ /Fdout\vc142.pdb galwebd.c || exit /b 1
rem Resolve these data and CRT imports before the object references.
link /INCLUDE:__imp__atoi /INCLUDE:__imp__usrnum /INCLUDE:__imp__usrptr /INCLUDE:__imp__lngtck ^
    /INCLUDE:__imp__input /INCLUDE:__imp__status /INCLUDE:__imp__shomal_hook /INCLUDE:__imp__vdasiz ^
    /INCLUDE:__imp__vdaptr /INCLUDE:__imp__vdatmp /INCLUDE:__imp__outbsz /INCLUDE:__imp__actdet ^
    /INCLUDE:__imp__whomon /INCLUDE:__imp__ftscope /INCLUDE:__imp__tcpipinf ^
    /nologo /DLL /DEF:galwebd.def /OUT:out\galwebd.dll /IMPLIB:out\galwebd.lib ^
    /MAP:out\galwebd.map /DEBUG /PDBALTPATH:galwebd.pdb /OPT:REF /OPT:NOICF /DYNAMICBASE /NXCOMPAT /INCREMENTAL:NO /ORDER:@galwebd.ord /MANIFEST:EMBED ^
    out\inpoly.obj out\galwebd.obj out\wgserver.lib out\galgsbl.lib out\galtcpip.lib out\galchdir.lib out\galmimeu.lib ws2_32.lib || exit /b 1
