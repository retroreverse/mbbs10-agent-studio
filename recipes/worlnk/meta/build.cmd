@echo off
setlocal
cd /d "%~dp0"
if not exist out mkdir out

if not defined MBBS_SDK_INC (
    echo [SKIP] worlnk.dll requires MBBS v10 SDK headers ^(set MBBS_SDK_INC to enable^)
    exit /b 0
)

if not defined VSCMD_VER (
    call "..\..\build_env.cmd" || exit /b 1
)

for %%d in (wgserver galgsbl galsmb galme) do (
    if not exist out\%%d.lib lib /nologo /def:%%d.def /machine:x86 /out:out\%%d.lib || exit /b 1
)

cl /nologo /c /O2 /Ob2 /Oy- /GS /Gy /Gw /D_CRT_NONSTDC_NO_DEPRECATE /GF /J /Zi /MD /W3 /DGCWINNT /I. /FImsvc_compat.h /DUSE_DEF_FILE /D__BUILDWORLNK /D_CRT_SECURE_NO_WARNINGS /D_CRT_NONSTDC_NO_WARNINGS /I. /I..\..\msginc /I%MBBS_SDK_INC% /Foout\ /Fdout\vc144.pdb ^
    worvars.c worcomn.c worcore.c wordata.c wordns.c worxfr.c worext.c worlnk.c worlst.c worpage.c worsau.c worsch.c worscn.c wortrn.c worusr.c || exit /b 1
link /nologo @worlnk.rsp /DLL /alternatename:_worSysopPage=_worSavedPage /SUBSYSTEM:WINDOWS /BASE:0x10000000 /DEF:worlnk.def /OUT:out\worlnk.dll /IMPLIB:out\worlnk.lib ^
    /MAP:out\worlnk.map /DEBUG /PDBALTPATH:worlnk.pdb /ORDER:@worlnk.ord /OPT:REF /OPT:NOICF /DYNAMICBASE /NXCOMPAT /INCREMENTAL:NO /MANIFEST:EMBED ^
    out\worvars.obj out\worcomn.obj out\worcore.obj out\worlst.obj out\worext.obj out\worlnk.obj out\worsau.obj out\worpage.obj out\worsch.obj out\worscn.obj out\wordns.obj out\worxfr.obj out\worusr.obj out\wortrn.obj out\wordata.obj ^
    out\wgserver.lib out\galgsbl.lib out\galsmb.lib out\galme.lib MSVCRT.lib OLDNAMES.lib kernel32.lib || exit /b 1
echo BUILD OK: out\worlnk.dll
