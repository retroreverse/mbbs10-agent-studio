/***************************************************************************
 *                                                                          *
 *   WORLNKIN.H                                                             *
 *                                                                          *
 *   Internal header for WORLNK.DLL (recovered; MSVC 14.44 build).          *
 *                                                                          *
 *   WORLNK.DLL is the WorldLink (MajorLink) client: it links this board    *
 *   to a WorldLink server so registered WorldLink modules can exchange     *
 *   commands and files with other nodes, keeps the in-memory node and      *
 *   user directories, the squelch list, and the WorldLink sysop screens.   *
 *                                                                          *
 ***************************************************************************/

#ifndef WORLNK_INT_H
#define WORLNK_INT_H

#define _CRT_SECURE_NO_WARNINGS
#include "stdio.h"
#include "string.h"
#include "ctype.h"
#include "direct.h"
#include "io.h"
#include "errno.h"
#include "sys/timeb.h"
#include "time.h"

#include "gcomm.h"
#ifdef WOR_CORE_STATE
GBOOL dialing={0};
GBOOL wconnected={0};
SHORT dispatchingCommand={0};
LONG creditsRemaining={0};
LONG daysleft={0};
UINT worBuffSize={0};
SHORT worCommand={0};
#endif
#include "majorbbs.h"
#include "smbapi.h"
#include "worldlnk.h"
#include "worlnkm.h"

/*--- worcomn.c -----------------------------------------------------------*/

#define MAXSQU      5000           /* max entries on the squelch list      */
#define SQUFILE     "WORSQU.TXT"   /* squelch list file                    */

struct worcpy {                    /* WORCOPY2.DAT queued file copy        */
     SHORT priority;               /* priority (lower = sooner)            */
     CHAR from[GCMAXPTH];          /* source file                          */
     CHAR to[GCMAXPTH];            /* destination file                     */
     SHORT deldon;                 /* delete source when done              */
};

#ifdef WOR_DEFINE_LINK_STATE
extern INT linkDisplayStage;       /* restored after transport recovery    */
extern INT transferModuleId;       /* state for binary packet processing   */
extern INT reservedLinkState;      /* cleared during configuration         */
extern CHAR domnam[WBOASIZ];
extern INT dialStatus;             /* -1 idle, 1 dialing                   */
extern INT warningMinutesLeft;     /* 999 disables the countdown           */
extern INT currentCallSlot;        /* -2 manual, -1 idle, else slot        */
extern INT manualStartHHMM;        /* manual call countdown starts here    */
extern INT startupWeekday;         /* day captured during configuration    */
extern INT warningHHMM;
extern INT wormodn;
extern SHORT outOfCredits;
extern struct ournode ournode;
extern DFAFILE*cpybb;
extern DFAFILE*scheduleDb;
extern struct lnkinfo lnkinfo;
extern struct lnkcfg cfgrec;
extern struct calrec calrec;
extern VOID*terminalStorage;       /* reserved, 72 bytes per terminal      */
extern CHAR*cpybuf;
extern INT loginTimeoutMinutes;
extern INT channelRetrySeconds;    /* delay after freeing a channel        */
extern DFAFILE*cfgbb;
extern struct lgnscr lgnscr;
extern VOID(*previousInvisHook)(INT);
extern VOID(*oldhdl)(VOID);
#endif
extern DFAFILE *cpybb;             /* WORCOPY2.DAT                         */
extern CHAR *cpybuf;               /* worCopyFileNOW() transfer buffer     */

CHAR *worPathName(const CHAR *dir,const CHAR *file);
VOID sqlload(VOID);

/*--- worcore.c -----------------------------------------------------------*/

#define WORVER      "4.00"         /* WorldLink client version             */

