@echo off
setlocal
cd /d "%~dp0"
if not exist out mkdir out

if not defined VSCMD_VER call "%~dp0..\..\build_env.cmd" || exit /b 1


cl /I..\..\msginc /nologo /c /O2 /Ob2 /Oy- /GS /sdl /Gy /GF /J /GL /Z7 /MD /W3 /Foout\wgsmsgs.obj /Fdout\vc142.pdb wgsmsgs.c || exit /b 1
link /nologo /DLL /OUT:out\wgsmsgs.dll ^
    /MAP:out\wgsmsgs.map /DEBUG /PDBALTPATH:wgsmsgs.pdb /LTCG /OPT:NOREF /OPT:ICF /DYNAMICBASE /NXCOMPAT /INCREMENTAL:NO /MANIFEST:EMBED ^
    out\wgsmsgs.obj || exit /b 1
