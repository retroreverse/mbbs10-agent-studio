@echo off
setlocal
cd /d "%~dp0" || exit /b 1
if not exist out mkdir out
if not exist out exit /b 1
set "TEMP=%~dp0out"
set "TMP=%TEMP%"
if not defined VSCMD_VER call "%~dp0..\..\build_env.cmd" || exit /b 1
cl /I..\..\msginc /nologo /Bv /c /O2 /Oy- /Ob2 /GS /Gy /GF /Zi /MD /W3 /WX /TC /Foout\wgsappgo.obj /Fdout\wgsappgo-compile.pdb wgsappgo.c || exit /b 1
link /nologo /WX /SUBSYSTEM:WINDOWS /INCREMENTAL:NO /OPT:REF /OPT:NOICF /DYNAMICBASE /NXCOMPAT /INCREMENTAL:NO /MANIFEST:EMBED /INCLUDE:_field_conversions /INCLUDE:_audit_hook /INCLUDE:_explode_hook /INCLUDE:_remove_hook /DEBUG:FULL ^
    /OUT:out\wgsappgo.exe /MAP:out\wgsappgo.map /ORDER:@wgsappgo.ord out\wgsappgo.obj kernel32.lib user32.lib advapi32.lib || exit /b 1
