/***************************************************************************
 *                                                                         *
 *   TTIVINT.H                                                             *
 *                                                                         *
 *   Internal header for TTIVID.DLL (recovered; Borland C++ 5.0 build).    *
 *                                                                         *
 *   TTI live video / audio server for Worldgroup.  Three client/server    *
 *   agents talk to the Windows client:                                    *
 *        TTIVIDB  - broadcaster (camera / microphone side)                *
 *        TTIVIDR  - receiver (viewer side)                                *
 *        TTIVIDS  - sysop / status side                                   *
 *   plus a set of exported vid*() / vod*() / vac*() entry points used by  *
 *   the web gateway and other modules.                                    *
 *                                                                         *
 *   The WGSERVER.EXE / GALGSBL.DLL interface is declared here by hand,    *
 *   with the types the 1999 Worldgroup 3.x headers used (16-bit GBOOL     *
 *   returns, SHORT channel arguments for the block allocator, ...).       *
 *                                                                         *
 ***************************************************************************/

#ifndef TTIVINT_H
#define TTIVINT_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dos.h>
#include <dir.h>
#include <io.h>

#include "ttivid.h"
#include "ttivod.h"

typedef char           CHAR;
typedef unsigned char  UCHAR;
typedef short          SHORT;
typedef unsigned short USHORT;
typedef int            INT;
typedef unsigned int   UINT;
typedef long           LONG;
typedef unsigned long  ULONG;
typedef short          GBOOL;
typedef void           VOID;

#define TRUE  1
#define FALSE 0

#define DLLIMP __declspec(dllimport)

/*--- client/server engine (GCSP.H / GCSPSRV.H) ---------------------------*/

#define SIDSIZ   5                 /* sysid size                           */
#define AIDSIZ   9                 /* appid size                           */
#define UIDSIZ  30                 /* usrid size                           */
#define SFXSIZ  40                 /* suffix size                          */

struct saunam {                    /* name of dynapak in "structure form"  */
     CHAR sysid[SIDSIZ];
     CHAR appid[AIDSIZ];
     CHAR usrid[UIDSIZ];
     CHAR flags;
     CHAR suffix[SFXSIZ];
};

struct agent {                     /* agent information structure          */
     CHAR appid[AIDSIZ];
     VOID (*read)(INT direction,struct saunam *dpknam);
     VOID (*write)(struct saunam *dpknam,USHORT length,VOID *value);
     VOID (*xferdone)(VOID);
     VOID (*abort)(VOID);
};

struct flddef {                    /* field definition (CVTAPI.H)          */
     ULONG type;
     INT nelem;
     INT offset;
     struct flddef *substruct;
};

#define CVTFLD_END      0
#define CVTFLD_CHAR     1
#define CVTFLD_SHORT    2
#define CVTFLD_LONG     3
#define CVTFLD_DDATE    8
#define CVTFLD_DTIME    9
#define CVTFLD_STRUCT   0x10

#define ISGCSU 0x00800000L         /* user is a C/S client                 */

struct user {                      /* volatile per-user info (partial)     */
     ULONG flags;
};

struct usracc {                    /* user account (partial)               */
     CHAR userid[UIDSIZ];
};

/*--- KERNEL32 (declared here to keep WINDOWS.H typedefs out) ---------------*/

void * __stdcall LoadLibraryA(const char *lpLibFileName);
void * __stdcall GetProcAddress(void *hModule,const char *lpProcName);

/*--- WGSERVER.EXE data -------------------------------------------------*/

extern DLLIMP INT usrnum;
extern DLLIMP INT othusn;
extern DLLIMP INT nterms;
extern DLLIMP INT greqid;
extern DLLIMP CHAR *usaptr;
extern DLLIMP CHAR *othuap;
extern DLLIMP CHAR *rsptmp;
extern DLLIMP struct saunam *namtmp;
extern DLLIMP CHAR input[];
extern DLLIMP INT margc;
extern DLLIMP CHAR *margv[];
extern DLLIMP struct saunam *rqdptr; /* (struct reqdat *, saunam first) */
extern DLLIMP VOID *accbb;
extern DLLIMP CHAR bturno[];       /* GALGSBL.DLL                          */

/*--- WGSERVER.EXE functions ------------------------------------------------*/

