/*
 * wgserver.h -- WGSERVER.EXE imports, constants, and structs for galfap.dll.
 * Functions listed in THUNKS are declared without __declspec(dllimport).
 * [DATA] imports use extern __declspec(dllimport).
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

/* Sizes and general limits */
#define UIDSIZ      30
#define PSWSIZ      10
#define NADSIZ      30
#define PHOSIZ      16
#define KEYSIZ      16
#define MNMSIZ      25
#define AXSSIZ      7
#define DATSIZ      9
#define AIDSIZ      9
#define SIDSIZ      5
#define SFXSIZ      40
#define MTXSIZ      400
#define INPSIZ      256
#define GCMAXPTH    261
#define GCSTRPTH    261
#define GCMAXFNM    13
#define NUMGRPS     17

/* user runtime flags bits */
#define ACTIVE      0x00000020L
#define ISRIAL      0x00000200L
#define ISGCDI      0x00800000L
#define INJOIP      0x00000008L

/* special GSBL / WGSERVER status codes */
#define CYCLE       240

/* DFA constants */
#define SEGMAX      24

struct flddef {
    unsigned long  type;
    int            nelem;
    int            offset;
    struct flddef *substruct;
};

struct ffblk {
    long           ff_reserved;
    long           ff_fsize;
    unsigned long  ff_attrib;
    unsigned short ff_ftime;
    unsigned short ff_fdate;
    char           ff_name[256];
};

struct dfablk {
    long           posblk[128 / 4];
    char          *filnam;
    unsigned short reclen;
    char          *key;
    char          *data;
    short          lastkn;
    unsigned short keylns[SEGMAX];
    void          *flddefList[SEGMAX];
    unsigned short unpackKeySiz[SEGMAX];
};
#define DFAFILE struct dfablk

struct saunam {
    char sysid[SIDSIZ];
    char appid[AIDSIZ];
    char usrid[UIDSIZ];
    char flags;
    char suffix[SFXSIZ];
};

#define GLCSIZ      16
struct reqdat {
    struct saunam saunam;       /* 0x00 */
    char priority;              /* 0x55 */
    char state;                 /* 0x56 */
    void (*cycaddr)(void);      /* 0x58 */
    void *fp;                   /* 0x5C */
    union {
        long crc[GLCSIZ];
        long fbytes;
    } u;                        /* 0x60 */
    signed char direction;      /* 0xA0 */
    unsigned int askcnt;        /* 0xA4 */
    char minmat;                /* 0xA8 */
    char flags;                 /* 0xA9 */
};

struct agent {
    char  appid[AIDSIZ];
    void (*read)(int direction, struct saunam *dpknam);
    void (*write)(struct saunam *dpknam, unsigned short length, void *value);
    void (__stdcall *xferdone)(void);
    void (__stdcall *abort)(void);
};

struct user {
    unsigned long flags;     /* 0x00 */
    unsigned long tckrst;    /* 0x04 */
    unsigned long tckonl;    /* 0x08 */
    long baud;               /* 0x0C */
    int usrcls;              /* 0x10 */
    int *keys;               /* 0x14 */
    int state;               /* 0x18 */
    int substt;              /* 0x1C */
    int lofstt;              /* 0x20 */
    int usetmr;              /* 0x24 */
    int minut4;              /* 0x28 */
    int countr;              /* 0x2C */
    int pfnacc;              /* 0x30 */
    int nazapc;              /* 0x34 */
};

