/***************************************************************************
 *                                                                          *
 *   WORCOMN.H  (recovered from WORLNK.DLL)                                 *
 *                                                                          *
 *   WorldLink definitions shared by the client (WORLNK.DLL) and server.    *
 *                                                                          *
 ***************************************************************************/



#ifndef __WORCOMN_H
#define __WORCOMN_H

#ifdef __cplusplus
extern "C" {
#endif

#ifdef __BUILDWORLNK
#define EXPWORV(x)       EXPORT_VARIABLE(x)
#define EXPWORF(x,y)     EXPORT_FUNCTION(x,y)
#else
#define EXPWORV(x)       IMPORT_VARIABLE(x)
#define EXPWORF(x,y)     IMPORT_FUNCTION(x,y)
#endif

#define STGLEN  ((USHORT)0xFFFF)   /* pass as length for string length     */

#define WUSEPCHR     '@'           /* userid@node separator (CHAR)         */
#define WUSEPSTG     "@"           /* userid@node separator (string)       */

#define WNUMRAT     4              /* number of node ratings               */
#define WRATSIZ     20             /* max size of a rating name            */
#define WBUFSZ      16000          /* WorldLink buffer size                */
#define WAPSIZ      10             /* WorldLink module appid size          */
#define WBOASIZ     64             /* node ID size including the NUL       */
#define WUIDSIZ     (UIDSIZ+WBOASIZ) /* WorldLink userid size              */
#define INFSIZ      30             /* information size                     */
#define DAYPWK      7              /* days in a week                       */
#define BBSSIZ      30             /* node name size                       */
#define WPHOSIZ     15             /* phone size                           */
#define CITSIZ      40             /* city/state size                      */
#define BLUSIZ      30             /* blurb size                           */
#define WALSIZ      30             /* alias size                           */
#define WORWAP      "WORLNK"       /* WorldLink's own appid                */

#define WLUSER_NOT_FOUND      ((ULONG)-1)
#define WLUSERS_PER_BOARD     20000
#define WLUSER_AGEGROUPS      11

typedef VOID WORFILETRANSFER;
typedef WORFILETRANSFER (*pWORFILETRANSFER)(LONG,CHAR*,SHORT,INT);

typedef struct tagWORUSER {        /* WorldLink user information           */
     CHAR Userid[UIDSIZ];          /* real userid                          */
     CHAR Alias[UIDSIZ];           /* alias                                */
     USHORT BoardNumber;           /* node number user belongs to          */
     ULONG UserNumber;             /* assigned user number                 */
     USHORT Age;                   /* age                                  */
     SHORT Flags;                  /* WLUSER_xxx flags                     */
} WORUSER,*pWORUSER;

#define WLUSER_MALE       1
#define WLUSER_FEMALE     2
#define WLUSER_INVIS      4
#define WLUSER_ALIAS      8
#define WLUSER_SQUELCHED  16

typedef struct tagWORNODE {        /* node information                     */
     CHAR ID[WBOASIZ];             /* node ID                              */
     CHAR Name[BBSSIZ];            /* node (BBS) name                      */
     CHAR Phone[WPHOSIZ];          /* phone number                         */
     CHAR City[CITSIZ];            /* city/state                           */
     CHAR Sysop[UIDSIZ];           /* sysop's name or userid               */
     CHAR Blurb[BLUSIZ];           /* description                          */
     CHAR ipaddr[BLUSIZ];          /* IP address                           */
     CHAR webaddr[BLUSIZ];         /* web address                          */
     USHORT Number;                /* node number                          */
     SHORT Timezone;               /* time zone                            */
     SHORT Rating;                 /* rating                               */
} WORNODE,*pWORNODE;

EXPWORV(struct flddef) fdaWORNODE[];

typedef struct tagWORFILEINFO {    /* file transfer information            */
     INT status;                   /* FST_xxx                              */
     USHORT date;                  /* file date                            */
     USHORT time;                  /* file time                            */
     ULONG totsiz;                 /* total size                           */
     ULONG sizdon;                 /* bytes done                           */
     CHAR dlpath[GCMAXPTH];        /* directory (no file name)             */
     CHAR filnam[GCSTRFNM];        /* file name                            */
     CHAR rfilnam[GCSTRFNM];       /* real file name                       */
} WORFILEINFO,*pWORFILEINFO;

#define worFileInfo      ((pWORFILEINFO)worBuff)

#define FST_START        0
#define FST_CHUNK        1
#define FST_DONE         2

EXPWORV(UINT) worBuffSize;         /* current worBuff contents size        */
EXPWORV(GBOOL) worSquelchedBoard;  /* TRUE if a whole node was squelched   */
EXPWORV(SHORT) worCommand;         /* command being processed              */
EXPWORV(CHAR) worRatings[WNUMRAT][WRATSIZ]; /* node rating names           */
EXPWORV(CHAR*) worDirectorySTG;    /* WorldLink working directory          */

EXPWORF(VOID,worUserInvis)(const WORUSER *wu,GBOOL invis);

#define worDirectory(x)  spr("%s\\%s",worDirectorySTG,x)

#define SND_NOROOM   -1
#define SND_INVAPP   -2
#define SND_INVOAP   -3
#define SND_FINISH   -4
#define SND_ABORTD   -5
#define SND_NOCONN   -6
#define SND_NOFILE   -7
#define SND_ERRFIL   -8
#define SND_ERROPN   -9
#define SND_EROSPC   -10
#define SND_ERORCV   -11

/*--- worcomn.c -----------------------------------------------------------*/
UINT worNumSquelched(VOID);
CHAR *worSquelchListBynum(UINT Index);
CHAR *worSquelchList(const CHAR *stg);
CHAR *worUseridUnmake(const CHAR *uid);
CHAR *worNodeID(const CHAR *userid);
CHAR *worFindNodeID(const CHAR *userid);
GBOOL worUseridValid(const CHAR *uid);
GBOOL worIsCopying(const CHAR *from);
GBOOL worMkdir(CHAR *bigdir);
GBOOL worFileCreateTemp(const CHAR *dir,CHAR *fil);
GBOOL worFilenameValid(const CHAR *filename);
GBOOL worSquelched(UINT length,const CHAR *value);
GBOOL worSquelchAdd(const CHAR *stg);
GBOOL worSquelchDelete(const CHAR *stg);
GBOOL worNodeValid(const CHAR *id);
INT worConvertFDA(const struct flddef *fdef);
INT worRatingNum(const CHAR *rate);
LONG worGetHund(VOID);
VOID worCopyFileNOW(const CHAR *file1,const CHAR *file2);
VOID worCopyFile(const CHAR *from,const CHAR *to,SHORT priority,SHORT deldon);

/*--- worusr.c ------------------------------------------------------------*/
CHAR *worUserToUserid(const WORUSER *wu);
CHAR *worUserToAlias(const WORUSER *wu);
GBOOL worNodeFirst(pWORNODE buf);
GBOOL worNodeNext(pWORNODE buf);
GBOOL worUserFirstWorld(pWORUSER buf);
GBOOL worUserNextWorld(pWORUSER buf);
VOID worUserAdd(WORUSER *wu);
GBOOL worUserFirstLocal(pWORUSER buf);
GBOOL worUserNextLocal(pWORUSER buf);
ULONG worAliasToNumber(const CHAR *Alias);
GBOOL worUserFirstNode(pWORUSER buf,const CHAR *Node);
GBOOL worUserNextNode(pWORUSER buf);
ULONG worUseridToNumber(const CHAR *uid);
CHAR *worAliasToUserid(const CHAR *Alias);
CHAR *worUseridToAlias(const CHAR *uid);
CHAR *worNumberToUserid(ULONG Number);
CHAR *worNumberToAlias(ULONG Number);
GBOOL worGetUserInfo(pWORUSER buf,const CHAR *uid);
GBOOL worGetUserInfoByAlias(pWORUSER buf,const CHAR *Alias);
GBOOL worGetUserInfoByNumber(pWORUSER buf,LONG Number);
CHAR *worNodeName(const CHAR *id);
CHAR *worNodePhone(const CHAR *id);
CHAR *worNodeCity(const CHAR *id);
CHAR *worNodeSysop(const CHAR *id);
CHAR *worNodeBlurb(const CHAR *id);
CHAR *worNodeIP(const CHAR *id);
CHAR *worNodeWEB(const CHAR *id);
GBOOL worUserOnline(const CHAR *userid);
GBOOL worNodeLinked(const CHAR *node);
SHORT worNodeTimezone(const CHAR *id);
SHORT worNodeRating(const CHAR *id);
UINT worUserSex(const CHAR *userid);
USHORT worNodeNumber(const CHAR *id);
ULONG worUsers(VOID);
ULONG worUsersMale(VOID);
ULONG worUsersLocalMale(VOID);
ULONG worUsersFemale(VOID);
ULONG worUsersAge(INT sex,INT group);
ULONG worUsersLocal(VOID);
ULONG worUsersLocalFemale(VOID);
ULONG worUsersWorld(VOID);
ULONG worUsersWorldMale(VOID);
ULONG worUsersWorldFemale(VOID);
UINT worNodes(VOID);
UINT worUserAge(const CHAR *userid);
UINT worUsersNode(const CHAR *nodeid);
VOID worUserDump(VOID);
VOID worUserDelete(const CHAR *uid);
VOID worNodeInfo(pWORNODE datbuf,const CHAR *let);
VOID worNodeInfoBynum(pWORNODE datbuf,USHORT Number);
VOID worNodeAdd(const WORNODE *boaptr);
VOID worNodeDelete(const CHAR *let);
GBOOL worNodeSquelched(const CHAR *let);
VOID worNodeEraseALL(VOID);
UINT worUserFindWorld(pWORUSER pwu,const CHAR *stg);
UINT worUserFindLocal(pWORUSER pwu,const CHAR *stg);
UINT worUserFind(pWORUSER pwu,const CHAR *stg);
UINT worNodeFind(pWORNODE pwn,const CHAR *node);

#define worWorldUser(x)  samein(WUSEPSTG,x)
#define worLocalUser(x)  (!samein(WUSEPSTG,x))

/*--- worcore.c -----------------------------------------------------------*/
VOID worInitialize(VOID);
CHAR *worModuleName(UINT num);
CHAR *worModuleWAPPID(UINT num);
INT worModuleNum(const CHAR *wappid);
UINT worModules(VOID);
CHAR *worDomain(VOID);

#ifdef __cplusplus
}
#endif

#endif                             /* __WORCOMN_H                          */
