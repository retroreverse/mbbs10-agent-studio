@echo off
setlocal
cd /d "%~dp0" || exit /b 1
rem Build with Borland C++ 5.00.
call "%~dp0..\..\build_bc5_env.cmd"
if errorlevel 1 (
    echo [ERROR] galfap: Borland C++ 5.00 is required. Set BC5 to the compiler directory.
    exit /b 1
)
set "BC5_INCLUDE=%BC5%\INCLUDE"
if defined BC5_SDK_INC set "BC5_INCLUDE=%BC5_INCLUDE%;%BC5_SDK_INC%"
if not exist out\link mkdir out\link || exit /b 1

implib -c out\wgserver.lib wgserver.def >nul || exit /b 1
implib -c out\galgsbl.lib galgsbl.def >nul || exit /b 1
implib -c out\galfax.lib galfax.def >nul || exit /b 1

(
echo -tWM -3 -D_RTLDLL -DGCWINNT -DWORLDGROUP -d -K -c -k- -N- -a8 -Ob -Oe -Ot -Ol -Oc -Z -Om -g10 -wcln -w-sig -wucp -wpin -wdef -wnod -wuse -wamp -D__BUILDFAP
echo -nout -I.;..\..\msginc;%BC5_INCLUDE%
) > out\bcc.rsp
bcc32 @out\bcc.rsp galfap.c || exit /b 1
bcc32 @out\bcc.rsp -DCOMPILE_FAX_AGENT -oout\faxagent.obj galfap.c || exit /b 1
(
echo -L%BC5%\LIB -m -n -s -Tpd -c -w-inq +
echo c0d32.obj out\galfap.obj out\faxagent.obj
echo out\link\galfap.DLL
echo out\galfap.map
echo cw32mti.lib import32.lib out\wgserver.lib out\galgsbl.lib out\galfax.lib
echo galfap.def
) > out\link.rsp
tlink32 @out\link.rsp || exit /b 1
move /y out\link\galfap.DLL out\galfap.dll >nul || exit /b 1
exit /b 0
