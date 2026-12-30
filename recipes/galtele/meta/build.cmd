@echo off
setlocal
rem R34 comparison built and verified with Borland C++ 5.00.
cd /d "%~dp0"
if not exist out mkdir out
call "%~dp0..\..\build_bc5_env.cmd"
if errorlevel 1 (
    echo [SKIP] galtele: Borland C++ 5.0 ^(bcc32.exe^) not found. Install BC5 and set BC5=C:\BC5 to build.
    exit /b 0
)
set "BC5_INCLUDE=%BC5%\INCLUDE"
if defined BC5_SDK_INCLUDE set "BC5_INCLUDE=%BC5_INCLUDE%;%BC5_SDK_INCLUDE%"

if not exist out\galsmb.lib (
    "%BC5%\BIN\implib.exe" -c out\galsmb.lib galsmb.def >nul || exit /b 1
)
if not exist out\wgserver.lib (
    "%BC5%\BIN\implib.exe" -c out\wgserver.lib wgserver.def >nul || exit /b 1
)
if not exist out\galgsbl.lib (
    "%BC5%\BIN\implib.exe" -c out\galgsbl.lib galgsbl.def >nul || exit /b 1
)
if not exist out\galme.lib (
    "%BC5%\BIN\implib.exe" -c out\galme.lib galme.def >nul || exit /b 1
)
if not exist out\galacth.lib (
    "%BC5%\BIN\implib.exe" -c out\galacth.lib galacth.def >nul || exit /b 1
)

(
    echo -H- -tWM -3 -D_RTLDLL -DGCWINNT -DWORLDGROUP -d -K -c -k- -N- -a8 -Ob -Oe -Ot -Ol -Oc -Z -Om -g10 -wcln -w-sig -wucp -wpin -wdef -wnod -wuse -wamp -D__BUILDTELE
    echo -I.;..\..\msginc;%BC5_INCLUDE%
    echo -nout
) > out\bcc.rsp
"%BC5%\BIN\bcc32.exe" @out\bcc.rsp smbwrap.cpp objmap.cpp tlcfunc.cpp tlccmdl.cpp tlcapi.cpp tlc.cpp tlctm.cpp tlctmtra.cpp || exit /b 1
"%BC5%\BIN\bcc32.exe" @out\bcc.rsp tlccs.cpp tlccsdp.cpp tlccstra.cpp tlcchan.cpp tlctrans.cpp tlcuser.cpp tlccmd.cpp tlcfsd.cpp || exit /b 1
"%BC5%\BIN\bcc32.exe" @out\bcc.rsp tlcdcmd.cpp tlcact.cpp tlcactc.cpp tlcpal.cpp tlcapic.cpp tlcdyntr.cpp tlcdyncm.cpp tlcdynch.cpp || exit /b 1
"%BC5%\BIN\bcc32.exe" @out\bcc.rsp tlcsysedt.cpp tlcfchn.cpp ahutil.cpp tlcah.cpp tlcsysah.cpp ahtrans.cpp tlcahlit.cpp ahlite.cpp || exit /b 1
"%BC5%\BIN\bcc32.exe" @out\bcc.rsp tlcahusr.cpp tlcahpag.cpp tlcahtvb.cpp enctvb.cpp || exit /b 1
(
    echo -m -n -s -Tpd -c -w-inq -L%BC5%\LIB +
    echo c0d32.obj +
    echo out\smbwrap.obj +
    echo out\objmap.obj +
    echo out\tlcfunc.obj +
    echo out\tlccmdl.obj +
    echo out\tlcapi.obj +
    echo out\tlc.obj +
    echo out\tlctm.obj +
    echo out\tlctmtra.obj +
    echo out\tlccs.obj +
    echo out\tlccsdp.obj +
    echo out\tlccstra.obj +
    echo out\tlcchan.obj +
    echo out\tlctrans.obj +
    echo out\tlcuser.obj +
    echo out\tlccmd.obj +
    echo out\tlcfsd.obj +
    echo out\tlcdcmd.obj +
    echo out\tlcact.obj +
    echo out\tlcactc.obj +
    echo out\tlcpal.obj +
    echo out\tlcapic.obj +
    echo out\tlcdyntr.obj +
    echo out\tlcdyncm.obj +
    echo out\tlcdynch.obj +
    echo out\tlcsysedt.obj +
    echo out\tlcfchn.obj +
    echo out\ahutil.obj +
    echo out\tlcah.obj +
    echo out\tlcsysah.obj +
    echo out\ahtrans.obj +
    echo out\tlcahlit.obj +
    echo out\ahlite.obj +
    echo out\tlcahusr.obj +
    echo out\tlcahpag.obj +
    echo out\tlcahtvb.obj +
    echo out\enctvb.obj, +
    echo out\galtele.DLL, +
    echo out\galtele.map, +
    echo cw32mti.lib import32.lib out\wgserver.lib out\galgsbl.lib out\galsmb.lib out\galme.lib out\galacth.lib, +
    echo galtele.def
) > out\link.rsp
"%BC5%\BIN\tlink32.exe" @out\link.rsp || exit /b 1
