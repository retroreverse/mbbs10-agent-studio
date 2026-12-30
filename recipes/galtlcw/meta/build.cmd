@echo off
setlocal
cd /d "%~dp0" || exit /b 1
rem Build with Borland C++ 5.01.
call "%~dp0..\..\build_bc5_env.cmd"
if errorlevel 1 (
    echo [ERROR] galtlcw: Borland C++ 5.01 is required. Set BC5 to the compiler directory.
    exit /b 1
)
set "BC5_INCLUDE=%BC5%\INCLUDE"
if defined BC5_SDK_INC set "BC5_INCLUDE=%BC5_INCLUDE%;%BC5_SDK_INC%"
if not exist out\link mkdir out\link || exit /b 1

implib -c out\galsmb.lib galsmb.def >nul || exit /b 1
implib -c out\wgserver.lib wgserver.def >nul || exit /b 1
implib -c out\worlnk.lib worlnk.def >nul || exit /b 1
implib -c out\galtele.lib galtele.def >nul || exit /b 1

(
echo -tWM -3 -D_RTLDLL -DGCWINNT -DWORLDGROUP -d -K -c -k- -N- -a8 -Ob -Oe -Ot -Ol -Oc -Z -Om -g10 -wcln -w-sig -wucp -wpin -wdef -wnod -wuse -wamp
echo -nout -I.;..\..\msginc;%BC5_INCLUDE%
) > out\bcc.rsp
bcc32 @out\bcc.rsp smbwrap.cpp objmap.cpp tlcwor.cpp tlcworch.cpp tlcwortr.cpp tlcsmbu.cpp || exit /b 1
bcc32 @out\bcc.rsp -DTLC_CODE_END -zR_TEXT -zTCODE -oout\tlcend.obj tlcsmbu.cpp || exit /b 1
(
echo -L%BC5%\LIB -m -n -s -Tpd -c -w-inq +
echo c0d32.obj out\smbwrap.obj out\objmap.obj out\tlcwor.obj out\tlcworch.obj out\tlcwortr.obj out\tlcsmbu.obj out\tlcend.obj
echo out\link\galtlcw.DLL
echo out\galtlcw.map
echo cw32mti.lib import32.lib out\wgserver.lib out\galsmb.lib out\galtele.lib out\worlnk.lib
echo galtlcw.def
) > out\link.rsp
tlink32 @out\link.rsp || exit /b 1
move /y out\link\galtlcw.DLL out\galtlcw.dll >nul || exit /b 1
exit /b 0
