/***************************************************************************
 *                                                                          *
 *   WORLDLNK.H  (recovered from WORLNK.DLL)                                *
 *                                                                          *
 *   WorldLink client-side API (exported by WORLNK.DLL).                    *
 *                                                                          *
 ***************************************************************************/



#ifndef __WORLDLNK_H
#define __WORLDLNK_H

#include "worcomn.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef VOID WORCONNECT;
typedef VOID WORDISCONNECT;
typedef VOID WORNODECONNECT;
typedef VOID WORNODEDISCONNECT;
typedef VOID WORCOMMANDHANDLER;
typedef VOID WORSQUELCHHANDLER;
typedef INT WORLIST;

typedef WORCONNECT        (*pWORCONNECT)(VOID);
typedef WORDISCONNECT     (*pWORDISCONNECT)(VOID);
typedef WORNODECONNECT    (*pWORNODECONNECT)(const WORNODE *);
typedef WORNODEDISCONNECT (*pWORNODEDISCONNECT)(const WORNODE *);
typedef WORCOMMANDHANDLER (*pWORCOMMANDHANDLER)(SHORT,UINT,VOID *);
typedef WORSQUELCHHANDLER (*pWORSQUELCHHANDLER)(SHORT,UINT,VOID *);
typedef WORLIST           (*pWORLIST)(INT,INT);

typedef struct tagWORMODULE {      /* WorldLink module registration        */
     CHAR wappid[WAPSIZ];          /* module appid                         */
     CHAR name[MNMSIZ];            /* module name                          */
     pWORCONNECT conrou;           /* we connected                         */
     pWORDISCONNECT disrou;        /* we disconnected                      */
     pWORNODECONNECT oconrou;      /* another node connected               */
     pWORNODEDISCONNECT odisrou;   /* another node disconnected            */
     pWORCOMMANDHANDLER cmdrou;    /* command handler                      */
     pWORSQUELCHHANDLER squrou;    /* squelched-command handler            */
} WORMODULE,*pWORMODULE;

EXPWORV(CHAR) worGlobal;           /* global command character             */
EXPWORV(CHAR) worGlobalSYS;        /* sysop global command character       */
EXPWORV(CHAR) worBuff[WBUFSZ];     /* WorldLink input buffer               */
EXPWORV(INT) worListon;            /* current item in ANSI/ASCII list      */
EXPWORV(UINT) worNodeNUM;          /* our node number                      */
EXPWORV(HMCVFILE) wormsg;          /* WORLNK.MCV                           */

#define LST_NEWPAG   -1
#define LST_DONE     -2
#define LST_WAIPAG   -3

#define LST_CHAR     1
#define LST_RETURN   2
#define LST_UPARR    3
#define LST_DWNARR   4

#define WORMAXLST   25

/*--- worcore.c -----------------------------------------------------------*/
GBOOL worIsVirtualDomain(VOID);
CHAR *worMailAliasToUser(const CHAR *alias);
CHAR *worMailUserToAlias(const CHAR *uid);
GBOOL worExtend(INT mins);
GBOOL worConnect(const CHAR *phone,INT mins);
GBOOL worModuleExists(const CHAR *wappid);
GBOOL worConnected(VOID);
GBOOL worConnectedModule(const CHAR *wappid);
GBOOL worConnectedOnly(const CHAR *wappid);
GBOOL worConnectModule(const CHAR *phone,INT mins,const CHAR *waps);
GBOOL worRatingHaskeyUserid(const CHAR *uid,const CHAR *rating);
GBOOL worRatingHaskey(const CHAR *rating);
GBOOL worRatingHaskeyUseridBynum(const CHAR *uid,UINT rnum);
GBOOL worRatingHaskeyBynum(UINT rnum);
CHAR *worRatingKey(const CHAR *rating);
CHAR *worRatingKeyBynum(INT Number);
INT worOutputBytes(VOID);
USHORT worRegisterModule(const WORMODULE *moddat);
VOID worSendNow(const CHAR *wappid,SHORT cmdnum,UINT length,const VOID *inform);
VOID worSend(const CHAR *wappid,SHORT cmdnum,UINT length,const VOID *string);
VOID worSendFDA(const CHAR *wappid,SHORT cmdnum,UINT length,const VOID *string,
                const struct flddef *fdef);
VOID worExecute(const CHAR *wappid,SHORT cmdnum,UINT length,const VOID *stg);
VOID worExecuteSquelch(const CHAR *wappid,SHORT cmdnum,UINT length,
 const VOID *stg);
CHAR *worUseridMake(const CHAR *userid);

/*--- worlnk.c ------------------------------------------------------------*/
VOID worAbortCall(const CHAR *string);

/*--- worext.c ------------------------------------------------------------*/
GBOOL worFileNameSet(const CHAR *fname);
GBOOL worFileDirectorySet(const CHAR *dirstg);
GBOOL worFileAbortSender(LONG filnum);
GBOOL worFileAbortSenderCurrent(VOID);
ULONG worFileSize(VOID);
LONG worSendFile(const CHAR *wappid,SHORT cmdnum,const CHAR *file,
 const CHAR *rname,
                 pWORFILETRANSFER infrou);
VOID worFileAbortReceiver(INT reason);
VOID worFileChunkSet(INT perchunk);
VOID worRegList(INT xcoord,INT ycoord,INT numlst,CHAR *tlist[],pWORLIST rouptr);
VOID worUpdateList(CHAR *tlist[],INT numlst);

/*--- worscn.c ------------------------------------------------------------*/
VOID worSysopInjoth(VOID);
VOID worDebug(const CHAR *wappid,INT level,CHAR *string);

/*--- worusr.c ------------------------------------------------------------*/
VOID worUserAssignNum(const CHAR *uid);
VOID worUserDeleteNum(const CHAR *uid);

EXPWORF(INT,worGlobalHDL)(VOID);
EXPWORF(INT,worGlobalSysopHDL)(VOID);
EXPWORF(VOID,worGlobalHelpHDL)(VOID);
EXPWORF(VOID,worGlobalSysopHelpHDL)(VOID);
EXPWORF(VOID,worUsrAddHook)(const CHAR*);
EXPWORF(VOID,worUsrRemHook)(const CHAR*);
EXPWORF(GBOOL,worPreUsrDelHook)(const CHAR*);

#ifdef __cplusplus
}
#endif

#endif                             /* __WORLDLNK_H                         */
