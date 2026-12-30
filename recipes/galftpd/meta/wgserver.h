/*
 * wgserver.h -- WGSERVER.EXE ordinal imports and shared structures for GALFTPD.DLL
 *
 * All imported functions appear in GALFTPD.DLL's THUNKS table and are
 * declared WITHOUT __declspec(dllimport).  All [DATA] imports use
 * extern __declspec(dllimport).
 */
#ifndef WGSERVER_H
#define WGSERVER_H

#ifdef __cplusplus
extern "C" {
#endif

#ifndef UIDSIZ
#define UIDSIZ      30
#endif
#ifndef PSWSIZ
#define PSWSIZ      10
#endif
#ifndef NADSIZ
#define NADSIZ      30
#endif
#ifndef PHOSIZ
#define PHOSIZ      16
#endif
#ifndef KEYSIZ
#define KEYSIZ      16
#endif
#ifndef MNMSIZ
#define MNMSIZ      25
#endif
#ifndef AXSSIZ
#define AXSSIZ      7
#endif
#ifndef DATSIZ
#define DATSIZ      9
#endif
#ifndef INPSIZ
#define INPSIZ      256
#endif
#ifndef GCSTRPTH
#define GCSTRPTH    261
#endif
#ifndef GCMAXPTH
#define GCMAXPTH    261
#endif

#ifndef FA_DIREC
#define FA_DIREC    0x10
#endif

#define GCPART_PATH 0
#define GCPART_FNAM 1
#define GCPART_FILE 2
#define GCPART_EXTN 3
#define GCPART_DRVS 4

/* User runtime flags */
#ifndef NOINJO
#define NOINJO      0x00000001L
#endif
#ifndef BYEBYE
#define BYEBYE      0x00000004L
#endif
#ifndef NOGLOB
#define NOGLOB      0x00002000L
#endif
#ifndef PASWAI
#define PASWAI      0x00400000L
#endif

/* User account flags */
#ifndef MASTER_ACC
#define MASTER_ACC  0x0001
#endif

/* User classes */
#ifndef BBSPRV
#define BBSPRV      2
#endif
#ifndef BBSOK
#define BBSOK       6
#endif

/* System cycle status */
#ifndef CYCLE
#define CYCLE       240
#endif

#ifndef __DATSTM_DEFINED
#define __DATSTM_DEFINED
struct datstm {                                                       /* 0x18 bytes */
    unsigned short (*snkwin)(struct datstm *dsp);                     /* 00 */
    void (*hrsone)(struct datstm *dsp, char byte);                    /* 04 */
    unsigned short (*moveit)(struct datstm *dsp, char *srcloc,        /* 08 */
                             unsigned short nwant);
    void (*didmov)(struct datstm *dsp, unsigned short nactual);       /* 0C */
    char *snkloc;                                                     /* 10 */
    unsigned short snkmax;                                            /* 14 */
    unsigned short flags;                                             /* 16 */
};

struct bufstm {                                                       /* 0x24 bytes */
    struct datstm datstm;                                             /* 00 */
    char *buffer;                                                     /* 18 */
    unsigned int bufsiz;                                              /* 1C */
    unsigned int bufcnt;                                              /* 20 */
};
#endif /* __DATSTM_DEFINED */

struct ffblk {
    long           ff_reserved;     /* 0x00 */
    long           ff_fsize;        /* 0x04 */
    unsigned long  ff_attrib;       /* 0x08 */
    unsigned short ff_ftime;        /* 0x0C */
    unsigned short ff_fdate;        /* 0x0E */
    char           ff_name[260];    /* 0x10 */
};

struct clstab {
    char           clname[KEYSIZ];      /* 0x00 */
    char           nxtcls[4][KEYSIZ];   /* 0x10 */
    short          limcal;              /* 0x50 */
    short          limday;              /* 0x52 */
    short          dftday;              /* 0x54 */
    long           dbtlmt;              /* 0x58 */
    unsigned short fgvday;              /* 0x5C */
    short          idlday;              /* 0x5E */
    short          flags;               /* 0x60 */
    long           seconds;             /* 0x64 */
    unsigned short users;               /* 0x68 */
    struct clstab *next;                /* 0x6C */
};

struct user {
    unsigned long  flags;           /* 0x00 */
    unsigned long  tckrst;          /* 0x04 */
    unsigned long  tckonl;          /* 0x08 */
    long           baud;            /* 0x0C */
    int            usrcls;          /* 0x10 */
    int           *keys;            /* 0x14 */
    int            state;           /* 0x18 */
    int            substt;          /* 0x1C */
    int            lofstt;          /* 0x20 */
    int            usetmr;          /* 0x24 */
    int            minut4;          /* 0x28 */
    int            countr;          /* 0x2C */
    int            pfnacc;          /* 0x30 */
    int            nazapc;          /* 0x34 */
    int            linlim;          /* 0x38 */
    int            lingo;           /* 0x3C */
    int            entstt;          /* 0x40 */
    struct clstab *cltptr;          /* 0x44 */
    void (*polrou)(void);           /* 0x48 */
    short          crdrat;          /* 0x4C */
};

struct usracc {
    char           userid[UIDSIZ];  /* 0x00 */
    char           psword[PSWSIZ];  /* 0x1E */
    char           usrnam[NADSIZ];  /* 0x28 */
    char           usrad1[NADSIZ];  /* 0x46 */
    char           usrad2[NADSIZ];  /* 0x64 */
    char           usrad3[NADSIZ];  /* 0x82 */
    char           usrad4[NADSIZ];  /* 0xA0 */
    char           usrpho[PHOSIZ];  /* 0xBE */
    char           systyp;          /* 0xCE */
    char           usrprf;          /* 0xCF */
    unsigned char  ansifl;          /* 0xD0 */
    unsigned char  scnwid;          /* 0xD1 */
    unsigned char  scnbrk;          /* 0xD2 */
    unsigned char  scnfse;          /* 0xD3 */
    unsigned char  age;             /* 0xD4 */
    char           sex;             /* 0xD5 */
    unsigned short credat;          /* 0xD6 */
    unsigned short usedat;          /* 0xD8 */
    short          csicnt;          /* 0xDA */
    short          flags;           /* 0xDC */
    short          access[AXSSIZ];  /* 0xDE */
    long           emllim;          /* 0xEC */
    char           prmcls[KEYSIZ];  /* 0xF0 */
    char           curcls[KEYSIZ];  /* 0x100 */
    long           timtdy;          /* 0x110 */
    unsigned short daystt;          /* 0x114 */
    unsigned short fgvdys;          /* 0x116 */
    long           creds;           /* 0x118 */
    long           totcreds;        /* 0x11C */
    long           totpaid;         /* 0x120 */
    char           birthd[DATSIZ];  /* 0x124 */
};                                  /* 0x130 bytes total */

struct module {
    char           descrp[MNMSIZ];  /* 0x00 */
    int  (*lonrou)(void);           /* 0x1C */
    short (*sttrou)(void);          /* 0x20 */
    void (*stsrou)(void);           /* 0x24 */
    int  (*injrou)(void);           /* 0x28 */
    short (*lofrou)(void);          /* 0x2C */
    void (*huprou)(void);           /* 0x30 */
    void (*mcurou)(void);           /* 0x34 */
    void (*dlarou)(char *);         /* 0x38 */
    void (*finrou)(void);           /* 0x3C */
};                                  /* 0x40 bytes total */

/*--- WGSERVER.EXE [DATA] imports ----------------------------------------*/

#ifndef WGSERVER_DATA
#define WGSERVER_DATA extern __declspec(dllimport)
#endif

WGSERVER_DATA void          (*hdlrst)(void);
WGSERVER_DATA struct module **module;
WGSERVER_DATA void          (*decusr)(void);
WGSERVER_DATA long            deccst;
WGSERVER_DATA struct user    *decusp;
WGSERVER_DATA int             decusn;
WGSERVER_DATA int             mxmssz;
WGSERVER_DATA void          (*hdlzap)(void);
WGSERVER_DATA short         (*vallon)(void);
WGSERVER_DATA int           (*chkpsw)(const char *psw);
WGSERVER_DATA int           (*chkuid)(const char *uid);
WGSERVER_DATA int             lonaud;
WGSERVER_DATA short           mmucrr;
WGSERVER_DATA int             outbsz;
WGSERVER_DATA int             nterms;
WGSERVER_DATA int             usrnum;
WGSERVER_DATA struct user    *usrptr;
WGSERVER_DATA unsigned long   lngtck;
WGSERVER_DATA char            input[];
WGSERVER_DATA char           *margv[];
WGSERVER_DATA int             margc;
WGSERVER_DATA int             pfnlvl;
WGSERVER_DATA int             status;
WGSERVER_DATA void          (*hdlrlg)(void);
WGSERVER_DATA int           (*hdlbump)(int mode);
WGSERVER_DATA int             vdasiz;
WGSERVER_DATA struct usracc  *usaptr;
WGSERVER_DATA void          (*ftscope)(int type, ...);
WGSERVER_DATA int             whomon;
WGSERVER_DATA int             errcod;
WGSERVER_DATA int             actdet;
WGSERVER_DATA int             kilipg;
WGSERVER_DATA void           *vdaptr;
WGSERVER_DATA char           *vdatmp;
WGSERVER_DATA char           *prfbuf;

/*--- WGSERVER.EXE thunked function imports ------------------------------*/

char          *fileparts(short filpart, const char *fullname,
                         char *dstbuf, short dstsiz);
short          rsvnam(const char *name);
unsigned short today(void);
char          *ncdate(unsigned short date);
char          *nctime(unsigned short time);
char          *ncudnt(unsigned short date, unsigned short time);
void          *opnmsg(const char *mcvfil);
char          *rawmsg(int msgnum);
void           clsmsg(void *mbptr);
void           setmbk(void *mb);
long           lngopt(int msgnum, long floor, long ceiling);
int            numopt(int msgnum, int floor, int ceiling);
short          ynopt(int msgnum);
char          *stgopt(int msgnum);
int            tokopt(int msgnum, ...);
char          *firstwd(const char *stg);
char          *nextwd(void);
char          *alcdup(const char *stg);
void           catastro(const char *string, ...);
char          *l2as(long longin);
char          *ul2as(unsigned long ulongin);
short          sameas(const char *stg1, const char *stg2);
char          *spr(const char *ctlstg, ...);
char          *stzcpy(char *dst, const char *src, unsigned int num);
char          *stzcat(char *dst, const char *src, unsigned int num);
char          *skpwht(char *stg);
char          *getasc(int msgnum);
char          *stpans(char *str);
void           outprf(int unum);
void           prfmsg(int msgnum, ...);
void           clrprf(void);
char          *commas(char *intstg);
char          *gmdnam(const char *mdfnam);
void           strins(char *dst, const char *ins, int maxsiz);
void           loadkeys(const char *clsname);
int            haskey(const char *key);
struct clstab *fndcls(const char *clsname);
long           tfcchg(long nbytes, long credpk);
int            declog(void);
int            deccal(void);
void           dec15s(void);
void           deccrd(int freeflg);
void           updacc(void);
int            register_textvar(const char *name, char *(*varrou)(void));
int            register_module(struct module *mod);
void           dclvda(int size);
void          *vdaoff(int unum);
void           usrflags(void);
void           lngswt(void);
void           parsin(void);
void           rstrin(void);
void           byendl(int msgnum, ...);
void           rstchn(void);
int            numcdi(const char *chtype);
int            numonl(int modno);
void           curusr(int uno);
void           dfsthn(void);
char          *getMsgBlk(int msgnum);
struct user   *usroff(int unum);
char          *xlttxv(char *buffer, int size);
void           shomal(void);
void           shocst(const char *brief, const char *detail, ...);
void           shochl(char *legend, char sing, int attr);

#ifdef __cplusplus
}
#endif

#endif /* WGSERVER_H */
