@echo off
setlocal
cd /d "%~dp0"
if not exist out mkdir out

if not defined VSCMD_VER call "%~dp0..\..\build_env.cmd" || exit /b 1

if not exist out\gdi32.lib (
    lib /nologo /def:gdi32.def /machine:x86 /out:out\gdi32.lib || exit /b 1
)
if not exist out\comdlg32.lib (
    lib /nologo /def:comdlg32.def /machine:x86 /out:out\comdlg32.lib || exit /b 1
)
if not exist out\winspool.drv.lib (
    lib /nologo /def:winspool.drv.def /machine:x86 /out:out\winspool.drv.lib || exit /b 1
)
if not exist out\advapi32.lib (
    lib /nologo /def:advapi32.def /machine:x86 /out:out\advapi32.lib || exit /b 1
)
if not exist out\shell32.lib (
    lib /nologo /def:shell32.def /machine:x86 /out:out\shell32.lib || exit /b 1
)
if not exist out\comctl32.lib (
    lib /nologo /def:comctl32.def /machine:x86 /out:out\comctl32.lib || exit /b 1
)

cl /I..\..\msginc /nologo /c /O2 /Oy- /GS /Gy /GF /Zi /MD /W3 /EHsc /Foout\wgsutil.obj /Fdout\vc142.pdb wgsutil.cpp || exit /b 1
link /nologo /DLL /DEF:wgsutil.def /OUT:out\wgsutil.dll /IMPLIB:out\wgsutil.lib ^
    /MAP:out\wgsutil.map /DEBUG /PDBALTPATH:wgsutil.pdb /OPT:REF /OPT:NOICF /MANIFEST:EMBED ^
    out\wgsutil.obj out\gdi32.lib out\comdlg32.lib out\winspool.drv.lib out\advapi32.lib out\shell32.lib out\comctl32.lib user32.lib || exit /b 1
