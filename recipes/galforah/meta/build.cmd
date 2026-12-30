@echo off
setlocal
rem R34 comparison built and verified with Borland C++ 5.00.
cd /d "%~dp0"
if not exist out mkdir out
call "%~dp0..\..\build_bc5_env.cmd"
if errorlevel 1 (
    echo [SKIP] galforah: Borland C++ 5.0 ^(bcc32.exe^) not found. Install BC5 and set BC5=C:\BC5 to build.
    exit /b 0
)
set "BC5_INCLUDE=%BC5%\INCLUDE"
if defined BC5_SDK_INCLUDE set "BC5_INCLUDE=%BC5_INCLUDE%;%BC5_SDK_INCLUDE%"

if not exist out\wgserver.lib (
    "%BC5%\BIN\implib.exe" -c out\wgserver.lib wgserver.def >nul || exit /b 1
)
if not exist out\galacth.lib (
    "%BC5%\BIN\implib.exe" -c out\galacth.lib galacth.def >nul || exit /b 1
)
if not exist out\galme.lib (
    "%BC5%\BIN\implib.exe" -c out\galme.lib galme.def >nul || exit /b 1
)
if not exist out\galmsgah.lib (
    "%BC5%\BIN\implib.exe" -c out\galmsgah.lib galmsgah.def >nul || exit /b 1
)
if not exist out\galtext.lib (
    "%BC5%\BIN\implib.exe" -c out\galtext.lib galtext.def >nul || exit /b 1
)
if not exist out\galmsg.lib (
    "%BC5%\BIN\implib.exe" -c out\galmsg.lib galmsg.def >nul || exit /b 1
)
if not exist out\galgsbl.lib (
    "%BC5%\BIN\implib.exe" -c out\galgsbl.lib galgsbl.def >nul || exit /b 1
)

(
    echo -H- -tWM -3 -D_RTLDLL -DGCWINNT -DWORLDGROUP -d -K -c -k- -N- -a8 -Ob -Oe -Ot -Ol -Oc -Z -Om -g10 -wcln -w-sig -wucp -wpin -wdef -wnod -wuse -wamp -WCD -w-hid
    echo -I.;..\..\msginc;%BC5_INCLUDE%
    echo -nout
) > out\bcc.rsp
"%BC5%\BIN\bcc32.exe" @out\bcc.rsp galforah.cpp httpup.cpp forutil.cpp || exit /b 1
(
    echo -m -n -s -Tpd -c -w-inq -L%BC5%\LIB +
    echo c0d32.obj +
    echo out\galforah.obj +
    echo out\httpup.obj +
    echo out\forutil.obj, +
    echo out\galforah.DLL, +
    echo out\galforah.map, +
    echo cw32mti.lib import32.lib out\galacth.lib out\wgserver.lib out\galgsbl.lib out\galmsgah.lib out\galtext.lib out\galme.lib out\galmsg.lib, +
    echo galforah.def
) > out\link.rsp
"%BC5%\BIN\tlink32.exe" @out\link.rsp || exit /b 1
