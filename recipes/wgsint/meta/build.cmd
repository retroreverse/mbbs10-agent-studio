@echo off
setlocal
cd /d "%~dp0"
if not exist out mkdir out

if not defined VSCMD_VER (
    call "..\..\build_env.cmd" || exit /b 1
)

if not exist out\wgsutil.lib (
    lib /nologo /def:wgsutil.def /machine:x86 /out:out\wgsutil.lib || exit /b 1
)
if not exist out\gcommlib.lib (
    lib /nologo /def:gcommlib.def /machine:x86 /out:out\gcommlib.lib || exit /b 1
)
if not exist out\wgsprv.lib (
    lib /nologo /def:wgsprv.def /machine:x86 /out:out\wgsprv.lib || exit /b 1
)
cl /nologo /c /O2 /Oy- /Gy /GF /Zi /MT /W3 /Foout\ /Fdout\vc144.pdb ^
    wgsint_btr.c wgsint_menu.c wgsint_mdf.c || exit /b 1
cl /nologo /c /O2 /Oy- /Gy /GF /Zi /MT /W3 /EHsc /Foout\wgsint_ui.obj /Fdout\vc144.pdb ^
    wgsint_ui.cpp || exit /b 1
link /nologo /SUBSYSTEM:WINDOWS /OUT:out\wgsint.exe ^
    /MAP:out\wgsint.map /DEBUG /PDBALTPATH:wgsint.pdb /OPT:REF /OPT:NOICF /MANIFEST:EMBED ^
    out\wgsint_btr.obj out\wgsint_menu.obj out\wgsint_mdf.obj out\wgsint_ui.obj wgsint.res ^
    out\wgsutil.lib out\gcommlib.lib out\wgsprv.lib ^
    user32.lib gdi32.lib advapi32.lib comctl32.lib || exit /b 1
