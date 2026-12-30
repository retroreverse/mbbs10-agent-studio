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

cl /D_CRT_NONSTDC_NO_DEPRECATE /I..\..\msginc /nologo /c /O2 /Ob2 /J /Oy- /GS /Gy /GF /Zi /MD /W3 /Foout\ /Fdout\vc142.pdb galpnq.c pnqcs.c || exit /b 1
rem Resolve these data and CRT imports before the object references.
link /INCLUDE:__imp__atoi /INCLUDE:__imp__atol /INCLUDE:__imp__usrnum /INCLUDE:__imp__usrptr ^
    /INCLUDE:__imp__status /INCLUDE:__imp__vdaptr /INCLUDE:__imp__vdatmp ^
    /nologo /DLL /DEF:galpnq.def /OUT:out\galpnq.dll /IMPLIB:out\galpnq.lib ^
    /MAP:out\galpnq.map /DEBUG /PDBALTPATH:galpnq.pdb /OPT:REF /OPT:NOICF /DYNAMICBASE /NXCOMPAT /INCREMENTAL:NO /ORDER:@galpnq.ord /MANIFEST:EMBED ^
    out\galpnq.obj out\pnqcs.obj out\wgserver.lib out\galgsbl.lib out\galme.lib || exit /b 1
