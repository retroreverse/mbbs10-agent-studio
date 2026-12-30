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

cl /I..\..\msginc /nologo /c /O2 /Ob2 /J /Oy- /GS /Gy /Gw /GF /Zi /FS /MD /W3 /Foout\ /Fdout\vc142.pdb ^
    galfil_data.c galfil_core.c galfil_cs.c galfil_fsd.c galfilm.c galfil_rsv.c || exit /b 1
link /nologo @galfil.rsp /DLL /DEF:galfil.def /OUT:out\galfil.dll /IMPLIB:out\galfil.lib ^
    /MAP:out\galfil.map /DEBUG /PDBALTPATH:galfil.pdb /OPT:REF /OPT:NOICF /DYNAMICBASE /NXCOMPAT /INCREMENTAL:NO /INCLUDE:_strchr /INCLUDE:_memmove /INCLUDE:_memset /INCLUDE:_strstr /INCLUDE:_memcpy /INCLUDE:_agent_procs /ORDER:@galfil.ord /MANIFEST:EMBED ^
    out\galfil_data.obj out\galfil_core.obj out\galfil_cs.obj out\galfil_fsd.obj out\galfilm.obj out\galfil_rsv.obj ^
    out\wgserver.lib out\galgsbl.lib || exit /b 1