struct ournode {                   /* this node's identity and settings    */
     CHAR id[WBOASIZ];             /* 0x00 node ID letters                 */
     CHAR *syskey_str;             /* 0x40 SYSKEY                          */
     CHAR *worpass;                /* 0x44 WORPASS                         */
     CHAR *tmpdir;                 /* 0x48 temp file directory             */
     CHAR *webAddress;             /* 0x4C BBSWEB                          */
     CHAR *rating;                 /* 0x50 BBSRAT label                    */
     CHAR *ipAddress;              /* 0x54 BBSIP                           */
     CHAR *blurb;                  /* 0x58 BBSBLU                          */
     CHAR *sysop;                  /* 0x5C BBSSYS                          */
     CHAR *city;                   /* 0x60 BBSCIT                          */
     CHAR *phone;                  /* 0x64 BBSPHO                          */
     CHAR *boardName;              /* 0x68 BBSNAM                          */
};

extern GBOOL wconnected;           /* connected to the hub?                */
extern GBOOL dialing;              /* inside worConnectModule()            */
#ifdef WOR_CORE_STATE
static WORMODULE **wormods={0};
#endif
extern CHAR worbuf2[WBUFSZ];       /* command / response scratch buffer    */
extern LONG daysleft;              /* membership days left                 */

VOID worcmd(SHORT cmdnum,UINT length,VOID *buf);
VOID initLinkServices(VOID);
GBOOL linkStateActive(VOID);
VOID showLinkStage(INT stage);
VOID sendRawLinkBytes(INT len,CHAR *buf);
GBOOL moduleEnabled(const CHAR *wappid);
VOID notifyLinkDisconnect(VOID);

/*--- worlst.c ------------------------------------------------------------*/

struct worlst {                    /* per-channel pick list state          */
     INT state;                    /* 0x00 0=none 1=active 2=waiting       */
     INT xcoord;                   /* 0x04 screen column                   */
     INT ycoord;                   /* 0x08 screen row of first item        */
     INT numlst;                   /* 0x0C number of items                 */
     INT numlst2;                  /* 0x10 number of items (as registered)*/
     CHAR *tlist[WORMAXLST];       /* 0x14 items                           */
     pWORLIST rouptr;              /* 0x78 owner's call-back               */
     INT curidx;                   /* 0x7C current item                    */
     INT lstinp;                   /* 0x80 input bytes seen last poll      */
     INT polcnt;                   /* 0x84 poll counter                    */
};

VOID lstoff(VOID);
VOID lston(VOID);
VOID lstini(VOID);
VOID lstpol(VOID);
VOID lstrst(VOID);
VOID lstdrw(VOID);
VOID lstbeg(VOID);

/*--- worext.c ------------------------------------------------------------*/

#define XFRBLK      4000           /* file transfer block size             */

struct xfrkey {                    /* WORFLTRN.DAT key 2                   */
     USHORT slot;
     LONG filnum;
};

struct worxfr {                    /* WORFLTRN.DAT queued outgoing file    */
     LONG filnum;                  /* 0x000 file number                    */
     USHORT slot;                  /* 0x004 transfer slot                  */
     LONG fsize;                   /* 0x008 file size                      */
     LONG blocks;                  /* 0x00C blocks sent                    */
     LONG nblocks;                 /* 0x010 blocks total                   */
     LONG rate;                    /* 0x014 bytes per second               */
     SHORT cmdnum;                 /* 0x018 command for the other side     */
     SHORT pad1A;
     USHORT ticker;                /* 0x01C btuTicker() at start           */
     USHORT pad1E;                 /* reserved in the queue record         */
     CHAR path[GCMAXPTH];          /* 0x020 file to send                   */
     CHAR rname[13];               /* 0x125 name on the other side         */
     CHAR wappid[WAPSIZ];          /* 0x132 owning module                  */
     pWORFILETRANSFER infrou;      /* 0x13C status call-back               */
};

struct worsnd {                    /* per-slot sending state               */
     LONG count;                   /* 0x000 files queued                   */
     SHORT sending;                /* 0x004 sending a file                 */
     SHORT done;                   /* 0x006 last block sent                */
     SHORT abort;                  /* 0x008 abort requested                */
     struct worxfr rec;            /* 0x00C file being sent                */
     FILE *fp;                     /* 0x14C open file                      */
};

