@echo off
setlocal
cd /d "%~dp0"
if not exist out mkdir out

if not defined VSCMD_VER call "%~dp0..\..\build_env.cmd" || exit /b 1

if not exist out\wgserver.lib (
    lib /nologo /def:wgserver.def /machine:x86 /out:out\wgserver.lib || exit /b 1
)

cl /D_CRT_NONSTDC_NO_DEPRECATE /D_CRT_SECURE_NO_WARNINGS /I..\..\msginc /nologo /c /O2 /Ob2 /J /Oy- /GS /Gy /GF /Zi /MD /W3 /Foout\ /Fdout\vc142.pdb galsmb.c smbcmp.c smbinit.c smblock.c || exit /b 1
link /SAFESEH:NO /nologo /DLL /DEF:galsmb.def /OUT:out\galsmb.dll /IMPLIB:out\galsmb.lib ^
    /MAP:out\galsmb.map /DEBUG /PDBALTPATH:galsmb.pdb /OPT:REF /OPT:NOICF /DYNAMICBASE /NXCOMPAT /INCREMENTAL:NO /INCLUDE:___report_gsfailure /INCLUDE:@__security_check_cookie@4 /ORDER:@galsmb.ord /MANIFEST:EMBED ^
    out\galsmb.obj out\smbcmp.obj out\smblock.obj out\smbinit.obj out\wgserver.lib || exit /b 1
