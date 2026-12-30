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
if not exist out\galalias.lib (
    lib /nologo /def:galalias.def /machine:x86 /out:out\galalias.lib || exit /b 1
)

cl /I..\..\msginc /nologo /c /O2 /Ob2 /J /Oy- /GS /Gy /GF /Zi /MD /W3 /Foout\ /Fdout\vc142.pdb galirc.c galirccs.c irccmds.c || exit /b 1
link /nologo @galirc.rsp /DLL /DEF:galirc.def /OUT:out\galirc.dll /IMPLIB:out\galirc.lib ^
    /MAP:out\galirc.map /DEBUG /PDBALTPATH:galirc.pdb /OPT:REF /OPT:NOICF /DYNAMICBASE /NXCOMPAT /INCREMENTAL:NO /ORDER:@galirc.ord /MANIFEST:EMBED ^
    out\galirc.obj out\galirccs.obj out\irccmds.obj out\wgserver.lib out\galgsbl.lib out\galtcpip.lib out\galdns.lib out\galalias.lib ws2_32.lib || exit /b 1
