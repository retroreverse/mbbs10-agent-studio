@echo off
setlocal
cd /d "%~dp0" || exit /b 1
rem Stock R34 build with Borland C++ 5.00.
call "%~dp0..\..\build_bc5_env.cmd"
if errorlevel 1 (
    echo [SKIP] wgsisvcd: Borland C++ 5.00 is required. Set BC5 to the compiler directory.
    exit /b 0
)
set "BC5_INCLUDE=%BC5%\INCLUDE"
if defined BC5_SDK_INC set "BC5_INCLUDE=%BC5_INCLUDE%;%BC5_SDK_INC%"
if defined BC5_AUX_BIN set "PATH=%PATH%;%BC5_AUX_BIN%"
if not exist out\link mkdir out\link || exit /b 1

bcc32 -c -tWD -tWM -D_RTLDLL -d -K -k- -N- -a8 -Ob -Oe -Ot -Ol -Oc -Z -Om -g10 -w- -3 -nout -I.;..\..\msginc;%BC5_INCLUDE% wgsisvcd.c service_text.c win_error_text.c || exit /b 1
if exist out\service_text.lib del out\service_text.lib
tlib out\service_text.lib +out\service_text.obj +out\win_error_text.obj || exit /b 1
(
echo -Tpd +
echo -ap +
echo -n +
echo -c +
echo -m +
echo -s +
echo -L%BC5%\LIB +
echo c0d32.obj +
echo out\wgsisvcd.obj
echo out\link\wgsisvcd.DLL
echo out\wgsisvcd.map
echo cw32mti.lib +
echo import32.lib +
echo out\service_text.lib
echo wgsisvcd.def
) > out\link.rsp
tlink32 @out\link.rsp || exit /b 1
move /y out\link\wgsisvcd.DLL out\wgsisvcd.dll >nul || exit /b 1
exit /b 0
