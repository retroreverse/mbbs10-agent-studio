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
if not exist out\galtntd.lib (
    lib /nologo /def:galtntd.def /machine:x86 /out:out\galtntd.lib || exit /b 1
)
if not exist out\galchdir.lib (
    lib /nologo /def:galchdir.def /machine:x86 /out:out\galchdir.lib || exit /b 1
)
if not exist out\galdns.lib (
    lib /nologo /def:galdns.def /machine:x86 /out:out\galdns.lib || exit /b 1
)
if not exist out\galalias.lib (
    lib /nologo /def:galalias.def /machine:x86 /out:out\galalias.lib || exit /b 1
)

cl /I..\..\msginc /nologo /c /O2 /Ob2 /Oy- /GS /Gy /GF /J /Zi /MD /W3 /D_CRT_NONSTDC_NO_DEPRECATE /DSBBUFSIZ=8 /Foout\galftp.obj /Fdout\vc142.pdb galftp.c || exit /b 1
link /nologo /DLL /DEF:galftp.def /OUT:out\galftp.dll /IMPLIB:out\galftp.lib ^
    /MAP:out\galftp.map /DEBUG /PDBALTPATH:galftp.pdb /OPT:REF /OPT:NOICF /DYNAMICBASE /NXCOMPAT /INCREMENTAL:NO /ORDER:@galftp.ord /MANIFEST:EMBED ^
    out\galftp.obj @galftp.rsp out\wgserver.lib out\galgsbl.lib out\galtcpip.lib out\galtntd.lib out\galchdir.lib out\galdns.lib out\galalias.lib ws2_32.lib || exit /b 1
