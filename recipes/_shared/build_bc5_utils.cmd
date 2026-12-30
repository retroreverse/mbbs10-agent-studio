@echo off
setlocal
cd /d "%~dp0" || exit /b 1
set "ROOT=%CD%"
call "%ROOT%\build_bc5_env.cmd" || exit /b 1
if not defined MBBS_SDK_INC if /i not "%~1"=="wgsstart" (
    echo [ERROR] Set MBBS_SDK_INC to the MajorBBS v10 SDK include directory.
    exit /b 1
)
if defined BC5_AUX_BIN set "PATH=%BC5_AUX_BIN%;%PATH%"
if defined BC5_RESOURCE_BIN set "PATH=%BC5_RESOURCE_BIN%;%PATH%"
if not defined BC5_WINSDK_INC if defined BC5_SDK_INC set "BC5_WINSDK_INC=%BC5_SDK_INC%"
if not defined BC5_WINSDK_INC set "BC5_WINSDK_INC=%BC5%\INCLUDE"
set "OUT=%ROOT%\build\bc5-utils"
if not exist "%OUT%\." mkdir "%OUT%" || exit /b 1
set "FAILED="
set "FOUND="
set "REQUESTED=%~1"

call :select galemcvt console "" "galemcvt.c" "dfcapi2.c"
call :select galfilin console "" "galfilin.c"
call :select galfilkw console "" "galfilkw.c"
call :select galflcvt console "" "galflcvt.c" "dfccust.c" "dfcapi2.c"
call :select galfmcvt console "" "galfmcvt.c" "dfcapi2.c"
call :select galfnt console "" "galfnt.c" "galfnt_scn.c"
call :select galfoman console "" "galfoman_gme.c" "galfoman.c"
call :select galfxi console "" "galfxi.c" "galfxi_scn.c"
call :select galfxp console "" "galfxp.c" "galfxp_scn.c"
call :select galiarip console "" "galiarip.c" "galiarip_scn.c"
call :select galnncvt console "" "galnncvt.c" "dfcapi2.c"
call :select galpfnc console "" "galpfnc.c"
call :select galpnqr console "" "galpnqr.c" "galpnqr_scn.c"
call :select galqscvt console "" "galqscvt.c"
call :select galrfc console "" "galrfc.c" "galrfc_scn.c"
call :select galttf console "" "galttf.c" "galttf_data.c"
call :select wgsadcvt console "" "wgsadcvt.c" "dfcapi2.c"
call :select wgsaref console "" "wgsaref.c"
call :select wgsdfcvt gui "" "wgsdfcvt.c" "cvtdatf.c" "dfcverif.c" "dfcapi2.c"
call :select wgsdmod console "" "wgsdmod.c"
call :select wgsdraw console "wgsdraw.res" "mdscn.c" "mdlogic_buf.c" "mdlogic_edit.c" "mdloff.c" "wgsdraw.c"
call :select wgsflgcv console "" "wgsflgcv.c" "dfccust.c"
call :select wgsgdcvt console "" "wgsgdcvt.c" "dfcapi2.c"
call :select wgsilang console "" "wgsilang.c"
call :select wgsinccf console "" "wgsinccf.c"
call :select wgsinchf console "" "wgsinchf.c"
call :select wgsisvc console "" "wgsisvc.c"
call :select wgslang console "" "wgslang.c"
call :select wgsmncvt console "" "wgsmncvt.c" "dfccust.c"
call :select wgsmref console "" "wgsmref.c"
call :select wgsmtree console "" "wgsmtree_data.c" "wgsmtree_main.c"
call :select wgsmup console "" "wgsmup.c"
call :select wgsnogcv console "" "wgsnogcv.c"
call :select wgspstat gui "" "wgspstat.c"
call :select wgsrbk console "" "wgsrbk.c"
call :select wgsrbt console "" "wgsrbt.c"
call :select wgsrbx console "" "wgsrbx.c"
call :select wgsrdrln console "" "wgsrdrln.c"
call :select wgsridx console "" "wgsridx.c"
call :select wgsrpt console "" "wgsrpt_data.c" "wgsrpt_main.c"
call :select wgsruncd gui "wgsruncd.res" "wgsruncd.c"
call :select wgsrunmt gui "wgsrunmt.res" "wgsrunmt.c"
call :select wgsrunwz gui "wgsrunwz.res" "wgsrunwz.c"
call :select wgsrvcln console "" "wgsrvcln.c"
call :select wgssetcl console "" "wgssetcl.c"
call :select wgsswtcl console "" "wgsswtcl.c"
call :select wgsvbcvt console "" "wgsvbcvt.c" "..\wgsadcvt\dfcapi2.c"
call :select wgszstat console "" "wgszstat.c"
call :select wgsstart gui "" "wgsstart.c"
if not defined FOUND (
    echo [ERROR] Unknown Borland utility %REQUESTED%.
    exit /b 1
)
if defined FAILED (
    echo [FAILED]%FAILED%
    exit /b 1
)
exit /b 0