struct worrcv {                    /* per-slot receiving state             */
     SHORT active;                 /* 0x000 receiving a file               */
     INT status;                   /* 0x004                                */
     CHAR filnam[GCSTRFNM];        /* 0x008 local file name                */
     CHAR dlpath[GCMAXPTH];        /* 0x048 local directory                */
     CHAR rfilnam[GCSTRFNM];       /* 0x14D sender's file name             */
     CHAR wappid[WAPSIZ+1];        /* 0x18D owning module                  */
     USHORT date;                  /* 0x198 file date                      */
     USHORT time;                  /* 0x19A file time                      */
     SHORT cmdnum;                 /* 0x19C module command                 */
     FILE *fp;                     /* 0x1A0 open file                      */
     SHORT blkcnt;                 /* 0x1A4 blocks since last ack          */
     LONG totsiz;                  /* 0x1A8 file size                      */
     LONG blocks;                  /* 0x1AC blocks received                */
     LONG totalBlocks;                    /* 0x1B0                         */
     LONG rate;                    /* 0x1B4 bytes per second               */
     SHORT pad1B8;
     USHORT ticker;                /* 0x1BA btuTicker() at start           */
     SHORT aborted;                /* 0x1BC                                */
     INT chunk;                    /* 0x1C0 blocks per FST_CHUNK           */
};

VOID sndblks(INT slot);
VOID sndinf(INT slot,LONG how);
LONG sndopen(INT slot);
VOID rcvinfo(INT slot);
VOID abortFileSend(INT slot,INT reason);
VOID rejectUnknownFileModule(INT slot);
VOID reportReceiverError(INT slot);
VOID reportReceiverFull(INT slot);
VOID confirmFileDelivery(INT slot);
VOID sendNextBlockPair(INT slot);
VOID startFileBlocks(INT slot);
VOID finishFileReceive(INT slot,UINT length,CHAR *data);
VOID acceptFileOffer(INT slot,CHAR *stg);
VOID receiveFileBlock(INT slot,UINT length,CHAR *data);
VOID cancelFileReceive(INT slot);
VOID initFileTransfers(VOID);

/*--- worlnk.c (link state) -------------------------------------------------*/

#define NSCHED      10             /* call schedule entries per day        */
#define NLGN        20             /* login script expect/send pairs       */

struct phone {                     /* hub phone/address entry              */
     CHAR number[30];              /* 0x00 number or host name             */
     SHORT script;                 /* 0x1E use login script                */
     INT chan;                     /* 0x20 highest channel to dial on      */
     INT chan2;                    /* 0x24 lowest channel to dial on       */
     SHORT hangup;                 /* 0x28 bump a user off if needed       */
     LONG baud;                    /* 0x2C baud rate                       */
};

struct schent {                    /* call schedule entry                  */
     USHORT start;                 /* 0x000 HHMM start                     */
     USHORT end;                   /* 0x002 HHMM end                       */
     USHORT ntries;                 /* 0x004 max dial attempts             */
     SHORT completed;                     /* 0x006                         */
     CHAR name[35];                /* 0x008                                */
     CHAR desc[150];               /* 0x02B                                */
     CHAR hosts[5][30];            /* 0x0C1                                */
};

struct schday {                    /* WORLNK2.DAT: one day's schedule      */
     SHORT day;                    /* 0x000                                */
     struct schent ent[NSCHED];    /* 0x002                                */
     CHAR dayname[10];             /* 0xD72                                */
};

struct lgnscr {                    /* login script                         */
     CHAR send[3][35];
     CHAR exp[NLGN][20];           /* expect strings                       */
     CHAR snd[NLGN][35];           /* responses                            */
};

