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

cl /D_CRT_NONSTDC_NO_DEPRECATE /I..\..\msginc /nologo /c /O2 /Ob2 /J /Oy- /GS /Gy /GF /Zi /MD /W3 /Foout\galmjd.obj /Fdout\vc142.pdb galmjd.c || exit /b 1
link /nologo /include:__imp__rtextFDA /include:__imp__clingo /include:__imp__languages /include:__imp__othuap /include:__imp__nterms /include:__imp__usrnum /include:__imp__othusn /include:__imp__usrptr /include:__imp__othusp /include:__imp__channel /include:__imp__input /include:__imp__margv /include:__imp__margc /include:__imp__status /include:__imp__numcat /include:__imp__vdaptr /include:__imp__outbsz /include:__imp__maxcat /include:__imp__actdet /include:__imp__rqdptr /include:__imp__mrqptr /include:__imp__greqid /include:__imp__rsptmp /include:__imp__namtmp /DLL /DEF:galmjd.def /OUT:out\galmjd.dll /IMPLIB:out\galmjd.lib ^
    /MAP:out\galmjd.map /DEBUG /PDBALTPATH:galmjd.pdb /OPT:REF /OPT:NOICF /DYNAMICBASE /NXCOMPAT /INCREMENTAL:NO /ORDER:@galmjd.ord /MANIFEST:EMBED ^
    out\galmjd.obj out\wgserver.lib out\galgsbl.lib || exit /b 1
