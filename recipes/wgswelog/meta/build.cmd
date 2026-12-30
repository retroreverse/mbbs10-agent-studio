@echo off
setlocal
cd /d "%~dp0" || exit /b 1
rem Stock R34 build with Borland C++ 5.00.
call "%~dp0..\..\build_bc5_env.cmd"
if errorlevel 1 (
    echo [SKIP] wgswelog: Borland C++ 5.00 is required. Set BC5 to the compiler directory.
    exit /b 0
)
set "BC5_INCLUDE=%BC5%\INCLUDE"
if defined BC5_SDK_INC set "BC5_INCLUDE=%BC5_INCLUDE%;%BC5_SDK_INC%"
if not exist out\link mkdir out\link || exit /b 1

bcc32 -c -tWD -tWM -D_RTLDLL -d -K -k- -N- -a8 -Ob -Oe -Ot -Ol -Oc -Z -Om -g10 -w- -3 -nout -I.;..\..\msginc;%BC5_INCLUDE% welog_startup.cpp wgswelog.cpp || exit /b 1
(
echo -Tpd +
echo -ap +
echo -n +
echo -c +
echo -m +
echo -s +
echo -L%BC5%\LIB +
echo c0d32.obj +
echo out\welog_startup.obj +
echo out\wgswelog.obj
echo out\link\wgswelog.DLL
echo out\wgswelog.map
echo cw32mti.lib +
echo import32.lib
echo wgswelog.def
) > out\link.rsp
tlink32 @out\link.rsp || exit /b 1
move /y out\link\wgswelog.DLL out\wgswelog.dll >nul || exit /b 1
exit /b 0