:select
if defined REQUESTED if /i not "%REQUESTED%"=="%~1" exit /b 0
set "FOUND=1"
call :build %*
if errorlevel 1 set "FAILED=%FAILED% %~1"
exit /b 0

:build
setlocal
set "TARGET=%~1"
set "DEST=%OUT%\%TARGET%"
set "GCOMM="
set "RESOURCE=%~3"
set "MODE=-tWC"
set "STARTUP=c0x32.obj"
set "LINKMODE=-ap"
if "%~2"=="gui" set "MODE=-tW"
if "%~2"=="gui" set "STARTUP=c0w32.obj"
if "%~2"=="gui" set "LINKMODE=-aa -V4.0"
if not exist "%DEST%\." mkdir "%DEST%" || exit /b 1
if exist "%DEST%\%TARGET%.exe" del "%DEST%\%TARGET%.exe"
if exist "%DEST%\%TARGET%.map" del "%DEST%\%TARGET%.map"
if /i "%TARGET%"=="wgsstart" goto :compile_start
if exist "%OUT%\gcommlib_bc5.lib" goto :link_library_ready
pushd "%OUT%" || exit /b 1
"%BC5%\BIN\implib.exe" -c gcommlib_bc5.lib "%ROOT%\modules\gcommlib\gcommlib_bc5.def"
if errorlevel 1 (
    if exist gcommlib_bc5.lib del gcommlib_bc5.lib
    popd
    exit /b 1
)
popd
:link_library_ready
set "GCOMM=..\gcommlib_bc5.lib"
:compile_start
set "OBJECTS="
shift
shift
shift
pushd "%ROOT%\modules\%TARGET%" || exit /b 1
:compile_next
if "%~1"=="" goto :compile_done
set "SOURCE=%~1"
"%BC5%\BIN\bcc32.exe" %MODE% -tWM -D_RTLDLL -DWIN32 -DGCWINNT -d -K -c -k- -N- -a8 -Ob -Oe -Ot -Ol -Oc -Z -Om -g10 -w- -3 "-I%BC5%\INCLUDE;%BC5_WINSDK_INC%;%MBBS_SDK_INC%;..\gcommlib;..\..\msginc;%~dp1." "-o%DEST%\%~n1.obj" "%SOURCE%"
if errorlevel 1 (
    popd
    exit /b 1
)
set "OBJECTS=%OBJECTS% %~n1.obj"
shift
goto :compile_next
:compile_done
popd
set "RESFIELD="
if defined RESOURCE set RESFIELD=, , "%ROOT%\modules\%TARGET%\%RESOURCE%"
pushd "%DEST%" || exit /b 1
>link.rsp echo -Tpe %LINKMODE% -c -m -s "%BC5%\LIB\%STARTUP%" %OBJECTS%, %TARGET%.exe, %TARGET%.map, %GCOMM% "%BC5%\LIB\cw32mti.lib" "%BC5%\LIB\import32.lib" %RESFIELD%
"%BC5%\BIN\tlink32.exe" @link.rsp
set "LINK_STATUS=%ERRORLEVEL%"
popd
if not "%LINK_STATUS%"=="0" (
    if exist "%DEST%\%TARGET%.exe" del "%DEST%\%TARGET%.exe"
    if exist "%DEST%\%TARGET%.map" del "%DEST%\%TARGET%.map"
    exit /b 1
)
if not exist "%DEST%\%TARGET%.exe" exit /b 1
echo BUILD OK %DEST%\%TARGET%.exe
exit /b 0
