/*
 * wgserver.h -- WGSERVER.EXE imports, constants, and structs for GALFTP.DLL.
 * All imported functions appear in THUNKS (declared without __declspec(dllimport)).
 * All [DATA] imports use extern __declspec(dllimport).
 */
#ifndef WGSERVER_H
#define WGSERVER_H

#include <stdio.h>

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
#ifndef TSLENG
#define TSLENG      17
#endif
#ifndef TSHLEN
#define TSHLEN      80
#endif

#define GCPART_PATH 0
#define GCPART_FNAM 1
#define GCPART_FILE 2
#define GCPART_EXTN 3
#define GCPART_DRVS 4

/* user runtime flags */
#define NOINJO      0x00000001L
#define INJOIP      0x00000002L
#define BYEBYE      0x00000004L
#define ACTIVE      0x00000020L
#define MASTER      0x00000040L
#define NOGLOB      0x00002000L
#define ABOIP       0x00008000L
#define PASWAI      0x00400000L

/* usracc ansifl bits */
#define ANSON       1

/* User classes */
#define BBSPRV      2
#define BBSOK       6

/* System cycle status */
#define CYCLE       240

struct ffblk {
    long           ff_reserved;     /* 0x00 */
    long           ff_fsize;        /* 0x04 */
    unsigned long  ff_attrib;       /* 0x08 */
    unsigned short ff_ftime;        /* 0x0C */
    unsigned short ff_fdate;        /* 0x0E */
    char           ff_name[260];    /* 0x10 */
};

struct clstab;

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
    void         (*polrou)(void);   /* 0x48 */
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
};

struct module {
    char           descrp[MNMSIZ];  /* 0x00 */
    int          (*lonrou)(void);   /* 0x1C */
    short        (*sttrou)(void);   /* 0x20 */
    void         (*stsrou)(void);   /* 0x24 */
    int          (*injrou)(void);   /* 0x28 */
    short        (*lofrou)(void);   /* 0x2C */
    void         (*huprou)(void);   /* 0x30 */
    void         (*mcurou)(void);   /* 0x34 */
    void         (*dlarou)(char *); /* 0x38 */
    void         (*finrou)(void);   /* 0x3C */
};

struct ftfscb {
    char           fname[13];       /* 0x00 */
    char           isopen;          /* 0x0D */
    unsigned short dosdat;          /* 0x0E */
    unsigned short dostim;          /* 0x10 */
    long           unxtim;          /* 0x14 */
    long           estbyt;          /* 0x18 */
    long           actbyt;          /* 0x1C */
    long           maxbyt;          /* 0x20 */
    long           actpak;          /* 0x24 */
    long           acttck;          /* 0x28 */
    long           garbag;          /* 0x2C */
    long           tmouts;          /* 0x30 */
    long           retrys;          /* 0x34 */
    unsigned short stecnt;          /* 0x38 */
    long           window;          /* 0x3C */
    unsigned short paksiz;          /* 0x40 */
    unsigned short tryfil;          /* 0x42 */
    unsigned short actfil;          /* 0x44 */
    int            state;           /* 0x48 */
    unsigned short tckbyt;          /* 0x4C */
    unsigned short tckstt;          /* 0x4E */
    unsigned short tckfil;          /* 0x50 */
    unsigned short tckact;          /* 0x52 */
    char          *abwhy;           /* 0x54 */
};

struct ftg {
    char           tagspc[TSLENG];  /* 0x00 */
    char           flags;           /* 0x11 */
    int          (*tshndl)(int tshcod); /* 0x14 */
};

struct ftuser {
    void          *fp;              /* 0x00 */
    void          *ftfpsp;          /* 0x04 */
    char           flags;           /* 0x08 */
    char           filid;           /* 0x09 */
    int            numftg;          /* 0x0C */
    struct ftg    *ftgptr;          /* 0x10 */
    struct ftg     ftg;             /* 0x14 */
    int            stchg;           /* 0x2C */
    int            oubsiz;          /* 0x30 */
    void         (*retrou)(void);   /* 0x34 */
    int          (*fuphdl)(int fupcod); /* 0x38 */
    char           msgbuf[TSHLEN + 1]; /* 0x3C */
    struct ffblk   fb;              /* 0x90 */
    void          *fiep;            /* 0x1A4 */
    int            savetags;        /* 0x1A8 */
};

