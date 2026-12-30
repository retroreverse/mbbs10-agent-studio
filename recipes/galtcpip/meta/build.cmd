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
if not exist out\galmimeu.lib (
    lib /nologo /def:galmimeu.def /machine:x86 /out:out\galmimeu.lib || exit /b 1
)

cl /D_CRT_NONSTDC_NO_DEPRECATE /I..\..\msginc /nologo /c /O2 /Ob2 /J /Oy- /GS /Gy /GF /Zi /MD /W3 /Foout\ /Fdout\vc142.pdb filtcp.c galtcpip.c socklst.c || exit /b 1

rem Preserve import resolution order across object files. /ORDER controls code only.
link /nologo /DLL /DEF:galtcpip.def /OUT:out\galtcpip.dll /IMPLIB:out\galtcpip.lib ^
    /MAP:out\galtcpip.map /DEBUG /PDBALTPATH:galtcpip.pdb /OPT:REF /OPT:NOICF /DYNAMICBASE /NXCOMPAT /INCREMENTAL:NO /ORDER:@galtcpip.ord /MANIFEST:EMBED ^
    /INCLUDE:_alczer /INCLUDE:__imp__nterms /INCLUDE:__imp__usrnum /INCLUDE:__imp__hdlrst /INCLUDE:__imp__vdasiz /INCLUDE:__imp__vdatmp /INCLUDE:__imp__outbsz /INCLUDE:_alcrsz /INCLUDE:_galfree ^
    /INCLUDE:__imp__fclose /INCLUDE:__imp__ferror /INCLUDE:__imp__fopen /INCLUDE:__imp__fread /INCLUDE:__imp__fwrite /INCLUDE:__imp__fgets /INCLUDE:__imp____stdio_common_vsprintf ^
    out\filtcp.obj out\socklst.obj out\galtcpip.obj out\wgserver.lib out\galgsbl.lib out\galmimeu.lib ws2_32.lib kernel32.lib user32.lib || exit /b 1
