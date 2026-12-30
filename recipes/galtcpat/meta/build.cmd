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
if not exist out\galdns.lib (
    lib /nologo /def:galdns.def /machine:x86 /out:out\galdns.lib || exit /b 1
)

cl /I..\..\msginc /nologo /c /O2 /Ob2 /J /Oy- /GS /Gy /GF /Zi /MD /W3 /Foout\galtcpat.obj /Fdout\vc142.pdb galtcpat.c || exit /b 1
link /nologo /DLL @galtcpat.rsp /DEF:galtcpat.def /OUT:out\galtcpat.dll /IMPLIB:out\galtcpat.lib ^
    /MAP:out\galtcpat.map /DEBUG /PDBALTPATH:galtcpat.pdb /OPT:REF /OPT:NOICF /DYNAMICBASE /NXCOMPAT /INCREMENTAL:NO /ORDER:@galtcpat.ord /MANIFEST:EMBED ^
    out\galtcpat.obj out\wgserver.lib out\galgsbl.lib out\galtcpip.lib out\galtntd.lib out\galdns.lib ws2_32.lib || exit /b 1
