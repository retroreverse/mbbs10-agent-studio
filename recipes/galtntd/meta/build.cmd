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

cl /I..\..\msginc /nologo /c /O2 /Ob2 /J /Oy- /GS /Gy /GF /Zi /MD /W3 /Foout\ /Fdout\vc142.pdb galtntd.c tnopts.c tnnames.c || exit /b 1
link /nologo /DLL /DEF:galtntd.def /OUT:out\galtntd.dll /IMPLIB:out\galtntd.lib ^
    /MAP:out\galtntd.map /DEBUG /PDBALTPATH:galtntd.pdb /OPT:REF /OPT:NOICF /DYNAMICBASE /NXCOMPAT /INCREMENTAL:NO /ORDER:@galtntd.ord /MANIFEST:EMBED ^
    out\galtntd.obj out\tnopts.obj out\tnnames.obj out\wgserver.lib out\galgsbl.lib out\galtcpip.lib ws2_32.lib || exit /b 1
