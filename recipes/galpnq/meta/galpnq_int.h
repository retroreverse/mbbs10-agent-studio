/*
 * galpnq_int.h -- Internal structures, constants, shared globals, and module
 *                 prototypes for GALPNQ.DLL.
 */
#ifndef GALPNQ_INT_H
#define GALPNQ_INT_H

#define _CRT_SECURE_NO_WARNINGS
#define _CRT_NONSTDC_NO_WARNINGS

#ifndef NOINL
#define NOINL __declspec(noinline)
#endif

#include <ctype.h>
#include <direct.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "wgserver.h"
#include "galgsbl.h"
#include "galme.h"
#include "galpnq.h"

#define CYCLE    240
#define PNAMSIZ  26
#define PDESCSIZ 40
#define ASTGSIZ  65
#define QTXTSIZ  2000
#define ANSTSIZ  1000
#define MAXCHOICES 16
#define MAXQUEST   100

/* Poll types */
#define PTYPE_POLL  1
#define PTYPE_QUEST 2

/* Poll flags */
#define PF_SBRNCH  0x0001
#define PF_OPEN    0x0002
#define PF_MAINT   0x0004
#define PF_LOCKED  0x0008
#define PF_PCLRDF  0x0010
#define PF_DELETED 0x0020

/* Question types */
#define QT_CCN   1
#define QT_DATE  2
#define QT_DISP  3
#define QT_MC    4
#define QT_NUM   5
#define QT_OER   6
#define QT_TF    7
#define QT_YN    8
#define QT_UA    9

/* Question flags */
#define QF_BRNCH  0x0001
#define QF_EXMPT  0x0002
#define QF_UPDFLG 0x0004
#define QF_CLRSCN 0x0008

/*--------------------------------------------------------------------------*/
/* Btrieve record layouts                                                   */
/*--------------------------------------------------------------------------*/
struct pollrec {                          /* 0x1BC = 444 bytes */
    char           pname[PNAMSIZ];        /* +0x000 */
    char           pdesc[PDESCSIZ];       /* +0x01A */
    short          ptype;                 /* +0x042 */
    short          pprior;                /* +0x044 */
    short          pdata;                 /* +0x046 */
    short          preans;                /* +0x048 */
    unsigned short credat;                /* +0x04A */
    unsigned short cldat;                 /* +0x04C */
    char           lkupkey[KEYSIZ];       /* +0x04E */
    char           lgkey[KEYSIZ];         /* +0x05E */
    char           ackey[KEYSIZ];         /* +0x06E */
    short          acatt;                 /* +0x07E */
    char           rskey[KEYSIZ];         /* +0x080 */
    char           grantkey[KEYSIZ];      /* +0x090 */
    char           grantcls[KEYSIZ];      /* +0x0A0 */
    long           grantcrd;              /* +0x0B0 */
    char           grantfil[261];         /* +0x0B4 */
    short          flags;                 /* +0x1BA */
};

struct questrec {                         /* 0xC34 = 3124 bytes */
    short          qnum;                  /* +0x000 */
    char           pname[PNAMSIZ];        /* +0x002 */
    short          qtype;                 /* +0x01C */
    char           astgs[MAXCHOICES][ASTGSIZ]; /* +0x01E */
    short          abnms[MAXCHOICES];   /* +0x42E */
    short          qprev;                 /* +0x44E */
    short          qnext;                 /* +0x450 */
    long           hi;                    /* +0x454 */
    long           lo;                    /* +0x458 */
    short          uafld;                 /* +0x45C */
    short          flags;                 /* +0x45E */
    short          maxsel;                /* +0x460 */
    char           qtext[QTXTSIZ];        /* +0x462 */
};

struct ansrec {                           /* 0x422 = 1058 bytes */
    short          qnum;                  /* +0x000 */
    char           pname[PNAMSIZ];        /* +0x002 */
    char           userid[UIDSIZ];        /* +0x01C */
    char           answer[ANSTSIZ];       /* +0x03A */
};

