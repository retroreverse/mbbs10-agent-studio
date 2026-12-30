@echo off
setlocal
cd /d "%~dp0" || exit /b 1
if not exist out mkdir out
call "%~dp0..\..\build_bc5_env.cmd" || exit /b 1
if not defined MBBS_SDK_INC set "MBBS_SDK_INC=..\..\sdkinc\inc"
if not defined MSGINC set "MSGINC=..\..\msginc"
if not defined WGSDRAW_RES set "WGSDRAW_RES=wgsdraw.res"
%BC5%\BIN\implib.exe out\gcomm.lib gcomm.def || exit /b 1
%BC5%\BIN\bcc32.exe -c -tWM -k- -K -a4 -d -Ot -D_RTLDLL -DGCWINNT -I.;..\gcommlib;%BC5%\INCLUDE;%BC5_SDK_INC%;%MBBS_SDK_INC%;%MSGINC% -nout mdscn.c mdlogic_buf.c mdlogic_edit.c mdloff.c wgsdraw.c || exit /b 1
%BC5%\BIN\tlink32.exe -Tpe -ap -m -s -L%BC5%\LIB c0x32.obj out\mdscn.obj out\mdlogic_buf.obj out\mdlogic_edit.obj out\mdloff.obj out\wgsdraw.obj,out\wgsdraw.exe,out\wgsdraw.map,out\gcomm.lib cw32mti.lib import32.lib,,%WGSDRAW_RES% || exit /b 1
exit /b 0
