@echo off
setlocal
cd /d "%~dp0"
if not exist out mkdir out

if not defined MBBS_SDK_INC (
    echo [SKIP] wgscnf.exe requires MBBS v10 SDK headers ^(set MBBS_SDK_INC to enable^)
    exit /b 0
)

if not defined VSCMD_VER (
    call "..\..\build_env.cmd" || exit /b 1
)

if not exist out\gcommlib.lib (
    lib /nologo /def:..\gcommlib\gcommlib.def /machine:x86 /out:out\gcommlib.lib || exit /b 1
)
if not exist out\wgsutil.lib (
    lib /nologo /def:wgsutil.def /machine:x86 /out:out\wgsutil.lib || exit /b 1
)
set "CFLAGS=/nologo /c /MT /O2 /Gy /GF /J /Zi /W3 /EHsc /DWIN32 /DNDEBUG /D_WINDOWS /D_MBCS /DGCWINNT /I%MBBS_SDK_INC%"
cl %CFLAGS% /Foout\ /Fdout\vc144.pdb ^
    regutil.cpp cstrutil.cpp fileutil.cpp anychg.cpp option.cpp treedata.cpp edtoff.cpp ^
    levels.cpp cnf.cpp dialogs.cpp optcontrols.cpp cnfdoc.cpp report.cpp wgscnf.cpp || exit /b 1
link /nologo /SUBSYSTEM:WINDOWS /OUT:out\wgscnf.exe ^
    /MAP:out\wgscnf.map /DEBUG /PDBALTPATH:wgscnf.pdb /OPT:REF /OPT:NOICF /MANIFEST:EMBED ^
    out\regutil.obj out\cstrutil.obj out\fileutil.obj out\anychg.obj out\option.obj ^
    out\treedata.obj out\edtoff.obj out\levels.obj out\cnf.obj out\dialogs.obj ^
    out\optcontrols.obj out\cnfdoc.obj out\report.obj out\wgscnf.obj wgscnf.res ^
    out\gcommlib.lib out\wgsutil.lib ^
    kernel32.lib user32.lib gdi32.lib comdlg32.lib advapi32.lib comctl32.lib shell32.lib || exit /b 1
echo BUILD OK: out\wgscnf.exe