struct statrec {                          /* 0x038 = 56 bytes */
    char           userid[UIDSIZ];        /* +0x000 */
    char           pname[PNAMSIZ];        /* +0x01E */
};

struct talrec {                           /* 0xC9A = 3226 bytes */
    char           pname[PNAMSIZ];        /* +0x000 */
    short          counts[MAXQUEST][MAXCHOICES]; /* +0x01A */
};

struct akey1 {                            /* 0x01C = 28 bytes (key 1 of abb) */
    short          qnum;                  /* +0x000 */
    char           pname[PNAMSIZ];        /* +0x002 */
};

struct timrec {                           /* 0x01E = 30 bytes */
    char           pname[PNAMSIZ];        /* +0x000 */
    unsigned short moddat;                /* +0x01A */
    unsigned short modtim;                /* +0x01C */
};

struct akey {                             /* 0x03A = 58 bytes */
    char           pname[PNAMSIZ];        /* +0x000 */
    char           userid[UIDSIZ];        /* +0x01A */
    short          qnum;                  /* +0x038 */
};

struct qkey {                             /* 0x01C = 28 bytes */
    char           pname[PNAMSIZ];        /* +0x000 */
    short          qnum;                  /* +0x01A */
};

/* Per-user VDA layout */
struct pnqvda {
    char           input[1240];           /* +0x0000 */
    char           lupuid[UIDSIZ];        /* +0x04D8 */
    unsigned long  flags;                 /* +0x04F8 */
    int            curq;                  /* +0x04FC */
    int            prevq;                 /* +0x0500 */
    int            cnt;                   /* +0x0504 */
    int            tmpq;                  /* +0x0508 */
    int            wheel;                 /* +0x050C */
    long           abspos;                /* +0x0510 */
    long           savabs;                /* +0x0514 */
    char           dftchr;                /* +0x0518 */
    char           pnames[16][PNAMSIZ];   /* +0x0519 */
    struct pollrec poll;                  /* +0x06BC */
    struct questrec quest;                /* +0x0878 */
    struct ansrec  ans;                   /* +0x14AC */
    char           fsdbuf[1];             /* +0x18CE */
};
#define VDA ((struct pnqvda *)vdaptr)
#define VDA_TMP ((struct pnqvda *)vdatmp)

/* Client/Server wire structs */
struct rspollrec {                        /* 0x100 = 256 bytes */
    char           pname[PNAMSIZ];        /* +0x000 */
    char           pdesc[PDESCSIZ];       /* +0x01A */
    short          ptype;                 /* +0x042 */
    short          pprior;                /* +0x044 */
    short          pdata;                 /* +0x046 */
    short          preans;                /* +0x048 */
    double         credat;                /* +0x050 */
    double         cldat;                 /* +0x058 */
    char           lkupkey[KEYSIZ];       /* +0x060 */
    char           lgkey[KEYSIZ];         /* +0x070 */
    char           ackey[KEYSIZ];         /* +0x080 */
    short          acatt;                 /* +0x090 */
    char           rskey[KEYSIZ];         /* +0x092 */
    char           grantkey[KEYSIZ];      /* +0x0A2 */
    char           grantcls[KEYSIZ];      /* +0x0B2 */
    long           grantcrd;              /* +0x0C4 */
    char           grantfil[50];          /* +0x0C8 */
    short          flags;                 /* +0x0FA */
};

struct rsplstat {                         /* 10 bytes */
    short          flags;                 /* +0x00 */
    short          qcur;                  /* +0x02 */
    short          qmax;                  /* +0x04 */
    short          acur;                  /* +0x06 */
    short          amax;                  /* +0x08 */
};

