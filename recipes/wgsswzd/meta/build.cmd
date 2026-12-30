@echo off
setlocal
cd /d "%~dp0"
if not exist out mkdir out

if not defined MBBS_SDK_INC (
    echo [SKIP] wgsswzd.exe requires MBBS v10 SDK headers ^(set MBBS_SDK_INC to enable^)
    exit /b 0
)

if not defined VSCMD_VER (
    call "..\..\build_env.cmd" || exit /b 1
)

if not exist out\gcommlib.lib (
    lib /nologo /def:..\gcommlib\gcommlib.def /machine:x86 /out:out\gcommlib.lib || exit /b 1
)
if not exist out\wgsutil.lib (
    lib /nologo /def:..\wgsutil\wgsutil.def /machine:x86 /out:out\wgsutil.lib || exit /b 1
)
set "CFLAGS=/nologo /c /O2 /Oy- /Gy /GF /J /Zi /MD /W3 /EHsc /DGCWINNT /I%MBBS_SDK_INC%"
cl %CFLAGS% /Foout\ /Fdout\vc144.pdb wiz_account.cpp wiz_config.cpp wgsswzd.cpp || exit /b 1
link /nologo /SUBSYSTEM:WINDOWS /OUT:out\wgsswzd.exe ^
    /MAP:out\wgsswzd.map /DEBUG /PDBALTPATH:wgsswzd.pdb /OPT:REF /OPT:NOICF /MANIFEST:EMBED ^
    out\wiz_account.obj out\wiz_config.obj out\wgsswzd.obj wgsswzd.res ^
    out\gcommlib.lib out\wgsutil.lib wsock32.lib user32.lib gdi32.lib comctl32.lib || exit /b 1
echo BUILD OK: out\wgsswzd.exe
