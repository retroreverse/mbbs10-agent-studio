@echo off
setlocal
rem R34 comparison built and verified with Borland C++ 5.00.
cd /d "%~dp0"
if not exist out mkdir out
call "%~dp0..\..\build_bc5_env.cmd"
if errorlevel 1 (
    echo [SKIP] galacth: Borland C++ 5.0 ^(bcc32.exe^) not found. Install BC5 and set BC5=C:\BC5 to build.
    exit /b 0
)
set "BC5_INCLUDE=%BC5%\INCLUDE"
if defined BC5_SDK_INCLUDE set "BC5_INCLUDE=%BC5_INCLUDE%;%BC5_SDK_INCLUDE%"

if not exist out\wgserver.lib (
    "%BC5%\BIN\implib.exe" -c out\wgserver.lib wgserver.def >nul || exit /b 1
)
if not exist out\galgsbl.lib (
    "%BC5%\BIN\implib.exe" -c out\galgsbl.lib galgsbl.def >nul || exit /b 1
)
if not exist out\galmimeu.lib (
    "%BC5%\BIN\implib.exe" -c out\galmimeu.lib galmimeu.def >nul || exit /b 1
)

(
    echo -H- -tWM -3 -D_RTLDLL -DGCWINNT -DWORLDGROUP -d -K -c -k- -N- -a8 -Ob -Oe -Ot -Ol -Oc -Z -Om -g10 -wcln -w-sig -wucp -wpin -wdef -wnod -wuse -wamp -D_RWSTDDLL -D__BUILDACTH -w-aus
    echo -I.;..\..\msginc;%BC5_INCLUDE%
    echo -nout
) > out\bcc.rsp
"%BC5%\BIN\bcc32.exe" @out\bcc.rsp acthutl.cpp dnf.cpp galacth.cpp parmbase.cpp parmmgr.cpp parmmlt.cpp parmpmlt.cpp parmpurl.cpp || exit /b 1
"%BC5%\BIN\bcc32.exe" @out\bcc.rsp parmurl.cpp opt.cpp tvb.cpp || exit /b 1
"%BC5%\BIN\bcc32.exe" @out\bcc.rsp -DACTH_MULTIPART -oout\multipart.obj galacth.cpp || exit /b 1
"%BC5%\BIN\bcc32.exe" @out\bcc.rsp -DACTH_TIMER -oout\timer.obj acthutl.cpp || exit /b 1
(
    echo -m -n -s -Tpd -c -w-inq -L%BC5%\LIB +
    echo c0d32.obj +
    echo out\acthutl.obj +
    echo out\timer.obj +
    echo out\dnf.obj +
    echo out\galacth.obj +
    echo out\multipart.obj +
    echo out\parmbase.obj +
    echo out\parmmgr.obj +
    echo out\parmmlt.obj +
    echo out\parmpmlt.obj +
    echo out\parmpurl.obj +
    echo out\parmurl.obj +
    echo out\opt.obj +
    echo out\tvb.obj, +
    echo out\galacth.DLL, +
    echo out\galacth.map, +
    echo out\galgsbl.lib cw32mti.lib out\galmimeu.lib import32.lib out\wgserver.lib, +
    echo galacth.def
) > out\link.rsp
"%BC5%\BIN\tlink32.exe" @out\link.rsp || exit /b 1