struct usracc {
    char           userid[UIDSIZ];
    char           psword[PSWSIZ];
    char           usrnam[NADSIZ];
    char           usrad1[NADSIZ];
    char           usrad2[NADSIZ];
    char           usrad3[NADSIZ];
    char           usrad4[NADSIZ];
    char           usrpho[PHOSIZ];
    char           systyp;
    char           usrprf;
    unsigned char  ansifl;
    unsigned char  scnwid;
    unsigned char  scnbrk;
    unsigned char  scnfse;
    unsigned char  age;
    char           sex;
    unsigned short credat;
    unsigned short usedat;
    short          csicnt;
    short          flags;
    short          access[AXSSIZ];
    long           emllim;
    char           prmcls[KEYSIZ];
    char           curcls[KEYSIZ];
    long           timtdy;
    unsigned short daystt;
    unsigned short fgvdys;
    long           creds;
    long           totcreds;
    long           totpaid;
    char           birthd[DATSIZ];
};

struct module {
    char  descrp[MNMSIZ];    /* 0x00 */
    GBOOL (*lonrou)(void);   /* 0x1C */
    GBOOL (*sttrou)(void);   /* 0x20 */
    void  (*stsrou)(void);   /* 0x24 */
    GBOOL (*injrou)(void);   /* 0x28 */
    short (*lofrou)(void);   /* 0x2C */
    void  (*huprou)(void);   /* 0x30 */
    void  (*mcurou)(void);   /* 0x34 */
    void  (*dlarou)(char *); /* 0x38 */
    void  (*finrou)(void);   /* 0x3C */
};

struct sysvbl {
    char           key[4];
    char           dspopt[6];
    long           calls[8];
    char           lonmsg[MTXSIZ];
    long           dwnlds;
    long           uplds;
    long           msgtot;
    unsigned short emlopn;
    unsigned short sigopn;
    short          hisign;
    char           monmal;
    char           savmin;
};

/* DFA helper macros */
#define dfaQueryEQ(k, n)     dfaQuery((k), (n), 55)
#define dfaQueryNX()         dfaQueryNP(56)
#define dfaQueryGE(k, n)     dfaQuery((k), (n), 57)

#define dfaGetEQ(r, k, n)    dfaGetLock((r), (k), (n), 5, 0)
#define dfaGetNX(r)          dfaGetLock((r), NULL, -1, 6, 0)

#define dfaAcqEQ(r, k, n)    dfaAcqLock((r), (k), (n), 5, 0)
#define dfaAcqNX(r)          dfaAcqLock((r), NULL, -1, 6, 0)
#define dfaAcqGT(r, k, n)    dfaAcqLock((r), (k), (n), 8, 0)
#define dfaAcqGE(r, k, n)    dfaAcqLock((r), (k), (n), 9, 0)
#define dfaAcqLT(r, k, n)    dfaAcqLock((r), (k), (n), 10, 0)
#define dfaAcqLO(r, n)       dfaAcqLock((r), NULL, (n), 12, 0)

#ifndef WGSERVER_DATA
#define WGSERVER_DATA extern __declspec(dllimport)
#endif

/* Imported [DATA] variables */
WGSERVER_DATA int           (*bgnedt)(int maxlen, char *buf, int titlen, char *title, short (*donefn)(short), int flags);
WGSERVER_DATA int           *channel;
WGSERVER_DATA struct flddef  charsFDA[];
WGSERVER_DATA int            greqid;
WGSERVER_DATA int           *grpnum;
WGSERVER_DATA int            margc;
WGSERVER_DATA char          *margv[INPSIZ / 2];
WGSERVER_DATA void          *mrqptr;
WGSERVER_DATA char           msysid[SIDSIZ];
WGSERVER_DATA struct saunam *namtmp;
WGSERVER_DATA int            nterms;
WGSERVER_DATA int            numfils;
WGSERVER_DATA char          *nxtcmd;
WGSERVER_DATA char          *prfbuf;
WGSERVER_DATA struct reqdat *rqdptr;
WGSERVER_DATA char          *rsptmp;
WGSERVER_DATA struct flddef  rtextFDA[];
WGSERVER_DATA struct usracc *usaptr;
WGSERVER_DATA int            usrnum;
WGSERVER_DATA struct user   *usrptr;
WGSERVER_DATA char          *vdaptr;
WGSERVER_DATA char          *vdatmp;

