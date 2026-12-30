@echo off
setlocal
cd /d "%~dp0" || exit /b 1
rem Build with Borland C++ 5.00.
call "%~dp0..\..\build_bc5_env.cmd"
if errorlevel 1 (
    echo [ERROR] galscwah: Borland C++ 5.00 is required. Set BC5 to the compiler directory.
    exit /b 1
)
set "BC5_INCLUDE=%BC5%\INCLUDE"
if defined BC5_SDK_INC set "BC5_INCLUDE=%BC5_INCLUDE%;%BC5_SDK_INC%"
if not exist out\link mkdir out\link || exit /b 1

implib -c out\wgserver.lib wgserver.def >nul || exit /b 1
implib -c out\galacth.lib galacth.def >nul || exit /b 1
implib -c out\galwebd.lib galwebd.def >nul || exit /b 1

(
echo -tWM -3 -D_RTLDLL -DGCWINNT -DWORLDGROUP -d -K -c -k- -N- -a8 -Ob -Oe -Ot -Ol -Oc -Z -Om -g10 -wcln -w-sig -wucp -wpin -wdef -wnod -wuse -wamp -WCD -DIPSWITCH -D__BUILDSECWEB
echo -nout -I.;..\..\msginc;%BC5_INCLUDE%
echo galscwah.cpp
) > out\bcc.rsp
bcc32 @out\bcc.rsp || exit /b 1
(
echo -L%BC5%\LIB -m -n -s -Tpd -c -w-inq +
echo c0d32.obj out\galscwah.obj
echo out\link\galscwah.DLL
echo out\galscwah.map
echo out\galacth.lib cw32mti.lib import32.lib out\wgserver.lib out\galwebd.lib
echo galscwah.def
) > out\link.rsp
tlink32 @out\link.rsp || exit /b 1
move /y out\link\galscwah.DLL out\galscwah.dll >nul || exit /b 1
exit /b 0