struct calrec {                    /* current call record                  */
     CHAR id[WBOASIZ];             /* 0x00 our node ID                     */
     USHORT date;                  /* 0x40 date of call                    */
     USHORT pad42;
     CHAR time[18];                /* 0x44 time of call                    */
     SHORT avgDelaySeconds;        /* 0x56 avg delay (secs)                */
     SHORT avgDelayHundredths;     /* 0x58 avg delay (hundredths)          */
     LONG avgCps;                  /* 0x5C                                 */
     SHORT errors;                 /* 0x60                                 */
     LONG peakUsers;               /* 0x64 max users online                */
     LONG reservedCount;           /* 0x68                                 */
     LONG baud;                    /* 0x6C                                 */
     SHORT chan;                   /* 0x70                                 */
     CHAR ver[12];                 /* 0x72 client version                  */
     SHORT probePending;           /* 0x7E speed test sent                 */
     LONG delaySeconds;            /* 0x80                                 */
     LONG delayHundredths;         /* 0x84                                 */
     ULONG cps;                    /* 0x88                                 */
     LONG probeCount;              /* 0x8C                                 */
     LONG probeStartHundredths;    /* 0x90                                 */
     LONG probeEndHundredths;      /* 0x94                                 */
};

struct lnkcfg {                    /* WORLNKV2.DAT configuration record    */
     SHORT key;                    /* 0x00                                 */
     USHORT warnmin;               /* 0x02 minutes of hang-up warning      */
     SHORT noidle;                 /* 0x04 don't hang up when idle         */
     INT minusr;                   /* 0x08 min users to stay connected     */
     SHORT cntall;                 /* 0x0C count users with flags&1 too    */
     INT idlmin;                   /* 0x10 idle minutes before hang-up     */
     CHAR key2[16];                /* 0x14 key counted as WorldLink user   */
     CHAR dialpfx[15];             /* 0x24 modem dial prefix               */
     CHAR x25dial[5];              /* 0x33 X.25 dial prefix                */
     CHAR reserved;
     CHAR domain[WBOASIZ];
     CHAR rsv[3];
};

extern struct calrec calrec;
extern struct lnkcfg cfgrec;
extern struct lgnscr lgnscr;
extern struct ournode ournode;     /* this node                            */
extern INT domtyp;
extern GBOOL worinit;
extern struct schent *schrec;
extern struct phone *phonerec;     /* entry being dialed                   */

struct lnkinfo {
     SHORT channelFreed;           /* 0x00 channel freed for retry         */
     INT state;                    /* 0x04 link state (0 = not linked)     */
     LONG secondsLeft;             /* 0x08 connect seconds remaining       */
     INT attemptLimit;             /* 0x0C dial attempts allowed           */
     INT attempts;                 /* 0x10 dial attempts made              */
     SHORT reservedDialFlag;       /* 0x14                                 */
     INT channel;                  /* 0x18 channel the hub link is on      */
     SHORT usingX25;               /* 0x1C dialing over X.25               */
     INT scheduleSlot;             /* 0x20                                 */
     INT scheduleDay;              /* 0x24                                 */
     INT totalAttempts;            /* 0x28                                 */
};
extern struct lnkinfo lnkinfo;
#define linked    lnkinfo.state
#define timleft   lnkinfo.secondsLeft
#define maxtry    lnkinfo.attemptLimit
#define tries     lnkinfo.attempts
#define worchn    lnkinfo.channel
extern DFAFILE *scheduleDb;        /* WORLNK2.DAT                          */
extern SHORT outOfCredits;         /* no credits                           */
extern INT manualStartHHMM;        /* manual call countdown starts here    */
extern INT currentCallSlot;        /* -2 manual, -1 idle, else slot        */
extern INT dialStatus;             /* dial in progress (-1 = no)           */
extern INT transferModuleId;       /* state for binary packet processing   */
extern INT linkDisplayStage;       /* restored after transport recovery    */
extern CHAR domnam[WBOASIZ];       /* virtual domain name                  */
extern INT wormodn;                /* our register_module() number         */
extern INT domtyp;                 /* domain type (DOMTYP option)          */
extern GBOOL worinit;              /* worInitialize() done?                */
extern SHORT dispatchingCommand;   /* inside an incoming module callback   */

VOID worhup(VOID);
VOID advanceHubDial(VOID);
VOID worcfg(VOID);
GBOOL freeDialChannel(VOID);
VOID lnkrtk(VOID);
VOID planScheduleWarning(VOID);
VOID armLoginReprompt(VOID);
VOID broadcastHangupWarning(VOID);
VOID reconcileDialState(VOID);
VOID processLoginLine(VOID);
VOID confirmHubConnection(VOID);
GBOOL channelAvailableForDial(INT unum);
VOID reprmp(VOID);
VOID rndpsw(CHAR *rec);