/* Imported functions (all via THUNKS, no dllimport) */
void          *alcmem(unsigned int size);
void          *alczer(unsigned int nbytes);
void           bgncnc(void);
void           catastro(const char *string, ...);
void           clrprf(void);
void           clsmsg(HMCVFILE mbptr);
char          *cncall(void);
unsigned char  cncchr(void);
unsigned long  cnchex(void);
char          *cncwrd(void);
unsigned char  cncyesno(void);
GBOOL          cnvd2s(void *dpkptr, struct saunam *dpknam);
char          *cnvs2d(struct saunam *dpknam);
int            cntdir(const char *filspc);
unsigned short cofdat(unsigned short date);
void           condex(void);
void           curreq(int reqid);
void           curusr(int uno);
void           cycleme(void (*cycaddr)(void));
void           dclmrq(int minsiz);
void           dclvda(int size);
int            dedcrd(long amt, int asmuch);
GBOOL          dfaAcqLock(void *recptr, const void *key, short keynum, unsigned short obtopt, unsigned short loktyp);
void           dfaClose(DFAFILE *dfap);
void           dfaDelete(void);
GBOOL          dfaInsertDup(void *recptr);
DFAFILE       *dfaOpen(const char *filnam, unsigned short maxlen, const char *owner);
short          dfaQuery(const void *key, short keynum, unsigned short qryopt);
void           dfaRstBlk(void);
void           dfaSetBlk(DFAFILE *bbptr);
GBOOL          dfaUpdateDup(void *recptr);
int            endcnc(void);
GBOOL          fnd1st(struct ffblk *fbptr, const char *filspc, int attr);
GBOOL          fndnxt(struct ffblk *fbptr);
char          *fnmcse(char *fname);
void           galfree(void *ptr);
char          *gmdnam(const char *mdfnam);
char          *gmktemp(char *tmpl);
int            haskey(const char *key);
GBOOL          ismyreq(int reqid, const char *appid);
int            itemcnt(const char *ctlstg);
char          *itemidx(const char *ctlstg, int index);
char          *l2as(long longin);
long           lngopt(int msgnum, long floor, long ceiling);
unsigned char  morcnc(void);
HMCVFILE       opnmsg(const char *mcvfil);
void           outprf(int unum);
void           prf(const char *fmt, ...);
void           prfmsg(int msgnum, ...);
short          qroom(int chan, int priority);
int            rdedcrd(long amt, int asmuch);
void           register_agent(struct agent *agdptr);
int            register_module(struct module *mod);
void           rejectreq(void);
void           rsp2read(struct saunam *name, unsigned short length, void *value, struct flddef *fda);
void           rsp2write(GBOOL ok, unsigned short length, void *data, struct flddef *fda);
void           rstmbk(void);
void           rtkick(int delay, void (*dstrou)(void));
int            rtstcrd(long amt);
GBOOL          sameas(const char *stg1, const char *stg2);
GBOOL          sameto(const char *shorts, const char *longs);
void           senddpk(int chan, char *dstapp, int priority, struct saunam *dpknam, unsigned short length, void *value, struct flddef *fda);
void           setmbk(HMCVFILE mb);
char          *skpwht(const char *cp);
char          *skpwrd(const char *cp);
char          *spr(const char *ctlstg, ...);
GBOOL          stdchk(const char *key);
char          *stgopt(int msgnum);
char          *stlcat(char *dst, const char *src, unsigned int num);
char          *stlcpy(char *dst, const char *src, unsigned int num);
char          *stp4cs(char *buf);
unsigned short today(void);
int            tstcrd(long amt);
struct user   *usroff(int unum);
int            usridx(unsigned long chan);
char          *vdaoff(int unum);
GBOOL          ynopt(int msgnum);

#ifdef __cplusplus
}
#endif

#endif /* WGSERVER_H */
