@echo off
setlocal
cd /d "%~dp0" || exit /b 1
if not exist out mkdir out
call "%~dp0..\..\build_bc5_env.cmd" || exit /b 1
if not defined MBBS_SDK_INC set "MBBS_SDK_INC=..\..\sdkinc\inc"
if not defined MSGINC set "MSGINC=..\..\msginc"
%BC5%\BIN\implib.exe out\gcomm.lib gcomm.def || exit /b 1
%BC5%\BIN\bcc32.exe -c -tWM -k- -K -a4 -d -Ot -D_RTLDLL -DGCWINNT -I.;..\gcommlib;%BC5%\INCLUDE;%BC5_SDK_INC%;%MBBS_SDK_INC%;%MSGINC% -nout wgsdfcvt.c cvtdatf.c dfcverif.c dfcapi2.c || exit /b 1
%BC5%\BIN\tlink32.exe -Tpe -aa -m -s -L%BC5%\LIB c0w32.obj out\wgsdfcvt.obj out\cvtdatf.obj out\dfcverif.obj out\dfcapi2.obj,out\wgsdfcvt.exe,out\wgsdfcvt.map,out\gcomm.lib cw32mti.lib import32.lib || exit /b 1
exit /b 0
