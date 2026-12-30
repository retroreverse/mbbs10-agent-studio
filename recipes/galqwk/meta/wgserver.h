/*
 * wgserver.h -- WGSERVER.EXE imports, constants, and structs for GALQWK.DLL.
 *
 * All imported functions appear in THUNKS (declared without __declspec(dllimport)).
 * All [DATA] imports use extern __declspec(dllimport).
 */
#ifndef WGSERVER_H
#define WGSERVER_H

#include <stddef.h>
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

#ifndef GBOOL_DEFINED
#define GBOOL_DEFINED
typedef short GBOOL;
#endif

typedef void *HMCVFILE;

#ifndef fldoff
#define fldoff(struc, field) offsetof(struct struc, field)
#endif

/* Sizes and limits */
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
#ifndef AXSSIZ
#define AXSSIZ      7
#endif
#ifndef DATSIZ
#define DATSIZ      9
#endif
#ifndef MNMSIZ
#define MNMSIZ      25
#endif
#ifndef INPSIZ
#define INPSIZ      256
#endif
#ifndef GCMAXPTH
#define GCMAXPTH    261
#endif
#ifndef GCSTRPTH
#define GCSTRPTH    261
#endif
#ifndef GCMAXFNM
#define GCMAXFNM    13
#endif
#ifndef TSLENG
#define TSLENG      17
#endif
#ifndef TSHLEN
#define TSHLEN      80
#endif

/* User runtime flags */
#define NOINJO      0x00000001L
#define INJOIP      0x00000002L
#define BYEBYE      0x00000004L
#define ACTIVE      0x00000020L
#define MASTER      0x00000040L
#define RSTRXFF     0x00000800L
#define NOGLOB      0x00002000L
#define INVISB      0x00004000L

/* System cycle status */
#define CYCLE       240

/* cvtData field definition types */
#define CVTFLD_END      0x0
#define CVTFLD_CHAR     0x1
#define CVTFLD_SHORT    0x2
#define CVTFLD_LONG     0x3
#define CVTSUBFLD_RTEXT 0x00010000L
#define CVTFLD_RTEXT    (CVTFLD_CHAR | CVTSUBFLD_RTEXT)

struct ffblk {
    long           ff_reserved;     /* 0x00 */
    long           ff_fsize;        /* 0x04 */
    unsigned long  ff_attrib;       /* 0x08 */
    unsigned short ff_ftime;        /* 0x0C */
    unsigned short ff_fdate;        /* 0x0E */
    char           ff_name[260];    /* 0x10 */
};

struct flddef {
    unsigned long  type;            /* 0x00 */
    int            nelem;           /* 0x04 */
    int            offset;          /* 0x08 */
    struct flddef *substruct;       /* 0x0C */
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
    GBOOL        (*lonrou)(void);   /* 0x1C */
    GBOOL        (*sttrou)(void);   /* 0x20 */
    void         (*stsrou)(void);   /* 0x24 */
    GBOOL        (*injrou)(void);   /* 0x28 */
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

#ifndef VDA_PTR_TYPE
#define VDA_PTR_TYPE void *
#endif

#ifndef WGSERVER_DATA
#define WGSERVER_DATA extern __declspec(dllimport)
#endif

/*--- WGSERVER.EXE [DATA] imports ----------------------------------------*/

WGSERVER_DATA struct flddef   shortFDA[];
WGSERVER_DATA char           *prfbuf;
WGSERVER_DATA char           *prfptr;
WGSERVER_DATA struct usracc  *usaptr;
WGSERVER_DATA int             nterms;
WGSERVER_DATA int             usrnum;
WGSERVER_DATA int             othusn;
WGSERVER_DATA struct user    *usrptr;
WGSERVER_DATA char            version[];
WGSERVER_DATA int             margc;
WGSERVER_DATA int             pfceil;
WGSERVER_DATA int             status;
WGSERVER_DATA VDA_PTR_TYPE    vdaptr;
WGSERVER_DATA char           *vdatmp;
WGSERVER_DATA char           *bbsttl;
WGSERVER_DATA char           *dataph;
WGSERVER_DATA char           *syskey;
WGSERVER_DATA int             outbsz;
WGSERVER_DATA struct ftfscb  *ftfscb;
WGSERVER_DATA char           *ftfbuf;
WGSERVER_DATA char            tshmsg[TSHLEN + 1];
WGSERVER_DATA struct ftg     *ftgptr;

/*--- WGSERVER.EXE thunked function imports ------------------------------*/

GBOOL          fnd1st(struct ffblk *fbptr, const char *filspc, int attr);
GBOOL          fndnxt(struct ffblk *fbptr);
GBOOL          isfile(const char *fname);
GBOOL          fndfile(struct ffblk *fbptr, const char *filspc, int attr);
int            cvtData(const void *src, void *dst, int size,
                       const struct flddef *fda, int srcfmt, int dstfmt, int flag);
unsigned short today(void);
unsigned short now(void);
HMCVFILE       opnmsg(const char *mcvfil);
char          *rawmsg(int msgnum);
void           clsmsg(HMCVFILE mbptr);
void           setmbk(HMCVFILE mb);
void           rstmbk(void);
int            numopt(int msgnum, int floor, int ceiling);
char          *stgopt(int msgnum);
void           rtkick(int delay, void (*dstrou)(void));
void          *alcmem(unsigned int size);
void          *alczer(unsigned int nbytes);
void           catastro(const char *string, ...);
char          *l2as(long longin);
GBOOL          sameas(const char *stg1, const char *stg2);
GBOOL          sameto(const char *shorts, const char *longs);
char          *spr(const char *ctlstg, ...);
char          *stzcpy(char *dst, const char *src, unsigned int num);
char          *stlcpy(char *dst, const char *src, unsigned int num);
char          *stlcat(char *dst, const char *src, unsigned int num);
char          *skpwht(const char *cp);
char          *unpad(char *cp);
char          *strrpl(char *str, unsigned char och, char nch);
void          *galmalloc(unsigned int size);
void           galfree(void *block);
void           outprf(int unum);
void           prf(const char *ctlstg, ...);
void           prfmsg(int msgnum, ...);
void           clrprf(void);
void           prfmlt(int msgnum, ...);
char          *gmdnam(const char *mdfnam);
int            profan(const char *stg);
int            uhskey(const char *uid, const char *key);
int            haskey(const char *key);
int            dedcrd(long amt, GBOOL real);
int            register_textvar(const char *name, char *(*varrou)(void));
int            register_module(struct module *mod);
void           dclvda(int size);
VDA_PTR_TYPE   vdaoff(int unum);
void           condex(void);
int            onsys(const char *uid);
int            onsysn(const char *uid, GBOOL invis);
void           rstrxf(void);
int            injoth(void);
void           dfsthn(void);
char          *getMsgBlk(int msgnum);
struct user   *usroff(int unum);
void           bgncnc(void);
int            endcnc(void);
unsigned char  cncchr(void);
long           cnclon(void);
char          *cncall(void);
char           morcnc(void);
int            ftgnew(void);
int            ftgsbm(char *prot);
void           fileup(char *fname, char *prot, int (*fuphdl)(int fupcod));

#ifdef __cplusplus
}
#endif

#endif /* WGSERVER_H */
