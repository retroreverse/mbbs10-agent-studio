@echo off
setlocal
cd /d "%~dp0"
if not exist out mkdir out

if not defined MBBS_SDK_INC (
    echo [SKIP] setuphlp.exe requires MBBS v10 SDK headers ^(set MBBS_SDK_INC to enable^)
    exit /b 0
)

if not defined VSCMD_VER (
    call "..\..\build_env.cmd" || exit /b 1
)

if not exist out\wbtrv32.lib (
    lib /nologo /def:wbtrv32.def /machine:x86 /out:out\wbtrv32.lib || exit /b 1
)

cl /nologo /c /O2 /Ob2 /Oy- /GS /Gy /GF /J /Zi /MD /W3 /DGCWINNT /I. /FImsvc_compat.h /DWORLDGROUP /D__BUILDWGSERVER /DUSE_DEF_FILE /D_CRT_SECURE_NO_WARNINGS /D_CRT_NONSTDC_NO_WARNINGS /I..\..\msginc /I"%MBBS_SDK_INC%" /Foout\ /Fdout\vc142.pdb setuphlp.c setuphlp_gcomm.c || exit /b 1
rem Retain the static library import contract in the standalone build.
link /nologo ^
    /INCLUDE:__imp__DeregisterEventSource@4 /INCLUDE:__imp__RegisterEventSourceA@8 /INCLUDE:__imp__ReportEventA@36 ^
    /INCLUDE:__imp___getch /INCLUDE:__imp___splitpath /INCLUDE:__imp___strupr ^
    /INCLUDE:__imp__isprint /INCLUDE:__imp__strcpy_s /INCLUDE:__imp__strtok ^
    /INCLUDE:__imp___localtime64 /INCLUDE:__imp___time64 /INCLUDE:__imp__FileTimeToDosDateTime@12 ^
    /INCLUDE:__imp__FileTimeToLocalFileTime@8 /INCLUDE:__imp__FileTimeToSystemTime@8 /INCLUDE:__imp__FindClose@4 ^
    /INCLUDE:__imp__FindFirstFileA@8 /INCLUDE:__imp__FindNextFileA@8 /INCLUDE:__imp__FreeLibrary@4 ^
    /INCLUDE:__imp__GetConsoleScreenBufferInfo@8 /INCLUDE:__imp__GetCurrentDirectoryA@8 /INCLUDE:__imp__GetCurrentThread@0 ^
    /INCLUDE:__imp__GetLocalTime@4 /INCLUDE:__imp__GetModuleFileNameA@12 /INCLUDE:__imp__GetModuleHandleA@4 ^
    /INCLUDE:__imp__GetProcAddress@8 /INCLUDE:__imp__GetProcessHeap@0 /INCLUDE:__imp__GetThreadContext@8 ^
    /INCLUDE:__imp__IsBadCodePtr@4 /INCLUDE:__imp__IsBadReadPtr@8 /INCLUDE:__imp__IsBadStringPtrA@8 ^
    /INCLUDE:__imp__IsBadWritePtr@8 /INCLUDE:__imp__LoadLibraryA@4 /INCLUDE:__imp__SetConsoleCursorInfo@8 ^
    /INCLUDE:__imp__SetConsoleCursorPosition@8 /INCLUDE:__imp__SetFilePointer@16 /INCLUDE:__imp__Sleep@4 ^
    /INCLUDE:__imp__VirtualQuery@12 /INCLUDE:__imp__WriteConsoleOutputAttribute@20 /INCLUDE:__imp__WriteConsoleOutputCharacterA@20 ^
    /INCLUDE:__imp__WriteFile@20 /INCLUDE:__imp__lstrcatA@8 /INCLUDE:__imp__lstrcpyA@8 ^
    /INCLUDE:__imp__lstrcpynA@12 /INCLUDE:__imp__lstrlenA@4 /INCLUDE:__imp__MessageBeep@4 ^
    /INCLUDE:__imp__wsprintfA /INCLUDE:__imp__longjmp /INCLUDE:__imp__memcpy ^
    /INCLUDE:__imp__strchr ^
    /ORDER:@setuphlp.order /SUBSYSTEM:WINDOWS /OUT:out\setuphlp.exe ^
    /MAP:out\setuphlp.map /DEBUG /PDBALTPATH:setuphlp.pdb /OPT:REF /OPT:NOICF /DYNAMICBASE /NXCOMPAT /INCREMENTAL:NO /MANIFEST:EMBED ^
    /alternatename:_BTRCALL@28=_BTRCALL ^
    out\setuphlp.obj out\setuphlp_gcomm.obj out\wbtrv32.lib user32.lib advapi32.lib kernel32.lib || exit /b 1
echo BUILD OK: out\setuphlp.exe
