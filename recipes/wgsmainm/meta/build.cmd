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

cl /D_CRT_NONSTDC_NO_DEPRECATE /I..\..\msginc /nologo /c /O2 /Ob2 /J /Oy- /GS /Gy /Gw /GF /Zi /MD /W3 /Foout\wgsmainm.obj /Fdout\vc142.pdb wgsmainm.c || exit /b 1
link /nologo /include:__imp__charsFDA /include:__imp__rtextFDA /include:__imp__prfbuf /include:__imp__usaptr /include:__imp__pagerouUid /include:__imp__pagesetUid /include:__imp__gpirouUid /include:__imp__spagesetUid /include:__imp__setPageIntRou /include:__imp__ignorePageRou /include:__imp__allowPageRou /include:__imp__defpgint /include:__imp__pageptr /include:__imp__menupg /include:__imp__mnubb /include:__imp__annohdl /include:__imp__annomem /include:__imp__sv /include:__imp__nterms /include:__imp__usrnum /include:__imp__usrptr /include:__imp__channel /include:__imp__vdasiz /include:__imp__vdatmp /include:__imp__tlcInvisRou /include:__imp__nreccl /include:__imp__recents /include:__imp__glbkey /include:__imp__glbkeyi /include:__imp__gdpbb /include:__imp__msysid /include:__imp__supappid /include:__imp__mrqsiz /include:__imp__mrqptr /include:__imp__rsptmp /include:__imp__dpkwvFDA /DLL /DEF:wgsmainm.def /OUT:out\wgsmainm.dll /IMPLIB:out\wgsmainm.lib ^
    /MAP:out\wgsmainm.map /DEBUG /PDBALTPATH:wgsmainm.pdb /OPT:REF /OPT:NOICF /DYNAMICBASE /NXCOMPAT /INCREMENTAL:NO /ORDER:@wgsmainm.ord /MANIFEST:EMBED ^
    out\wgsmainm.obj out\wgserver.lib out\galgsbl.lib || exit /b 1
