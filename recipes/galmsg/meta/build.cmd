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
if not exist out\galme.lib (
    lib /nologo /def:galme.def /machine:x86 /out:out\galme.lib || exit /b 1
)
if not exist out\galtext.lib (
    lib /nologo /def:galtext.def /machine:x86 /out:out\galtext.lib || exit /b 1
)
if not exist out\galchdir.lib (
    lib /nologo /def:galchdir.def /machine:x86 /out:out\galchdir.lib || exit /b 1
)

cl /I..\..\msginc /nologo /D_CRT_NONSTDC_NO_DEPRECATE /c /O2 /Ob2 /Oy- /GS /Gy /GF /Zi /MD /W3 /D_CRT_SECURE_NO_WARNINGS /Foout\ /Fdout\vc142.pdb ^
    galmsg_util.c galmsg_eml.c galmsg_for.c galmsg_forcfg.c ^
    galmsg_cs.c galmsg_cseml.c || exit /b 1
cl /I..\..\msginc /nologo /D_CRT_NONSTDC_NO_DEPRECATE /c /O2 /Ob2 /Oy- /GS /Gy /GF /Gw /Zi /MD /W3 /D_CRT_SECURE_NO_WARNINGS /Foout\ /Fdout\vc142.pdb galmsg_csfor.c || exit /b 1
link /nologo @galmsg.rsp /DLL /DEF:galmsg.def /OUT:out\galmsg.dll /IMPLIB:out\galmsg.lib ^
    /MAP:out\galmsg.map /DEBUG /PDBALTPATH:galmsg.pdb /OPT:REF /OPT:NOICF /DYNAMICBASE /NXCOMPAT /INCREMENTAL:NO /ORDER:@galmsg.ord /MANIFEST:EMBED ^
    out\galmsg_util.obj out\galmsg_eml.obj out\galmsg_for.obj out\galmsg_forcfg.obj ^
    out\galmsg_cs.obj out\galmsg_cseml.obj out\galmsg_csfor.obj ^
    out\wgserver.lib out\galgsbl.lib out\galme.lib out\galtext.lib out\galchdir.lib || exit /b 1
