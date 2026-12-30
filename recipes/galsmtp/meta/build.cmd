@echo off
setlocal
cd /d "%~dp0"
if not exist out mkdir out

if not defined VSCMD_VER call "%~dp0..\..\build_env.cmd" || exit /b 1

if not exist out\wgserver.lib (
    lib /nologo /def:wgserver.def /machine:x86 /out:out\wgserver.lib || exit /b 1
)
if not exist out\galgsbl.lib (
    lib /nologo /def:galgsbl.def /machine:x86 /out:out\galgsbl.lib || exit /b 1
)
if not exist out\galdns.lib (
    lib /nologo /def:galdns.def /machine:x86 /out:out\galdns.lib || exit /b 1
)
if not exist out\galme.lib (
    lib /nologo /def:galme.def /machine:x86 /out:out\galme.lib || exit /b 1
)
if not exist out\galtcpip.lib (
    lib /nologo /def:galtcpip.def /machine:x86 /out:out\galtcpip.lib || exit /b 1
)
if not exist out\galalias.lib (
    lib /nologo /def:galalias.def /machine:x86 /out:out\galalias.lib || exit /b 1
)
if not exist out\galmimeu.lib (
    lib /nologo /def:galmimeu.def /machine:x86 /out:out\galmimeu.lib || exit /b 1
)

cl /I..\..\msginc /nologo /D_CRT_NONSTDC_NO_DEPRECATE /c /O2 /Ob2 /J /Oy- /GS /Gy /GF /Zi /MD /W3 /Foout\ /Fdout\vc142.pdb smtphook.c galsmtpd.c galsmtp.c smtputil.c || exit /b 1
link /nologo /include:__imp__inet_ntoa@4 /include:__imp__send@16 /include:__imp__htons@4 /include:__imp__inet_addr@4 /include:__imp__recv@16 /include:__imp__WSAGetLastError@0 /include:__imp__ntohl@4 /include:__imp__isspace /include:__imp____stdio_common_vsprintf /include:__imp___ftime64 /include:__imp___time64 /include:__imp__fclose /include:__imp__fgets /include:__imp__fopen /include:__imp__fputs /include:__imp__fread /include:__imp__fseek /include:__imp__ftell /include:__imp__fwrite /include:__imp__rename /include:__imp____stdio_common_vfprintf /include:__imp__strncmp /include:__imp__abort /include:__imp__atoi /include:__imp__isdigit /include:__imp__ferror /include:__imp__ceil /include:__imp__fgetc /include:__imp__strtok /include:__imp__access /include:__imp__unlink /include:__imp__chmod /include:__imp__strlwr /include:__imp__strupr /include:__imp__alsofusr /include:__imp__usrofals /include:__imp__hstdom /include:_dnsabt /include:_dnsn2at /include:_dnsn2ex /include:_dnsfre /include:_dnsfvc /include:__imp__dnsemg /include:__imp__domain /include:__imp__hostnam /include:_btubsz /include:_btuech /include:_btuinj /include:_btutrg /include:_btuica /include:_btucli /include:_hrtval /include:_btuTicker /include:_alcarr /include:_txtlen /include:_inigmerq /include:_islocal /include:_fmdir /include:_gmeSetAppInfo /include:_ulname /include:_simpsnd /include:_impmsg /include:__imp___txtlen /include:_init__galme /include:_gmexinf /include:_tmpanam /include:_register_exp /include:_base64dc /include:_gmimctyp /include:__imp__tcpipinf /include:_regtcpsvr /include:_rejinc /include:_tcpinc /include:_sktnfy /include:_byetcp /include:__imp__clskt /include:__imp__ijreas /include:_init__tcpip /include:_sndmgr /include:_tcpdial /include:_sktcnc /include:_clsskt /include:__imp__sndact /include:__imp__ipaddr /include:_now /include:_binFindNear /include:__imp__usaptr /include:__imp__usrnum /include:__imp__usrptr /include:__imp__status /include:__imp__vdaptr /include:_fileparts /include:_dskfre /include:_fnd1st /include:_fndnxt /include:_fixpth /include:_fnmcse /include:_rsvnam /include:_today /include:_daytoday /include:_ncdate /include:_nctime /include:_opnmsg /include:_rawmsg /include:_clsmsg /include:_setmbk /include:_rstmbk /include:_numopt /include:_ynopt /include:_stgopt /include:_cfgSetStr /include:_rtkick /include:_alcmem /include:_alczer /include:_catastro /include:_sameas /include:_sameto /include:_spr /include:_stzcpy /include:_stlcpy /include:_stlcat /include:_getasc /include:_depad /include:_unpad /include:_stpans /include:_stpcpy /include:_strstp /include:_strrpl /include:_memstp /include:_galfree /include:_outprf /include:_prfmsg /include:_clrprf /include:_clrmlt /include:_prfmlt /include:_initask /include:_mfytask /include:_gmdnam /include:_strmove /include:_uhskey /include:_nliniu /include:_hook_finalshutdown /include:_register_module /include:_dclvda /include:_uidxst /include:_onsys /include:_rstchn /include:_numcdi /include:_numonl /include:_stansi /include:_injoth /include:_dfsthn /include:_getMsgBlk /include:_xlttxv /include:_shocst /include:_shochl /include:__imp__mxmssz /include:__imp__prfbuf /include:__imp__prfptr /include:__imp__nterms /include:__imp__vdasiz /include:__imp__vdatmp /include:__imp__rsptim /include:__imp__outbsz /include:_isfile /include:_lngopt /include:_samend /include:_msgscan /include:_galmalloc /include:_skptwht /include:_fndfile /include:_strpln /include:_newarr /include:_add2arr /include:_ninarr /include:_arrelem /DLL /DEF:galsmtp.def /OUT:out\galsmtp.dll /IMPLIB:out\galsmtp.lib ^
    /MAP:out\galsmtp.map /DEBUG /PDBALTPATH:galsmtp.pdb /OPT:REF /OPT:NOICF /DYNAMICBASE /NXCOMPAT /INCREMENTAL:NO /ORDER:@galsmtp.ord /MANIFEST:EMBED ^
    out\smtphook.obj out\galsmtpd.obj out\galsmtp.obj out\smtputil.obj out\wgserver.lib out\galgsbl.lib out\galdns.lib out\galme.lib out\galtcpip.lib out\galalias.lib out\galmimeu.lib ws2_32.lib || exit /b 1