VOID *alcblok(USHORT qty,UINT size);
VOID *ptrblok(VOID *blk,SHORT index);
struct user *usroff(INT unum);
struct usracc *uacoff(INT unum);
INT  onsys(CHAR *userid);
VOID curusr(INT newunum);
INT  haskey(CHAR *keynam);
INT  hasmkey(INT msgnum);
INT  uhskey(CHAR *uid,CHAR *keynam);
VOID givkey(CHAR *uid,CHAR *keynam);
VOID rmvkey(CHAR *uid,CHAR *keynam);
INT  getlst(CHAR *uid,CHAR *keylist);
CHAR *spr(CHAR *fmt,...);
VOID shocst(CHAR *brief,CHAR *detail,...);
VOID *opnmsg(CHAR *filnam);
VOID setmbk(VOID *mbk);
VOID rstmbk(VOID);
VOID clsmsg(VOID *mbk);
CHAR *stgopt(INT msgnum);
GBOOL ynopt(INT msgnum);
CHAR *scnmdf(CHAR *mdfnam,CHAR *linnam);
GBOOL sameas(CHAR *stg1,CHAR *stg2);
GBOOL sameto(CHAR *shorts,CHAR *longs);
GBOOL samein(CHAR *shorts,CHAR *longs);
GBOOL samepatu(CHAR *sau1,CHAR *sau2,GBOOL exact);
VOID stlcpy(CHAR *dest,CHAR *source,INT nbytes);
VOID stlcat(CHAR *dest,CHAR *source,INT nbytes);
VOID stzcpy(CHAR *dest,CHAR *source,INT nbytes);
CHAR *skpwht(CHAR *stg);
CHAR *skpwrd(CHAR *stg);
VOID b2ccpy(CHAR *dest,CHAR *source,INT nbytes);
VOID c2bcpy(CHAR *dest,CHAR *source,INT nbytes);
INT  itemcnt(CHAR *stg);
INT  itemcntd(CHAR *stg,CHAR *delims);
CHAR *itemidx(CHAR *stg,INT index);
CHAR *itemidxd(CHAR *stg,INT index,CHAR *delims);
VOID parsin(VOID);
VOID rstrin(VOID);
VOID *rtkick(INT time,VOID (*rouptr)(VOID));
USHORT today(VOID);
USHORT now(VOID);
INT  cofdat(USHORT date);
CHAR *nctime(USHORT time);
GBOOL fnd1st(struct ffblk *fb,CHAR *filspc,INT attr);
GBOOL fndnxt(struct ffblk *fb);
GBOOL fndfile(struct ffblk *fb,CHAR *filspc,INT attr);
GBOOL stdchk(CHAR *fname);
VOID gdedcrd(CHAR *uid,LONG amount,INT asmuch,INT real);
LONG gtstcrd(CHAR *uid,LONG amount,INT asmuch);
VOID *dfaOpen(CHAR *filnam,UINT maxlen,CHAR *owner);
VOID dfaClose(VOID *dfap);
VOID dfaSetBlk(VOID *dfap);
VOID dfaRstBlk(VOID);
GBOOL dfaQuery(VOID *key,INT keynum,INT qrynum);
GBOOL dfaQueryNP(INT qrynum);
LONG dfaAbs(VOID);
VOID dfaGetAbsLock(VOID *recptr,LONG abspos,INT keynum,INT lock);
GBOOL dfaAcqLock(VOID *recptr,VOID *key,INT keynum,INT obtopt,INT loktyp);
VOID dfaUpdate(VOID *recptr);
VOID dfaInsert(VOID *recptr);
VOID dfaDelete(VOID);
VOID hook_connect(VOID (*rou)(VOID));
VOID hook_disconnect(VOID (*rou)(VOID));
VOID hook_shutdown(VOID (*rou)(VOID));
VOID hook_cleanup(VOID (*rou)(VOID));
VOID hook_delacct(GBOOL (*rou)(CHAR *uid));
VOID register_agent(struct agent *agdptr);
VOID register_dpkfda(CHAR *appid,CHAR *dpkname,struct flddef *fda);
VOID curreq(INT reqid);
GBOOL ismyreq(INT reqid,CHAR *appid);
VOID rejectreq(VOID);
VOID ok2write(CHAR *filespec);
GBOOL qroom(INT chan,INT priority);
GBOOL iswrite(VOID);
VOID cycleme(VOID (*cycaddr)(VOID));
CHAR *cnvs2d(struct saunam *dpk);
CHAR *cnvd2s(CHAR *stg,struct saunam *dpk);
VOID rsp2read(struct saunam *name,USHORT length,VOID *value,struct flddef *fda);
VOID rsp2write(GBOOL ok,USHORT length,VOID *data,struct flddef *fda);
VOID senddpk(INT chan,CHAR *dstapp,INT priority,struct saunam *dpknam,
             USHORT length,VOID *value,struct flddef *fda);

