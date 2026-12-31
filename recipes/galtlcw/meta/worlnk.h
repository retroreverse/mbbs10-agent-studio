/* worlnk.h - Module header declarations for GALTLCW (worlnk.h). */
#ifndef WORLNK_H
#define WORLNK_H

#include "wgserver.h"

#ifdef __cplusplus
extern "C" {
#endif

#ifndef WORLNK_DATA
#define WORLNK_DATA extern __declspec(dllimport)
#endif

#define WNUMRAT     4
#define WRATSIZ     20
#define WBUFSZ      16000
#define WAPSIZ      10
#define WBOASIZ     64
#define WUIDSIZ     (UIDSIZ + WBOASIZ)
#define BBSSIZ      30
#define WPHOSIZ     15
#define CITSIZ      40
#define BLUSIZ      30
#define WALSIZ      30

#define WLUSER_NOT_FOUND ((unsigned long)-1)

#define WLUSER_MALE       1
#define WLUSER_FEMALE     2
#define WLUSER_INVIS      4
#define WLUSER_ALIAS      8
#define WLUSER_SQUELCHED  16

typedef struct tagWORUSER {
    char           Userid[UIDSIZ];
    char           Alias[UIDSIZ];
    unsigned short BoardNumber;
    unsigned long  UserNumber;
    unsigned short Age;
    short          Flags;
} WORUSER, *pWORUSER;

typedef struct tagWORNODE {
    char           ID[WBOASIZ];
    char           Name[BBSSIZ];
    char           Phone[WPHOSIZ];
    char           City[CITSIZ];
    char           Sysop[UIDSIZ];
    char           Blurb[BLUSIZ];
    char           ipaddr[BLUSIZ];
    char           webaddr[BLUSIZ];
    unsigned short Number;
    short          Timezone;
    short          Rating;
} WORNODE, *pWORNODE;

typedef void (*pWORCONNECT)(void);
typedef void (*pWORDISCONNECT)(void);
typedef void (*pWORNODECONNECT)(const WORNODE *);
typedef void (*pWORNODEDISCONNECT)(const WORNODE *);
typedef void (*pWORCOMMANDHANDLER)(short, unsigned int, void *);
typedef void (*pWORSQUELCHHANDLER)(short, unsigned int, void *);

typedef struct tagWORMODULE {
    char               wappid[WAPSIZ];
    char               name[MNMSIZ];
    pWORCONNECT        conrou;
    pWORDISCONNECT     disrou;
    pWORNODECONNECT    oconrou;
    pWORNODEDISCONNECT odisrou;
    pWORCOMMANDHANDLER cmdrou;
    pWORSQUELCHHANDLER squrou;
} WORMODULE, *pWORMODULE;

/* WORLNK.dll [DATA] imports */
WORLNK_DATA char           worGlobal;
WORLNK_DATA unsigned int   worNodeNUM;
WORLNK_DATA HMCVFILE       wormsg;
WORLNK_DATA char           worRatings[WNUMRAT][WRATSIZ];
WORLNK_DATA int          (*worGlobalHDL)(void);
WORLNK_DATA void         (*worGlobalHelpHDL)(void);
WORLNK_DATA void         (*worUsrAddHook)(const char *);
WORLNK_DATA void         (*worUsrRemHook)(const char *);
WORLNK_DATA void         (*worUserInvis)(const char *, short);
WORLNK_DATA GBOOL        (*worPreUsrDelHook)(const char *);

/* WORLNK.dll functions (called via thunks) */
void           worInitialize(void);
GBOOL          worConnected(void);
GBOOL          worNodeLinked(const char *id);
GBOOL          worNodeSquelched(const char *id);
unsigned short worRegisterModule(const WORMODULE *moddat);
void           worSend(const char *wappid, short cmdnum, unsigned int length, const void *string);
void           worSendFDA(const char *wappid, short cmdnum, unsigned int length, const void *string, const struct flddef *fdef);
void           worConvertFDA(const struct flddef *fdef);
char          *worDomain(void);
char          *worRatingKey(const char *rating);
char          *worRatingKeyBynum(int number);
GBOOL          worRatingHaskeyUseridBynum(const char *uid, unsigned int rnum);
GBOOL          worRatingHaskeyBynum(unsigned int rnum);
void           worUserAssignNum(const char *uid);
void           worUserDeleteNum(const char *uid);
const char    *worUseridUnmake(const char *wuid);
unsigned long  worUseridToNumber(const char *uid);
const char    *worNumberToUserid(unsigned long num);
unsigned long  worAliasToNumber(const char *alias);
const char    *worNumberToAlias(unsigned long num);
const char    *worUseridToAlias(const char *uid);
const char    *worUserToUserid(const char *u);
const char    *worUserToAlias(const char *u);
GBOOL          worGetUserInfo(WORUSER *info, const char *uid);
GBOOL          worGetUserInfoByAlias(WORUSER *info, const char *alias);
GBOOL          worGetUserInfoByNumber(WORUSER *info, unsigned long num);
GBOOL          worUserFirstLocal(WORUSER *info);
GBOOL          worUserNextLocal(WORUSER *info);
GBOOL          worUserFirstNode(WORUSER *info, const char *board);
GBOOL          worUserNextNode(WORUSER *info);
long           worUsers(void);
long           worUsersLocal(void);
long           worUsersNode(const char *board);
long           worUsersWorld(void);
GBOOL          worNodeFirst(WORNODE *info);
GBOOL          worNodeNext(WORNODE *info);
int            worNodeFind(WORNODE *info, const char *id);
GBOOL          worNodeInfo(WORNODE *info, const char *id);
GBOOL          worNodeInfoBynum(WORNODE *info, unsigned short num);

#ifdef __cplusplus
}
#endif

#endif /* WORLNK_H */
