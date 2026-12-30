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
if not exist out\galme.lib (
    lib /nologo /def:galme.def /machine:x86 /out:out\galme.lib || exit /b 1
)
if not exist out\galsmtp.lib (
    lib /nologo /def:galsmtp.def /machine:x86 /out:out\galsmtp.lib || exit /b 1
)
if not exist out\galmimeu.lib (
    lib /nologo /def:galmimeu.def /machine:x86 /out:out\galmimeu.lib || exit /b 1
)
if not exist out\galdns.lib (
    lib /nologo /def:galdns.def /machine:x86 /out:out\galdns.lib || exit /b 1
)
if not exist out\galalias.lib (
    lib /nologo /def:galalias.def /machine:x86 /out:out\galalias.lib || exit /b 1
)

cl /D_CRT_NONSTDC_NO_DEPRECATE /I..\..\msginc /nologo /c /O2 /Ob2 /J /Oy- /GS /Gy /GF /Zi /MD /W3 /Foout\ /Fdout\vc142.pdb md5.c galpop3.c pop3log.c || exit /b 1

rem Preserve import resolution order across object files. /ORDER controls code only.
link /nologo /DLL /DEF:galpop3.def /OUT:out\galpop3.dll /IMPLIB:out\galpop3.lib ^
    /MAP:out\galpop3.map /DEBUG /PDBALTPATH:galpop3.pdb /OPT:REF /OPT:NOICF /DYNAMICBASE /NXCOMPAT /INCREMENTAL:NO /INCLUDE:_memset /ORDER:@galpop3.ord /MANIFEST:EMBED ^
    /INCLUDE:__imp__prfbuf /INCLUDE:__imp__othuap /INCLUDE:__imp__accbb /INCLUDE:__imp__usrnum /INCLUDE:__imp__usrptr /INCLUDE:__imp__status /INCLUDE:__imp__vdasiz /INCLUDE:__imp__vdaptr /INCLUDE:__imp__vdatmp /INCLUDE:__imp__outbsz ^
    /INCLUDE:__imp___txtlen /INCLUDE:__imp__smtihst /INCLUDE:__imp____stdio_common_vsprintf /INCLUDE:__imp__atoi ^
    out\md5.obj out\galpop3.obj out\pop3log.obj out\wgserver.lib out\galgsbl.lib out\galtcpip.lib out\galme.lib out\galsmtp.lib out\galmimeu.lib out\galdns.lib out\galalias.lib ws2_32.lib || exit /b 1
