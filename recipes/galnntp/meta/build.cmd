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
if not exist out\galdns.lib (
    lib /nologo /def:galdns.def /machine:x86 /out:out\galdns.lib || exit /b 1
)
if not exist out\galme.lib (
    lib /nologo /def:galme.def /machine:x86 /out:out\galme.lib || exit /b 1
)
if not exist out\galtcpip.lib (
    lib /nologo /def:galtcpip.def /machine:x86 /out:out\galtcpip.lib || exit /b 1
)
if not exist out\galsmtp.lib (
    lib /nologo /def:galsmtp.def /machine:x86 /out:out\galsmtp.lib || exit /b 1
)
if not exist out\galalias.lib (
    lib /nologo /def:galalias.def /machine:x86 /out:out\galalias.lib || exit /b 1
)

cl /I..\..\msginc /nologo /D_CRT_NONSTDC_NO_DEPRECATE /c /O2 /Ob2 /Oy- /GS /Gy /GF /J /Zi /MD /W3 /Foout\ /Fdout\vc142.pdb galnntpd.c galnntp.c nnthook.c nntutil.c || exit /b 1
link /nologo @galnntp.rsp /DLL /DEF:galnntp.def /OUT:out\galnntp.dll /IMPLIB:out\galnntp.lib ^
    /MAP:out\galnntp.map /DEBUG /PDBALTPATH:galnntp.pdb /OPT:REF /OPT:NOICF /DYNAMICBASE /NXCOMPAT /INCREMENTAL:NO /ORDER:@galnntp.ord /MANIFEST:EMBED ^
    out\galnntpd.obj out\galnntp.obj out\nnthook.obj out\nntutil.obj out\wgserver.lib out\galgsbl.lib out\galdns.lib out\galme.lib out\galtcpip.lib out\galsmtp.lib out\galalias.lib ws2_32.lib || exit /b 1
