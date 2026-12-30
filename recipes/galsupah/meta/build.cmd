@echo off
setlocal
cd /d "%~dp0" || exit /b 1
rem Stock R34 build with Borland C++ 5.00.
call "%~dp0..\..\build_bc5_env.cmd"
if errorlevel 1 (
    echo [SKIP] galsupah: Borland C++ 5.00 is required. Set BC5 to the compiler directory.
    exit /b 0
)
set "BC5_INCLUDE=%BC5%\INCLUDE"
if defined BC5_SDK_INC set "BC5_INCLUDE=%BC5_INCLUDE%;%BC5_SDK_INC%"
if not exist out\link mkdir out\link || exit /b 1

rem Give the linker the project's ordered import declarations before application code.
bcc32 -c -tWC -nout -I%BC5_INCLUDE% -P imporder.h || exit /b 1
tlink32 -Tpe -ap -x -L%BC5%\LIB c0x32.obj out\imporder.obj,out\imporder.exe,,cw32.lib import32.lib || exit /b 1
out\imporder.exe imports.def out\imports.obj || exit /b 1

implib -c out\wgserver.lib wgserver.def >nul || exit /b 1
implib -c out\galacth.lib galacth.def >nul || exit /b 1
implib -c out\galgsbl.lib galgsbl.def >nul || exit /b 1

rem Keep URL formatting together and place the timer after the TVB and encoder unit.
bcc32 -c -tWD -tWM -D_RTLDLL -d -K -k- -N- -a8 -Ob -Oe -Ot -Ol -Oc -Z -Om -g10 -wcln -w-sig -wucp -wpin -wdef -wnod -wuse -wamp -3 -nout -I.;..\..\msginc;%BC5_INCLUDE% galsupah.cpp enctvb.cpp || exit /b 1
bcc32 -c -tWD -tWM -D_RTLDLL -d -K -k- -N- -a8 -Ob -Oe -Ot -Ol -Oc -Z -Om -g10 -wcln -w-sig -wucp -wpin -wdef -wnod -wuse -wamp -3 -nout -I.;..\..\msginc;%BC5_INCLUDE% -DSUP_URLS -oout\supurl.obj htmlutl.cpp || exit /b 1
bcc32 -c -tWD -tWM -D_RTLDLL -d -K -k- -N- -a8 -Ob -Oe -Ot -Ol -Oc -Z -Om -g10 -wcln -w-sig -wucp -wpin -wdef -wnod -wuse -wamp -3 -nout -I.;..\..\msginc;%BC5_INCLUDE% -DSUP_TIMER -oout\timer.obj htmlutl.cpp || exit /b 1
(
echo -Tpd +
echo -ap +
echo -n +
echo -c +
echo -m +
echo -s +
echo -L%BC5%\LIB +
echo c0d32.obj +
echo out\imports.obj +
echo out\galsupah.obj +
echo out\supurl.obj +
echo out\enctvb.obj +
echo out\timer.obj
echo out\link\galsupah.DLL
echo out\galsupah.map
echo out\wgserver.lib +
echo out\galacth.lib +
echo out\galgsbl.lib +
echo cw32mti.lib +
echo import32.lib
echo galsupah.def
) > out\link.rsp
tlink32 @out\link.rsp || exit /b 1
move /y out\link\galsupah.DLL out\galsupah.dll >nul || exit /b 1
exit /b 0