struct rsplist {                          /* 0x4A = 74 bytes */
    char           pname[PNAMSIZ];        /* +0x00 */
    char           pdesc[PDESCSIZ];       /* +0x1A */
    short          ptype;                 /* +0x42 */
    short          preans;                /* +0x44 */
    short          flags;                 /* +0x46 */
    short          pdata;                 /* +0x48 */
};

struct rsqlist {                          /* 0x32 = 50 bytes */
    short          qnum;                  /* +0x00 */
    short          qtype;                 /* +0x02 */
    short          qprev;                 /* +0x04 */
    short          qnext;                 /* +0x06 */
    short          brnch;                 /* +0x08 */
    char           qtext[40];             /* +0x0A */
};

struct pnq_csreq {                        /* 0xDC = 220 bytes (MRQ) */
    short          qnum;                  /* +0x00 */
    short          pflags;                /* +0x02 */
    short          qcnt;                  /* +0x04 */
    short          qmax;                  /* +0x06 */
    union {
        short      acnt;
        char       anschar;
    } u;                                  /* +0x08 */
    short          amax;                  /* +0x0A */
    long           abspos;                /* +0x0C */
    long           reserved10;            /* +0x10 */
    char           pname[PNAMSIZ];        /* +0x14 */
    char           qpnam[PNAMSIZ];        /* +0x2E */
    short          curq;                  /* +0x48 */
    char           apnam[PNAMSIZ];        /* +0x4A */
    char           uid[UIDSIZ];           /* +0x64 */
    short          cura;                  /* +0x82 */
    short          doneflg;               /* +0x84 */
    struct saunam  dpk;                   /* +0x86 (0x55 bytes) */
};
#define MRQ ((struct pnq_csreq *)mrqptr)
#define PPTR ((struct pollrec *)(pbb->data))
#define QPTR ((struct questrec *)(qbb->data))
#define APTR ((struct ansrec *)(abb->data))

/*--------------------------------------------------------------------------*/
/* Exported & initialized globals (.data order matches original binary)     */
/*--------------------------------------------------------------------------*/
extern struct flddef rspll_fda[10];
extern struct flddef quest_fda[10];
extern struct flddef tal_fda[3];
extern struct flddef rsplstat_fda[2];
extern struct flddef rsplist_fda[3];
extern struct flddef rsqlist_fda[3];

extern char *qtypes[10];
extern char *uaflds[12];
extern char *stypes[5];
extern char *types[3];
extern char *atts[4];
extern char *priors[5];
extern char *yesno[3];
extern char *truefalse[3];
extern char *atypes[4];
extern char *pstat[4];

extern struct agent pnqagt;
extern struct module pnq_mod;
extern char *ptypes_disp[3];
extern char *wheel_chars[7];

extern char p_fldspc[];
extern char p_ansfmt[];
extern char q_alt_all[];
extern char q_alt_poll[];
extern char q_fldspc[];
extern char q_ansfmt[];
extern char a_fldspc[];
extern char a_ansfmt[];

extern void (*pollModified)(struct pollrec);
extern int modnum;
extern short inited;

void init__galpnq(void);
void initwc__galpnq(void);

/*--------------------------------------------------------------------------*/
/* Uninitialized globals (<common>, reverse of original .bss layout)        */
/*--------------------------------------------------------------------------*/
extern struct message msgbuf;
extern char *supkey;
extern char *pllopkey;
extern HMCVFILE polmb;
extern DFAFILE *sbb;
extern DFAFILE *pbb;
extern DFAFILE *qbb;
extern DFAFILE *abb;
extern DFAFILE *tbb;
extern DFAFILE *timebb;
extern struct qkey qkey;
extern struct akey akey;
extern struct akey1 akey1;
extern struct statrec statbuf;
extern struct talrec talbuf;
extern struct statrec *statarr;
extern struct statrec *usstat;
extern char *takpnam;
extern char rip_mtbl[16][81];
extern char rip_mcmd[16];
extern char rip_mhdr[48];
extern char rip_qtbl[16][81];
extern char rip_qcmd[16];
extern char rip_qhdr[48];
extern char *takflg;
extern short cspolanc;