/*--- database records --------------------------------------------------*/

struct brolvl {                    /* broadcaster access level             */
     CHAR key[16];                 /*   key required                       */
     SHORT x10;
     LONG rate;
     SHORT x18;
     SHORT talk;
};

struct brorec {                    /* TTIVIDB2.DAT broadcaster record      */
     CHAR userid[30];              /* 0x00                                */
     CHAR desc[40];                /* 0x1E                                */
     SHORT nkeys;                  /* 0x46                                */
     LONG cost;                     /* 0x48                                */
     CHAR paykey[16];                 /* 0x4C                                */
     SHORT lvlmax;                    /* 0x5C                                */
     SHORT rcvtalk;                    /* 0x5E                                */
     struct brolvl lvl[2];         /* 0x60                                */
};

struct vbbrolvl {                  /* VB (client) form of struct brolvl    */
     CHAR key[15];
     SHORT x10;
     LONG rate;
     SHORT x18;
     SHORT talk;
};

struct vbbrorec {                  /* VB (client) form of struct brorec    */
     CHAR userid[29];
     CHAR desc[39];
     SHORT nkeys;
     LONG cost;
     CHAR paykey[15];
     SHORT lvlmax;
     SHORT rcvtalk;
     struct vbbrolvl lvl[2];
};

struct usrrec {                    /* TTIVIDU2.DAT per-user record         */
     CHAR userid[30];              /* 0x000                               */
     CHAR f1E[10];                 /* 0x01E                               */
     CHAR f28[10];                 /* 0x028                               */
     CHAR f32[10];                 /* 0x032                               */
     CHAR info[200];               /* 0x03C                               */
     CHAR f104[10];                /* 0x104                               */
     CHAR f10E[10];                /* 0x10E                               */
     CHAR rsv[20];                 /* 0x118                               */
};

struct vbusrrec {                  /* VB (client) form of struct usrrec    */
     CHAR userid[29];
     CHAR f1E[9];
     CHAR f28[9];
     CHAR f32[9];
     CHAR info[199];
     CHAR f104[9];
     CHAR f10E[9];
};

struct vidfrm {                    /* one video frame (frameFDA)           */
     CHAR type;
     LONG num;
     SHORT len;
     CHAR data[0x1B5A];
};

struct rcvlvl {                    /* receiver's copy of a struct brolvl  */
     CHAR key[16];                 /*   key required                       */
     LONG x10;
     LONG rate;                    /*   credits per minute                 */
     SHORT x18;
     SHORT talk;                   /*   may talk to broadcaster            */
};

struct vodrec {                    /* TTIVIDV1.DAT VOD description record  */
     CHAR desc[60];
     CHAR fname[13];
};

struct cinrec {                    /* TTIVIDS2.DAT session record          */
     CHAR userid[30];              /* 0x00                                */
     CHAR sb[16];                  /* 0x1E "SB_" key                      */
     CHAR ip[16];                  /* 0x2E "IP_" key                      */
     CHAR br[16];                  /* 0x3E broadcaster's "BR_" key       */
     USHORT secs;                  /* 0x4E seconds connected              */
     SHORT mins;                   /* 0x50 minutes charged                */
     SHORT date;                   /* 0x52 cofdat() date                  */
     CHAR time[10];                /* 0x54 nctime() time                  */
     SHORT rate;                   /* 0x5E                                */
     SHORT x60;                    /* 0x60                                */
     SHORT telnet;                 /* 0x62 connected via telnet           */
};

/*--- per-user video state (one block entry per channel) -----------------*/

#define AUDSIZ  5000               /* audio staging buffer size            */

struct audbuf {                    /* staged audio from one side           */
     CHAR data[AUDSIZ];            /*   audio bytes                        */
     SHORT len;                    /*   bytes staged                       */
     SHORT rate;                   /*   sample format / rate               */
     SHORT seq;                    /*   sequence / packet id               */
     SHORT reqs[3];                /*   pending client requests (FIFO)     */
     SHORT nreqs;                  /*   number of pending requests         */
};