/*--- shared module callbacks and APIs --------------------------------------*/

VOID refreshRemoteSquelches(VOID);
INT registerTransferModule(VOID);
CHAR *tcpUserForAlias(const CHAR *alias);
CHAR *tcpAliasForUser(const CHAR *uid);
VOID setWarningTime(CHAR *tm);
GBOOL allowUserRemoval(const CHAR *uid);
VOID defaultUserAdded(const CHAR *uid);
VOID defaultUserRemoved(const CHAR *uid);
VOID initDirectories(UINT remoteCache,UINT localCache,UINT nodeCache);
VOID sendLocalUserList(VOID);
VOID wordis(VOID);
VOID woronc(const WORNODE *node);
VOID worodc(const WORNODE *node);
VOID worsqu(SHORT cmdnum,UINT length,VOID *buf);
GBOOL worlon(VOID);
GBOOL defaultLinkInput(VOID);
VOID worsts(VOID);
VOID worfin(VOID);
VOID wornop(VOID);
extern LONG creditsRemaining;      /* balance last supplied by the hub     */
extern USHORT localBoardNumber;    /* our node number                      */
extern GBOOL wordbg;
struct schday *scheduleForDay(USHORT day);
INT currentScheduleIndex(VOID);
VOID registerLinkScreens(VOID);
VOID loadDialPlan(VOID);
VOID registerAdminAgent(VOID);
VOID installPageHooks(VOID);
VOID wtReceiveBytes(INT x,CHAR *buf,INT len);
VOID bindTcpServices(VOID);
VOID copyTcpDomain(CHAR *buf,INT len);
VOID copyTcpHost(CHAR *buf,INT len);
VOID setUserVisibility(CHAR *uid,GBOOL invis);
VOID startHubTransport(INT unum);
VOID resetHubTransport(VOID);
VOID recordCurrentCall(INT done,CHAR *stg);
VOID recordScheduledCall(USHORT day,INT idx,INT done,CHAR *stg);
VOID loadPhoneScript(struct lgnscr *scr,struct phone *ph);
VOID clearRemoteUsers(VOID);
VOID modsel(const CHAR *waps);
VOID replyStatusVariable(CHAR *dpk);
VOID sndget(USHORT slot,struct worxfr *dst);
VOID rcvget(INT slot,struct worrcv *dst);
VOID getPhoneEntry(struct phone *ph,INT idx);
VOID savePhoneEntry(struct phone *ph,INT idx);
USHORT defaultPhoneIndex(VOID);
VOID setDefaultPhone(USHORT idx);
VOID saveScheduleDay(struct schday *sd);
VOID loadLoginScript(struct lgnscr *scr,INT idx);
VOID saveLoginScript(struct lgnscr *scr,INT idx);
INT dispatchGlobalCommand(VOID);
INT wtFlushPending(INT x);
VOID wtResetChannel(INT x);
VOID wtPollChannels(VOID);
VOID wtCloseChannels(VOID);
VOID wtSendSyncBurst(INT x);
VOID wtInitChannels(INT n,VOID *snd,VOID *rcv,VOID *err,INT cache,INT ringsz,SHORT autobk,INT pool);
VOID wtSendData(INT x,VOID *pkt,INT len);
VOID wtSendPriority(INT x,VOID *pkt,INT len);
#ifndef WOR_TRANSFER_STATE
extern INT xfrmod;
#endif

GBOOL isRemoteSysop(const CHAR *uid);
VOID savePhoneBook(VOID);
VOID clearFileTransfers(INT slot);
VOID postLinkEvent(CHAR *stg);
VOID extendWarningTime(INT mins);
struct phone *resolveHubPhone(const CHAR *phone);
VOID applyHubVisibility(CHAR *stg);
VOID saveLinkConfig(VOID);
VOID refreshLinkStatus(VOID);
VOID markCreditsExhausted(VOID);
VOID removeNodeUsers(const WORNODE *node);

#endif                             /* WORLNK_INT_H                         */