struct ftpvda;
#ifndef VDA_PTR_TYPE
#define VDA_PTR_TYPE struct ftpvda *
#endif

#ifndef WGSERVER_DATA
#define WGSERVER_DATA extern __declspec(dllimport)
#endif

/*--- WGSERVER.EXE [DATA] imports ----------------------------------------*/

WGSERVER_DATA struct usracc  *usaptr;
WGSERVER_DATA struct ftuser  *ftuptr;
WGSERVER_DATA struct ftg     *ftgptr;
WGSERVER_DATA char            tshmsg[TSHLEN + 1];
WGSERVER_DATA char           *ftfbuf;
WGSERVER_DATA struct ftfscb  *ftfscb;
WGSERVER_DATA void          (*ftscope)(int type, ...);
WGSERVER_DATA int             whomon;
WGSERVER_DATA unsigned char   secchr;
WGSERVER_DATA int             actdet;
WGSERVER_DATA int             nterms;
WGSERVER_DATA int             usrnum;
WGSERVER_DATA struct user    *usrptr;
WGSERVER_DATA unsigned long   lngtck;
WGSERVER_DATA char            input[INPSIZ];
WGSERVER_DATA char           *margv[INPSIZ / 2];
WGSERVER_DATA int             margc;
WGSERVER_DATA int             status;
WGSERVER_DATA int             vdasiz;
WGSERVER_DATA VDA_PTR_TYPE    vdaptr;
WGSERVER_DATA char           *vdatmp;
WGSERVER_DATA int             outbsz;
WGSERVER_DATA short           mmucrr;
WGSERVER_DATA char           *prfbuf;

/*--- WGSERVER.EXE thunked function imports ------------------------------*/

int            globalgo(void);
void           bgncnc(void);
int            endcnc(void);
unsigned char  cncchr(void);
unsigned char  cncyesno(void);
char          *cncwrd(void);
char          *cncall(void);
void           shomal(void);
void           shocst(const char *brief, const char *detail, ...);
void           ftfabt(char *reason);
int            ftgnew(void);
int            ftgsbm(char *prot);
void           fileup(char *fname, char *prot, int (*fuphdl)(int fupcod));
int            valupc(char *prot);
void           setftu(void);
void          *vdaoff(int unum);
void           dclvda(int size);
int            register_module(struct module *mod);
int            register_textvar(const char *name, char *(*varrou)(void));
void           globalcmd(int (*rouptr)(void));
long           tfcchg(long nbytes, long credpk);
char          *gmdnam(const char *mdfnam);
char          *commas(char *intstg);
char           lingyn(unsigned char c);
void           clrprf(void);
void           prfmsg(int msgnum, ...);
void           prf(const char *ctlstg, ...);
void           outprf(int unum);
int            memstp(char *block, int nbytes, char byt);
char          *strrpl(char *str, char och, char nch);
char          *strstp(char *str, char ch);
char          *stpans(char *str);
char          *skpwrd(char *cp);
char          *skpwht(const char *cp);
char          *stzcat(char *dst, const char *src, unsigned int num);
char          *stzcpy(char *dst, const char *src, unsigned int num);
char          *spr(const char *ctlstg, ...);
struct user   *usroff(int unum);
short          sameas(const char *stg1, const char *stg2);
char          *ul2as(unsigned long ulongin);
char          *l2as(long longin);
void           catastro(const char *string, ...);
void          *alczer(unsigned int nbytes);
char          *firstwd(const char *stg);
char          *stgopt(int msgnum);
short          ynopt(int msgnum);
int            numopt(int msgnum, int floor, int ceiling);
long           lngopt(int msgnum, long floor, long ceiling);
void           rstmbk(void);
void           setmbk(void *mb);
void          *opnmsg(const char *mcvfil);
short          rsvnam(const char *name);
char          *fnmcse(char *fname);
char          *mkdosn(char *name);
short          fndnxt(struct ffblk *fbptr);
short          fnd1st(struct ffblk *fbptr, const char *filspc, int attr);
char          *fileparts(short filpart, const char *fullname, char *dstbuf, short dstsiz);
void           dfsthn(void);
void           echsec(unsigned char ch, int maxchr);
void           echon(void);
void           rstrxf(void);
int            numonl(int modno);
void           rstrin(void);
void           parsin(void);
short          sameto(const char *shorts, const char *longs);
void           powprf(void);

#ifdef __cplusplus
}
#endif

#endif /* WGSERVER_H */
