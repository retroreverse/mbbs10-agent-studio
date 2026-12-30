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
if not exist out\galvdir.lib (
    lib /nologo /def:galvdir.def /machine:x86 /out:out\galvdir.lib || exit /b 1
)
if not exist out\galfil.lib (
    lib /nologo /def:galfil.def /machine:x86 /out:out\galfil.lib || exit /b 1
)

cl /I..\..\msginc /nologo /c /O2 /Ob2 /J /Oy- /GS /Gy /GF /Zi /MD /W3 /Foout\galftpd.obj /Fdout\vc142.pdb galftpd.c || exit /b 1
link /nologo @galftpd.rsp /DLL /DEF:galftpd.def /OUT:out\galftpd.dll /IMPLIB:out\galftpd.lib ^
    /MAP:out\galftpd.map /DEBUG /PDBALTPATH:galftpd.pdb /OPT:REF /OPT:NOICF /DYNAMICBASE /NXCOMPAT /INCREMENTAL:NO /ORDER:@galftpd.ord /MANIFEST:EMBED ^
    out\galftpd.obj out\wgserver.lib out\galgsbl.lib out\galtcpip.lib out\galtntd.lib out\galvdir.lib out\galfil.lib ws2_32.lib || exit /b 1
