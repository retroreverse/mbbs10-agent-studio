@echo off
setlocal
cd /d "%~dp0" || exit /b 1
rem Build with Borland C++ 5.00.
call "%~dp0..\..\build_bc5_env.cmd"
if errorlevel 1 (
    echo [ERROR] galmsgah: Borland C++ 5.00 is required. Set BC5 to the compiler directory.
    exit /b 1
)
set "BC5_INCLUDE=%BC5%\INCLUDE"
if defined BC5_SDK_INC set "BC5_INCLUDE=%BC5_INCLUDE%;%BC5_SDK_INC%"
if not exist out\link mkdir out\link || exit /b 1

implib -c out\wgserver.lib wgserver.def >nul || exit /b 1
implib -c out\galme.lib galme.def >nul || exit /b 1
implib -c out\galacth.lib galacth.def >nul || exit /b 1
implib -c out\galtext.lib galtext.def >nul || exit /b 1

(
echo -tWM -3 -D_RTLDLL -DGCWINNT -DWORLDGROUP -d -K -c -k- -N- -a8 -Ob -Oe -Ot -Ol -Oc -Z -Om -g10 -wcln -w-sig -wucp -wpin -wdef -wnod -wuse -wamp -D__BUILDMSGAH
echo -nout -I.;..\..\msginc;%BC5_INCLUDE%
) > out\bcc.rsp
bcc32 @out\bcc.rsp gmetvbah.cpp efcommon.cpp msgah.cpp || exit /b 1
bcc32 @out\bcc.rsp -DCOMPILE_HTML -oout\htmlutl.obj efcommon.cpp || exit /b 1
(
echo -L%BC5%\LIB -m -n -s -Tpd -c -w-inq +
echo c0d32.obj out\gmetvbah.obj out\efcommon.obj out\htmlutl.obj out\msgah.obj
echo out\link\galmsgah.DLL
echo out\galmsgah.map
echo cw32mti.lib import32.lib out\galacth.lib out\wgserver.lib out\galme.lib out\galtext.lib
echo galmsgah.def
) > out\link.rsp
tlink32 @out\link.rsp || exit /b 1
move /y out\link\galmsgah.DLL out\galmsgah.dll >nul || exit /b 1
exit /b 0
