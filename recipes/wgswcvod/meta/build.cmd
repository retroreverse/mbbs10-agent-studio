@echo off
setlocal
rem R34 comparison built and verified with Borland C++ 5.00.
cd /d "%~dp0"
if not exist out mkdir out
if not exist out\link mkdir out\link || exit /b 1
call "%~dp0..\..\build_bc5_env.cmd"
if errorlevel 1 (
    echo [SKIP] wgswcvod: Borland C++ 5.0 ^(bcc32.exe^) not found. Install BC5 and set BC5=C:\BC5 to build.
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

"%BC5%\BIN\bcc32.exe" -H- -c -tWD -tWM -D_RTLDLL -d -K -k- -N- -a8 -Ob -Oe -Ot -Ol -Oc -Z -Om -g10 -wcln -w-sig -wucp -wpin -wdef -wnod -wuse -wamp -3 -Jg -vi -nout -I.;..\..\msginc;%BC5_INCLUDE% wgswcvod.cpp vodfile.cpp vodstring.cpp vodreq.cpp || exit /b 1
(
echo -m -n -s -Tpd -c -w-inq -L%BC5%\LIB +
echo c0d32.obj out\imports.obj out\wgswcvod.obj out\vodfile.obj out\vodstring.obj out\vodreq.obj
echo out\link\wgswcvod.DLL
echo out\wgswcvod.map
echo out\wgserver.lib cw32mti.lib import32.lib
echo wgswcvod.def
) > out\link.rsp
"%BC5%\BIN\tlink32.exe" @out\link.rsp || exit /b 1
copy /y out\link\wgswcvod.DLL out\wgswcvod.dll >nul || exit /b 1
rem Preserve TLINK's output above and set only its DOS-format COFF build time on the replay copy.
out\imporder.exe --link-time 1999-03-31 10:08:04 || exit /b 1
