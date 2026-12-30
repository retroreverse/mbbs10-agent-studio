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
if not exist out\galtext.lib (
    lib /nologo /def:galtext.def /machine:x86 /out:out\galtext.lib || exit /b 1
)

cl /I..\..\msginc /nologo /c /O2 /Ob2 /J /Oy- /GS /Gy /Gw /GF /Zi /MD /W3 /D_CRT_SECURE_NO_WARNINGS /Foout\galme_hi.obj /Fdout\vc142.pdb galme_hi.c || exit /b 1
cl /I..\..\msginc /nologo /c /O2 /Ob2 /J /Oy- /GS /Gy /Gw /GF /Zi /MD /W3 /D_CRT_SECURE_NO_WARNINGS /Foout\galme_db.obj /Fdout\vc142.pdb galme_db.c || exit /b 1
cl /I..\..\msginc /nologo /c /O2 /Ob2 /J /Oy- /GS /Gy /Gw /GF /Zi /MD /W3 /D_CRT_SECURE_NO_WARNINGS /Foout\galme_req.obj /Fdout\vc142.pdb galme_req.c || exit /b 1
cl /I..\..\msginc /nologo /c /O2 /Ob2 /J /Oy- /GS /Gy /Gw /GF /Zi /MD /W3 /D_CRT_SECURE_NO_WARNINGS /Foout\galme_util.obj /Fdout\vc142.pdb galme_util.c || exit /b 1
cl /I..\..\msginc /nologo /c /O2 /Ob2 /J /Oy- /GS /Gy /Gw /GF /Zi /MD /W3 /D_CRT_SECURE_NO_WARNINGS /Foout\galme_thrs.obj /Fdout\vc142.pdb galme_thrs.c || exit /b 1
link /nologo @galme.rsp /DLL /DEF:galme.def /OUT:out\galme.dll /IMPLIB:out\galme.lib ^
    /MAP:out\galme.map /DEBUG /PDBALTPATH:galme.pdb /OPT:REF /OPT:NOICF /DYNAMICBASE /NXCOMPAT /SAFESEH:NO /INCREMENTAL:NO /ORDER:@galme.ord /MANIFEST:EMBED ^
    out\galme_hi.obj out\galme_db.obj out\galme_req.obj out\galme_util.obj out\galme_thrs.obj ^
    out\wgserver.lib out\galgsbl.lib out\galtext.lib || exit /b 1
