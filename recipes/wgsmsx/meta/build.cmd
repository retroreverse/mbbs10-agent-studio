@echo off
setlocal
cd /d "%~dp0"
if not exist out mkdir out

if not defined VSCMD_VER (
    call "..\..\build_env.cmd" || exit /b 1
)

if not exist out\wgsutil.lib (
    lib /nologo /def:..\wgsutil\wgsutil.def /machine:x86 /out:out\wgsutil.lib || exit /b 1
)
cl /nologo /c /O2 /Oy- /Gy /GF /J /Zi /MT /W3 /EHsc /Foout\wgsmsx.obj /Fdout\vc144.pdb wgsmsx.cpp || exit /b 1
link /nologo /SUBSYSTEM:WINDOWS /OUT:out\wgsmsx.exe ^
    /MAP:out\wgsmsx.map /DEBUG /PDBALTPATH:wgsmsx.pdb /OPT:REF /OPT:NOICF /MANIFEST:EMBED ^
    out\wgsmsx.obj wgsmsx.res ^
    out\wgsutil.lib user32.lib comctl32.lib || exit /b 1
echo BUILD OK: out\wgsmsx.exe
