@echo off
setlocal
cd /d "%~dp0"
if not exist out mkdir out

if not defined MBBS_SDK_INC (
    echo [SKIP] wgscolor.exe requires MBBS v10 SDK headers ^(set MBBS_SDK_INC to enable^)
    exit /b 0
)

if not defined VSCMD_VER (
    call "..\..\build_env.cmd" || exit /b 1
)

cl /nologo /c /O2 /Ob2 /Oy- /GS /Gy /GF /J /Zi /MD /W3 /DGCWINNT /D__BUILDWGSERVER /DUSE_DEF_FILE /D_CRT_SECURE_NO_WARNINGS /I"%MBBS_SDK_INC%" /Foout\ /Fdout\vc144.pdb wgscolor.c || exit /b 1
cl /nologo /c /Od /Ob0 /Oy- /GS /Gy /GF /J /Zi /MD /W3 /DGCWINNT /D__BUILDWGSERVER /DUSE_DEF_FILE /D_CRT_SECURE_NO_WARNINGS /I"%MBBS_SDK_INC%" /Foout\ /Fdout\vc144.pdb wgscolor_gcomm.c || exit /b 1
rem Retain the static library import contract in the standalone build.
link /nologo ^
    /INCLUDE:__imp__DeregisterEventSource@4 /INCLUDE:__imp__InitializeSecurityDescriptor@8 /INCLUDE:__imp__RegisterEventSourceA@8 ^
    /INCLUDE:__imp__ReportEventA@36 /INCLUDE:__imp__SetKernelObjectSecurity@12 /INCLUDE:__imp__SetSecurityDescriptorDacl@16 ^
    /INCLUDE:__imp__getc /INCLUDE:__imp___strupr /INCLUDE:__imp__isalnum ^
    /INCLUDE:__imp__tolower /INCLUDE:__imp___localtime64 /INCLUDE:__imp___time64 ^
    /INCLUDE:__imp__FileTimeToSystemTime@8 /INCLUDE:__imp__FreeLibrary@4 ^
    /INCLUDE:__imp__GetCurrentDirectoryA@8 /INCLUDE:__imp__GetCurrentThread@0 /INCLUDE:__imp__GetLocalTime@4 ^
    /INCLUDE:__imp__GetModuleFileNameA@12 /INCLUDE:__imp__GetProcAddress@8 /INCLUDE:__imp__GetProcessHeap@0 ^
    /INCLUDE:__imp__GetThreadContext@8 /INCLUDE:__imp__IsBadCodePtr@4 /INCLUDE:__imp__IsBadReadPtr@8 ^
    /INCLUDE:__imp__IsBadStringPtrA@8 /INCLUDE:__imp__IsBadWritePtr@8 /INCLUDE:__imp__LoadLibraryA@4 ^
    /INCLUDE:__imp__LocalAlloc@8 /INCLUDE:__imp__LocalFree@4 /INCLUDE:__imp__SetFilePointer@16 ^
    /INCLUDE:__imp__Sleep@4 /INCLUDE:__imp__VirtualQuery@12 /INCLUDE:__imp__WriteFile@20 ^
    /INCLUDE:__imp__lstrcatA@8 /INCLUDE:__imp__wsprintfA ^
    /INCLUDE:__imp__longjmp ^
    /ORDER:@wgscolor.order /SUBSYSTEM:CONSOLE /DEF:wgscolor.def /OUT:out\wgscolor.exe ^
    /MAP:out\wgscolor.map /DEBUG /PDBALTPATH:wgscolor.pdb /OPT:REF /OPT:NOICF /DYNAMICBASE /NXCOMPAT /INCREMENTAL:NO /MANIFEST:EMBED ^
    out\wgscolor.obj out\wgscolor_gcomm.obj user32.lib advapi32.lib kernel32.lib || exit /b 1
echo BUILD OK: out\wgscolor.exe
