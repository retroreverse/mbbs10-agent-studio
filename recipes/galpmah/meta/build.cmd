@echo off
setlocal
rem R34 comparison built and verified with Borland C++ 5.00.
cd /d "%~dp0"
if not exist out mkdir out
call "%~dp0..\..\build_bc5_env.cmd"
if errorlevel 1 (
    echo [SKIP] galpmah: Borland C++ 5.0 ^(bcc32.exe^) not found. Install BC5 and set BC5=C:\BC5 to build.
    exit /b 0
)
set "BC5_INCLUDE=%BC5%\INCLUDE"
if defined BC5_SDK_INCLUDE set "BC5_INCLUDE=%BC5_INCLUDE%;%BC5_SDK_INCLUDE%"

if not exist out\wgserver.lib (
    "%BC5%\BIN\implib.exe" -c out\wgserver.lib wgserver.def >nul || exit /b 1
)
if not exist out\galpnq.lib (
    "%BC5%\BIN\implib.exe" -c out\galpnq.lib galpnq.def >nul || exit /b 1
)
if not exist out\galacth.lib (
    "%BC5%\BIN\implib.exe" -c out\galacth.lib galacth.def >nul || exit /b 1
)
if not exist out\galgsbl.lib (
    "%BC5%\BIN\implib.exe" -c out\galgsbl.lib galgsbl.def >nul || exit /b 1
)

(
    echo -H- -tWM -3 -D_RTLDLL -DGCWINNT -DWORLDGROUP -d -K -c -k- -N- -a8 -Ob -Oe -Ot -Ol -Oc -Z -Om -g10 -wcln -w-sig -wucp -wpin -wdef -wnod -wuse -wamp -WCD
    echo -I.;..\..\msginc;%BC5_INCLUDE%
    echo -nout
) > out\bcc.rsp
"%BC5%\BIN\bcc32.exe" @out\bcc.rsp poll.cpp question.cpp mapcomp.cpp pollapi.cpp pmanvar.cpp pollmsg.cpp galpmah.cpp || exit /b 1
"%BC5%\BIN\bcc32.exe" @out\bcc.rsp pmansyn.cpp editpoll.cpp delques.cpp delpoll.cpp listques.cpp editques.cpp resetsyn.cpp enctvb.cpp || exit /b 1
"%BC5%\BIN\bcc32.exe" @out\bcc.rsp -DWEB_FORMATTING -oout\webxrf.obj enctvb.cpp || exit /b 1
"%BC5%\BIN\bcc32.exe" @out\bcc.rsp -DTIME_SLICE -oout\timer.obj enctvb.cpp || exit /b 1
(
    echo -m -n -s -Tpd -c -w-inq -L%BC5%\LIB +
    echo c0d32.obj +
    echo out\poll.obj +
    echo out\question.obj +
    echo out\mapcomp.obj +
    echo out\pollapi.obj +
    echo out\pmanvar.obj +
    echo out\pollmsg.obj +
    echo out\galpmah.obj +
    echo out\pmansyn.obj +
    echo out\editpoll.obj +
    echo out\delques.obj +
    echo out\delpoll.obj +
    echo out\listques.obj +
    echo out\editques.obj +
    echo out\resetsyn.obj +
    echo out\enctvb.obj +
    echo out\timer.obj +
    echo out\webxrf.obj, +
    echo out\galpmah.DLL, +
    echo out\galpmah.map, +
    echo cw32mti.lib import32.lib out\galacth.lib out\wgserver.lib out\galgsbl.lib out\galpnq.lib, +
    echo galpmah.def
) > out\link.rsp
"%BC5%\BIN\tlink32.exe" @out\link.rsp || exit /b 1
