@echo off
setlocal
cd /d "%~dp0" || exit /b 1
call "%~dp0..\..\build_bc5_env.cmd"
if errorlevel 1 (
    echo [ERROR] galiarip: Borland C++ 5.00 is required. Set BC5 to the compiler directory.
    exit /b 1
)
set "BC5_INCLUDE=%BC5%\INCLUDE"
if defined BC5_SDK_INC set "BC5_INCLUDE=%BC5_INCLUDE%;%BC5_SDK_INC%"
if defined MBBS_SDK_INC set "BC5_INCLUDE=%BC5_INCLUDE%;%MBBS_SDK_INC%"
if not exist out mkdir out || exit /b 1
implib -c out\gcommlib_bc5.lib ..\gcommlib\gcommlib_bc5.def >nul || exit /b 1
(
echo -tWC -tWM -D_RTLDLL -DWIN32 -DGCWINNT -d -K -c -k- -N- -a8 -Ob -Oe -Ot -Ol -Oc -Z -Om -g10 -w- -3
echo -I%BC5_INCLUDE%;..\..\msginc;..\gcommlib;.
) > out\bcc.rsp
bcc32 @out\bcc.rsp -oout\galiarip.obj galiarip.c || exit /b 1
bcc32 @out\bcc.rsp -oout\galiarip_scn.obj galiarip_scn.c || exit /b 1
bcc32 @out\bcc.rsp -DBUILD_CANRUN -oout\canrun.obj galiarip.c || exit /b 1
(
echo -L%BC5%\LIB -Tpe -ap -c -m -s c0x32.obj out\galiarip.obj out\galiarip_scn.obj out\canrun.obj, out\galiarip.exe, out\galiarip.map, out\gcommlib_bc5.lib cw32mti.lib import32.lib
) > out\link.rsp
tlink32 @out\link.rsp || exit /b 1
exit /b 0