struct audpkt {                    /* audio dynapak exchanged with client  */
     CHAR type;                    /*   'S' = sound                        */
     CHAR pad;
     SHORT rate;
     SHORT seq;
     SHORT len;                    /*   bytes in data[]                    */
     CHAR data[0x1B58];
};

struct vidusr {
     SHORT vidon;                  /* 0x0000 receiving video              */
     SHORT sndon;                  /* 0x0002 receiving sound              */
     SHORT bcaster;                /* 0x0004 broadcaster being watched    */
     SHORT pad06;
     LONG lstfrm;                  /* 0x0008 last frame number delivered  */
     struct audbuf rcvaud;         /* 0x000C audio queued to receiver     */
     SHORT pad13A2;
     LONG vacct;                   /* 0x13A4                              */
     CHAR ipkey[0x1E];             /* 0x13A8                              */
     SHORT camera;                  /* 0x13C6                              */
     SHORT nkeys;                  /* 0x13C8                              */
     SHORT pad13CA;
     struct vidfrm frame;          /* 0x13CC last video frame             */
     LONG frmnum;                  /* 0x2F30 frame number                 */
     SHORT frmlen;                 /* 0x2F34 frame length                 */
     SHORT brocfg[3];              /* 0x2F36 broadcaster config           */
     SHORT vidcfg[3];              /* 0x2F3C video config                 */
     struct audbuf broaud;         /* 0x2F42 audio from broadcaster       */
     SHORT brosnd;                  /* 0x42D8 broadcaster sending audio    */
     SHORT pad42DA;
     LONG height;                  /* 0x42DC video height                 */
     LONG width;                   /* 0x42E0 video width                  */
     LONG flags;                   /* 0x42E4 VUF_xxx                      */
     SHORT nrcv;                  /* 0x42E8                              */
     struct cinrec cin;            /* 0x42EA call-in (session) record     */
     SHORT pad434E;
     LONG lstchg;                   /* 0x4350 time of last charge (1/100s) */
     CHAR rcvuid[0x1E];           /* 0x4354 user-ID                      */
     CHAR pad4372[4];
     SHORT lstmode;                  /* 0x4376 list mode                    */
     CHAR pad4378[0x64];
     struct rcvlvl lvl;            /* 0x43DC access level being received  */
     struct brorec bro;            /* 0x43F8 broadcaster record (own)     */
     CHAR lstfilt[0xFF];             /* 0x4490                              */
     CHAR info[0x1E];              /* 0x458F                              */
     UCHAR peep[0x20];             /* 0x45AD sysop "peep" bits            */
     CHAR upload[0x0F];            /* 0x45CD                              */
};

#define VUF_BCAST   0x00000001L    /* broadcasting                         */
#define VUF_RCVING  0x00000002L    /* receiving                            */
#define VUF_TALK    0x00000004L    /* talking                              */
#define VUF_LIST    0x00000008L    /* wants list updates                   */
#define VUF_DONE    0x00000010L    /* send "D" (done) at next read         */
#define VUF_SUPER   0x00000040L    /* super-user (status) view             */
#define VUF_WAIT    0x00000080L    /* send "W" at next read                */
#define VUF_SYSOP   0x00000100L    /* sysop view                           */

#define vusr(n) ((struct vidusr *)ptrblok(vidblk,n))

/*--- cross-file globals -------------------------------------------------*/

extern struct flddef vidcfgFDA[];
extern struct flddef sndcamFDA[];
extern struct flddef audpktFDA[];
extern struct flddef frameFDA[];
#ifndef TTIVID_C                  /* (TTIVID.C defines these, in BSS order) */
extern VOID *cindat;               /* TTIVIDS2.DAT                         */
extern VOID *vodmsg;               /* TTIVOD.MCV                           */
extern VOID (*vidWebCallBack)(INT unum,INT event,CHAR *text);
extern VOID *vidmsg;               /* TTIVID.MCV                           */
extern VOID *usrdfa;               /* TTIVIDU2.DAT                         */
extern VOID *brodfa;               /* TTIVIDB2.DAT                         */
extern VOID *voddfa;               /* TTIVIDV1.DAT                         */
extern CHAR *voddir;               /* VOD file directory                   */
extern struct usrrec usrrec;       /* TTIVIDU2.DAT record buffer           */
extern struct vbusrrec vbusrrec;   /* client form of usrrec                */
extern struct audpkt audrsp;       /* audio response buffer                */
extern struct brorec brorec;       /* TTIVIDB2.DAT record buffer           */
extern GBOOL postaud;              /* post disconnects to audit trail      */
extern CHAR *brokey;               /* key required to broadcast            */
extern VOID *vidblk;               /* per-channel struct vidusr block      */
extern struct vodrec vodrec;       /* TTIVIDV1.DAT record buffer           */
#endif
extern struct flddef vbbroFDA[];
extern struct flddef vbusrFDA[];