/*--------------------------------------------------------------------------*/
/* Shared internal functions (non-static for /ORDER:@galpnq.ord)            */
/*--------------------------------------------------------------------------*/
void polhang(void);
void polcls(void);
void polacup(void);
void polsthn(void);
int  polon(void);
int  polin(void);
NOINL void add_tally(int qnum, char *pname, char *ans);
void addprp(int msgnum, int amode);
void addques(void);
NOINL void apendasc(int qnum, char *pname, char *ans);
void astgdun(short savflg);
void astgprp(int msgnum, int amode);
void astgptc(void);
char *astgrft(void);
int  astgvfy(int fldno, char *answer);
int  checkscn(void);
int  chk4poll(void);
NOINL int  chknext(void);
int  chkpoll(void);
NOINL void cyc_disstats(void);
void cyc_logon(void);
void cyc_lup(void);
void cyc_ques(void);
void cyc_rslt(void);
void cyc_tally(void);
void cycwheel(void);
int  dunques(int opts);
int  duntake(int opts);
NOINL void editmult(int mode);
void editpoll(void);
void editqtype(int mode);
int  fndpoll(void);
void getlup(void);
void getpoll(void);
void getques(void);
void getres(void);
void gettake(void);
int  gopoll(void);
void grantstf(void);
void gtrfsb(int msgnum, int maxitems, char *rip_cmd, char *rip_hdr, char (*rip_tbl)[81]);
int  ismult(void);
int  ispollop(void);
int  isysop(void);
int  listpolls(void);
NOINL int  listquest(void);
NOINL void loadnext(void);
NOINL void loadquestxt(void);
int  notexp(void);
NOINL void nxtpoll(void);
void poldft(int msgnum);
void poldun(short savflg);
int  polmain(void);
void polmsg(int msgnum, int outflg);
void polptc(void);
char *polrft(void);
int  polstat(void);
int  polvfy(int fldno, char *answer);
void prf2tx(void);
void quesdun(short savflg);
void quesopts(void);
void quesprp(int msgnum, int amode);
void quesptc(void);
char *quesrft(void);
int  quesvfy(int fldno, char *answer);
void results(void);
NOINL void saveques(int arg);
void saveresp(char *ans);
NOINL void showmult(int mode);
void takepoll(void);
NOINL void timeup(void);
void upaccfld(int fld, char *val);
int  usrinpoll(int chan, char *pname);
void addpanno(long abspos);
short aread(int chan, struct saunam *dpk);
char *cfrmtb(char *buf);
void cscycres(void);
void cscycres2(void);
void cscyctally(void);
void csgrantstf(void);
short csremtally(void);
char *cvt4tb(char *buf);
void cycplist(void);
void cycqrs(void);
void cycsread(void);
void findans(void);
void gcsdel(struct pollrec *p);
void gcsrst(struct pollrec *p);
void gcsudca(struct pollrec *p);
void inicspq(void);
int  pedit(int dir, struct saunam *dpk);
short plist(int dir, struct saunam *dpk);
void plstat(void);
void __stdcall polabort(void);
void polannou(void);
void poldsc(void);
short pollvis(struct pollrec *p, int chan, short inc_del);
void polread(int dir, struct saunam *dpk);
void polwrite(struct saunam *dpk, unsigned short len, void *val);
void __stdcall polxdone(void);
void pqerror(const char *fmt, ...);
int  qlist(struct saunam *dpk);
short rdques(int mode, int chan, struct saunam *dpk);
void skpdonly(void);
void sndadpk(struct saunam *dpk, struct ansrec *a);
void sndqdpk(struct saunam *dpk, int mode, struct questrec *q);
void sread(struct saunam *dpk);
short uidpoll(struct saunam *dpk);

#endif /* GALPNQ_INT_H */
