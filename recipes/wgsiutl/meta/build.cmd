@echo off
setlocal
rem R34 comparison built and verified with Borland C++ 5.00.
cd /d "%~dp0"
if not exist out mkdir out
if not exist out\link mkdir out\link || exit /b 1
call "%~dp0..\..\build_bc5_env.cmd"
if errorlevel 1 (
    echo [SKIP] wgsiutl: Borland C++ 5.0 ^(bcc32.exe^) not found. Install BC5 and set BC5=C:\BC5 to build.
    exit /b 0
)
set "BC5_INCLUDE=%BC5%\INCLUDE"
if defined BC5_SDK_INCLUDE set "BC5_INCLUDE=%BC5_INCLUDE%;%BC5_SDK_INCLUDE%"

rem Give the linker the project's ordered import declarations before application code.
bcc32 -c -tWC -nout -I%BC5_INCLUDE% -P imporder.h || exit /b 1
tlink32 -Tpe -ap -x -L%BC5%\LIB c0x32.obj out\imporder.obj,out\imporder.exe,,cw32.lib import32.lib || exit /b 1
out\imporder.exe imports.def out\imports.obj || exit /b 1



if not exist out\advapi32.lib (
    "%BC5%\BIN\implib.exe" -c out\advapi32.lib advapi32.def >nul || exit /b 1
)

"%BC5%\BIN\bcc32.exe" -H- -c -tWD -tWM -D_RTLDLL -d -K -k- -N- -a8 -Ob -Oe -Ot -Ol -Oc -Z -Om -g10 -wcln -w-sig -wucp -wpin -wdef -wnod -wuse -wamp -3 -nout -I.;..\..\msginc;%BC5_INCLUDE% wgsiutl.cpp wgsupd.cpp fileutil.cpp msgmrg.cpp addhelp.cpp cvtdata.cpp dateutil.cpp memutil.cpp lingo.cpp msgread.cpp strphase.cpp catastro.cpp console.cpp excep.cpp || exit /b 1

(
    echo c0d32.obj +
    echo out\imports.obj +
    echo out\wgsiutl.obj +
    echo out\wgsupd.obj +
    echo out\fileutil.obj +
    echo out\console.obj +
    echo out\addhelp.obj +
    echo out\lingo.obj +
    echo out\memutil.obj +
    echo out\excep.obj +
    echo out\dateutil.obj +
    echo out\catastro.obj +
    echo out\msgread.obj +
    echo out\msgmrg.obj +
    echo out\strphase.obj +
    echo out\cvtdata.obj
    echo out\link\wgsiutl.DLL
    echo out\wgsiutl.map
    echo out\advapi32.lib cw32mti.lib import32.lib
    echo wgsiutl.def
) > out\link.rsp

"%BC5%\BIN\tlink32.exe" -m -n -s -Tpd -c -w-inq -L%BC5%\LIB @out\link.rsp || exit /b 1
move /y out\link\wgsiutl.DLL out\wgsiutl.dll >nul || exit /b 1
