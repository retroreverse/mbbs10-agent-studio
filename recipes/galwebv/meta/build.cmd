@echo off
setlocal
rem R34 comparison built and verified with Borland C++ 5.01.
cd /d "%~dp0"
if not exist out mkdir out
if not exist out\link mkdir out\link || exit /b 1
call "%~dp0..\..\build_bc5_env.cmd"
if errorlevel 1 (
    echo [SKIP] galwebv: Borland C++ 5.0 ^(bcc32.exe^) not found. Install BC5 and set BC5=C:\BC5 to build.
    exit /b 0
)
set "BC5_INCLUDE=%BC5%\INCLUDE"
if defined BC5_SDK_INCLUDE set "BC5_INCLUDE=%BC5_INCLUDE%;%BC5_SDK_INCLUDE%"

rem Give the linker the project's ordered import declarations before application code.
bcc32 -c -tWC -nout -I%BC5_INCLUDE% -P imporder.h || exit /b 1
tlink32 -Tpe -ap -x -L%BC5%\LIB c0x32.obj out\imporder.obj,out\imporder.exe,,cw32.lib import32.lib || exit /b 1
out\imporder.exe imports.def out\imports.obj || exit /b 1



if not exist out\wgserver.lib (
    "%BC5%\BIN\implib.exe" -c out\wgserver.lib wgserver.def >nul || exit /b 1
)
if not exist out\galacth.lib (
    "%BC5%\BIN\implib.exe" -c out\galacth.lib galacth.def >nul || exit /b 1
)
if not exist out\ttivid.lib (
    "%BC5%\BIN\implib.exe" -c out\ttivid.lib ttivid.def >nul || exit /b 1
)
if not exist out\galwebd.lib (
    "%BC5%\BIN\implib.exe" -c out\galwebd.lib galwebd.def >nul || exit /b 1
)
if not exist out\wgswcvod.lib (
    "%BC5%\BIN\implib.exe" -c out\wgswcvod.lib wgswcvod.def >nul || exit /b 1
)

"%BC5%\BIN\bcc32.exe" -H- -c -tWD -tWM -D_RTLDLL -d- -K -k- -N- -a8 -Ob -Oe -Ot -Ol -Oc -Z -Om -g10 -wcln -w-sig -wucp -wpin -wdef -wnod -wuse -wamp -3 -Jgd -nout -I.;..\..\msginc;%BC5_INCLUDE% galwebv.cpp || exit /b 1
"%BC5%\BIN\bcc32.exe" -H- -c -tWD -tWM -D_RTLDLL -d -K -k- -N- -a8 -Ob -Oe -Ot -Ol -Oc -Z -Om -g10 -wcln -w-sig -wucp -wpin -wdef -wnod -wuse -wamp -3 -Jg -nout -I.;..\..\msginc;%BC5_INCLUDE% webvopt.cpp || exit /b 1
"%BC5%\BIN\bcc32.exe" -H- -c -tWD -tWM -D_RTLDLL -d -K -k- -N- -a8 -Ob -Oe -Ot -Ol -Oc -Z -Om -g10 -wcln -w-sig -wucp -wpin -wdef -wnod -wuse -wamp -3 -Jgd -nout -I.;..\..\msginc;%BC5_INCLUDE% ipexcl.cpp || exit /b 1
"%BC5%\BIN\bcc32.exe" -H- -c -tWD -tWM -D_RTLDLL -d -K -k- -N- -a8 -Ob -Oe -Ot -Ol -Oc -Z -Om -g10 -wcln -w-sig -wucp -wpin -wdef -wnod -wuse -wamp -3 -Jg -nout -I.;..\..\msginc;%BC5_INCLUDE% bstring.cpp || exit /b 1
(
    echo -m -M -n -s -Tpd -c -w-inq -L%BC5%\LIB +
    echo P:\LIB\c0d32.obj +
    echo out\imports.obj +
    echo out\galwebv.obj +
    echo out\webvopt.obj +
    echo out\ipexcl.obj +
    echo out\bstring.obj, +
    echo out\link\galwebv.DLL, +
    echo out\galwebv.map, +
    echo out\galacth.lib out\galwebd.lib out\ttivid.lib out\wgserver.lib out\wgswcvod.lib cw32mti.lib import32.lib, +
    echo galwebv.def
) > out\link.rsp
"%BC5%\BIN\tlink32.exe" @out\link.rsp || exit /b 1
move /y out\link\galwebv.DLL out\galwebv.dll >nul || exit /b 1