/* ttividlo.c */
GBOOL isbro(INT unum);
GBOOL isrcv(INT unum);
GBOOL issuper(INT unum);
GBOOL issysop(INT unum);
GBOOL talking(INT unum);
VOID dropall(VOID);
VOID rcvdone(INT unum);
VOID setcinkeys(INT unum,SHORT bcaster);
VOID chgmin(SHORT unum);

/* ttividr.c */
VOID sndchat(INT bcaster,INT from,CHAR *fromid,CHAR *msg);
GBOOL rcvaudrd(VOID);
GBOOL rcvfrmrd(VOID);
GBOOL rcvpend(VOID);
VOID rcvcyc(VOID);
VOID bropend(VOID);

/* ttividb.c */
CHAR *fndkey(CHAR *uid,CHAR *prefix);
VOID rcvsvc(INT bcaster);
GBOOL brochk(VOID);
GBOOL broaudrd(VOID);
VOID brocyc(VOID);

/* ttivids.c */
VOID bro2vb(VOID);
VOID usr2vb(VOID);
VOID updlst(VOID);
VOID bldlst(VOID);
GBOOL rmvkeys(CHAR *uid,CHAR *prefix);

/* ttividlo.c (continued) */
GBOOL getbrorec(CHAR *uid);
GBOOL hasbrokey(CHAR *key);

/* ttivid.c */
CHAR *vidWebReceive(INT bcaster,INT unum,CHAR *uid,SHORT probe,LONG vacct);
INT vidSysopInformation(INT n,CHAR *buf);
VOID vidChatClear(INT bcaster);
LONG hundths(VOID);
INT  vacGetTimeLeft(CHAR *uid);

/* ttividr.c */
VOID rcvstart(CHAR *userid);
VOID rcvtalk(CHAR *msg);
VOID sndcam(CHAR *cfg);
VOID rcvvidcfg(CHAR *cfg);
VOID getfrm(VOID);
VOID rcvsound(struct audpkt *pkt);
VOID rdones(VOID);

/* ttividb.c */
VOID setbrocfg(CHAR *cfg);
VOID gonbro(CHAR *stg);
VOID valuid(CHAR *stg);
VOID setkeys(CHAR *stg);
VOID gbroas(CHAR *uid);
VOID brotalk(CHAR *msg);
VOID brosound(struct audpkt *pkt);
VOID rexist(VOID);
VOID broread(VOID);
VOID bdones(VOID);
VOID viddon(VOID);

/* ttivids.c */
VOID sysbro(SHORT mode,CHAR *stg);
VOID updbro(struct vbbrorec *vb);
VOID delbro(CHAR *uid);
VOID getbro(VOID);
VOID sysinf(CHAR *stg);
VOID upduid(struct vbusrrec *vb);
VOID deluid(CHAR *uid);
VOID getusr(SHORT mode,CHAR *stg);

/* ttividlo.c */
VOID vidnop1(VOID);
VOID vidnop2(VOID);
VOID brodone(VOID);
VOID rcvbegin(INT unum,INT bcaster,SHORT charge);
VOID chgcyc(VOID);
VOID canuse(CHAR *appid);

/* ttivid.c */
GBOOL vidReceiving(CHAR *uid);
VOID vidVideoOff(INT unum);
VOID lstall(CHAR *list);
VOID lstpeep(CHAR *list);
VOID lstreg(CHAR *list);
GBOOL webok(VOID);
VOID clientver(CHAR *dpk);
VOID getbrokey(CHAR *uid);
VOID setbrokey(CHAR *uid,CHAR *key);
VOID setvoddesc(CHAR *fname,CHAR *desc);
VOID vodcln(VOID);

/* ttivac.c */
VOID vacOpenDatabase(VOID);
VOID vacCloseDatabase(VOID);
VOID vacCleanupDatabase(VOID);
VOID vacGiveTime(CHAR *uid,LONG minutes);
ULONG vacGetSecondsGMT(VOID);

#endif /* TTIVINT_H */
