@echo off
setlocal
cd /d "%~dp0" || exit /b 1
rem Stock R34 build with Borland C++ 5.00.
call "%~dp0..\..\build_bc5_env.cmd"
if errorlevel 1 (
    echo [SKIP] wgswelog_exe: Borland C++ 5.00 is required. Set BC5 to the compiler directory.
    exit /b 0
)
set "BC5_INCLUDE=%BC5%\INCLUDE"
if defined BC5_SDK_INC set "BC5_INCLUDE=%BC5_INCLUDE%;%BC5_SDK_INC%"
if defined BC5_AUX_BIN set "PATH=%PATH%;%BC5_AUX_BIN%"
if not exist out\link mkdir out\link || exit /b 1

implib -c out\wgswelog.lib ..\..\modules\wgswelog\wgswelog.def >nul || exit /b 1
bcc32 -c -tW -tWM -D_RTLDLL -d -k- -N- -a8 -Ob -Oe -Ot -Ol -Oc -Z -Om -g10 -w- -3 -nout -I%BC5_INCLUDE% wgswelog.cpp || exit /b 1
(
echo -Tpe +
echo -aa +
echo -n +
echo -c +
echo -m +
echo -s +
echo -L%BC5%\LIB +
echo c0w32.obj +
echo out\wgswelog.obj
echo out\link\wgswelog.EXE
echo out\wgswelog.map
echo out\wgswelog.lib +
echo cw32mti.lib +
echo import32.lib
echo.
echo wgswelog.res
) > out\link.rsp
tlink32 @out\link.rsp || exit /b 1
move /y out\link\wgswelog.EXE out\wgswelog.exe >nul || exit /b 1
exit /b 0
