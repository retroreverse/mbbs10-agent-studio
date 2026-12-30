/*
 * wgserver.h -- WGSERVER.EXE imports, constants, and structs for galmjd.dll.
 *
 * Functions listed in THUNKS are declared WITHOUT __declspec(dllimport).
 * [DATA] imports use extern __declspec(dllimport).
 */
#ifndef WGSERVER_H
#define WGSERVER_H

#ifdef __cplusplus
extern "C" {
#endif

#define INPSIZ   256
#define DFTIMX   127
#define MNMSIZ   25
#define UIDSIZ   30
#define PSWSIZ   10
#define NADSIZ   30
#define PHOSIZ   16
#define KEYSIZ   16
#define DATSIZ   9
#define AXSSIZ   7

#define SIDSIZ   5
#define AIDSIZ   9
#define SFXSIZ   40

#define LNGSIZ   16
#define LNGDSC   51
#define LNGEDT   41
#define LNGEXT   5
#define LNGYN    13

#define VACANT   0
#define ONLINE   1
#define BBSPRV   2
#define SUPIPG   3

#define AWAITC   -7

#define NOINJO   0x00000001L
#define INJOIP   0x00000002L
#define NOHDWE   0x00000008L
#define IS2698   0x00000080L
#define NOZAP    0x00000100L
#define ISRIAL   0x00000200L
#define X2MAIN   0x00000400L
#define CONCEX   0x00000800L
#define ISGCSU   0x00800000L

#define ANSON    1

#define CYCLE    240

#define MAXREQS  30
#define GLCSIZ   16
#define SEGMAX   24

#define CVTFLD_END     0x0
#define CVTFLD_CHAR    0x1
#define CVTFLD_SHORT   0x2
#define CVTSUBFLD_RTEXT 0x00010000L
#define CVTFLD_RTEXT   (CVTFLD_CHAR | CVTSUBFLD_RTEXT)

typedef short GBOOL;
typedef void *HMCVFILE;

struct flddef {
    unsigned long type;         /* 0x00 */
    int nelem;                  /* 0x04 */
    int offset;                 /* 0x08 */
    struct flddef *substruct;   /* 0x0C */
};

struct clstab {
    char clname[KEYSIZ];
};

struct user {
    unsigned long flags;        /* 0x00 */
    unsigned long tckrst;       /* 0x04 */
    unsigned long tckonl;       /* 0x08 */
    long baud;                  /* 0x0C */
    int usrcls;                 /* 0x10 */
    int *keys;                  /* 0x14 */
    int state;                  /* 0x18 */
    int substt;                 /* 0x1C */
    int lofstt;                 /* 0x20 */
    int usetmr;                 /* 0x24 */
    int minut4;                 /* 0x28 */
    int countr;                 /* 0x2C */
    int pfnacc;                 /* 0x30 */
    int nazapc;                 /* 0x34 */
    int linlim;                 /* 0x38 */
    int lingo;                  /* 0x3C */
    int entstt;                 /* 0x40 */
    struct clstab *cltptr;      /* 0x44 */
    void (*polrou)(void);       /* 0x48 */
    short crdrat;               /* 0x4C */
};

struct usracc {
    char userid[UIDSIZ];        /* 0x00 */
    char psword[PSWSIZ];        /* 0x1E */
    char usrnam[NADSIZ];        /* 0x28 */
    char usrad1[NADSIZ];        /* 0x46 */
    char usrad2[NADSIZ];        /* 0x64 */
    char usrad3[NADSIZ];        /* 0x82 */
    char usrad4[NADSIZ];        /* 0xA0 */
    char usrpho[PHOSIZ];        /* 0xBE */
    char systyp;                /* 0xCE */
    char usrprf;                /* 0xCF */
    unsigned char ansifl;       /* 0xD0 */
    unsigned char scnwid;       /* 0xD1 */
    unsigned char scnbrk;       /* 0xD2 */
    unsigned char scnfse;       /* 0xD3 */
    unsigned char age;          /* 0xD4 */
    char sex;                   /* 0xD5 */
    unsigned short credat;      /* 0xD6 */
    unsigned short usedat;      /* 0xD8 */
    short csicnt;               /* 0xDA */
    short flags;                /* 0xDC */
    short access[AXSSIZ];       /* 0xDE */
    long emllim;                /* 0xEC */
    char prmcls[KEYSIZ];        /* 0xF0 */
    char curcls[KEYSIZ];        /* 0x100 */
    long timtdy;                /* 0x110 */
    unsigned short daystt;      /* 0x114 */
    unsigned short fgvdys;      /* 0x116 */
    long creds;                 /* 0x118 */
    long totcreds;              /* 0x11C */
    long totpaid;               /* 0x120 */
    char birthd[DATSIZ];        /* 0x124 */
};

struct module {
    char descrp[MNMSIZ];        /* 0x00 */
    short (*lonrou)(void);      /* 0x1C */
    short (*sttrou)(void);      /* 0x20 */
    void (*stsrou)(void);       /* 0x24 */
    short (*injrou)(void);      /* 0x28 */
    short (*lofrou)(void);      /* 0x2C */
    void (*huprou)(void);       /* 0x30 */
    void (*mcurou)(void);       /* 0x34 */
    void (*dlarou)(char *);     /* 0x38 */
    void (*finrou)(void);       /* 0x3C */
};

struct lingo {
    char name[LNGSIZ];          /* 0x00 */
    char desc[LNGDSC];          /* 0x10 */
    char extans[LNGEXT];        /* 0x43 */
    char extasc[LNGEXT];        /* 0x48 */
    char extibm[LNGEXT];        /* 0x4D */
    char editor[LNGEDT];        /* 0x52 */
    char yes[LNGYN];            /* 0x7B */
    char no[LNGYN];             /* 0x88 */
};

struct dfablk {
    long posblk[32];            /* 0x00 */
    char *filnam;               /* 0x80 */
    unsigned short reclen;      /* 0x84 */
    char *key;                  /* 0x88 */
    char *data;                 /* 0x8C */
    short lastkn;               /* 0x90 */
    unsigned short keylns[SEGMAX];
    struct flddef *flddefList[SEGMAX];
    unsigned short unpackKeySiz[SEGMAX];
};

typedef struct dfablk DFAFILE;

struct saunam {
    char sysid[SIDSIZ];         /* 0x00 */
    char appid[AIDSIZ];         /* 0x05 */
    char usrid[UIDSIZ];         /* 0x0E */
    char flags;                 /* 0x2C */
    char suffix[SFXSIZ];        /* 0x2D */
};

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
    char appid[AIDSIZ];                                             /* 0x00 */
    void (*read)(int direction, struct saunam *dpknam);             /* 0x0C */
    void (*write)(struct saunam *dpknam, unsigned short length, void *value); /* 0x10 */
    void (*xferdone)(void);                                         /* 0x14 */
    void (*abort)(void);                                            /* 0x18 */
};

/* Imported [DATA] variables */
extern __declspec(dllimport) int mmucrr;
extern __declspec(dllimport) int kilipg;
extern __declspec(dllimport) int kilctr;
extern __declspec(dllimport) struct saunam *namtmp;
extern __declspec(dllimport) char *rsptmp;
extern __declspec(dllimport) int greqid;
extern __declspec(dllimport) char *mrqptr;
extern __declspec(dllimport) struct reqdat *rqdptr;
extern __declspec(dllimport) int actdet;
extern __declspec(dllimport) int maxcat;
extern __declspec(dllimport) int outbsz;
extern __declspec(dllimport) char *vdaptr;
extern __declspec(dllimport) int numcat;
extern __declspec(dllimport) int status;
extern __declspec(dllimport) int margc;
extern __declspec(dllimport) char *margv[];
extern __declspec(dllimport) char input[];
extern __declspec(dllimport) int *channel;
extern __declspec(dllimport) struct user *othusp;
extern __declspec(dllimport) struct user *usrptr;
extern __declspec(dllimport) int othusn;
extern __declspec(dllimport) int usrnum;
extern __declspec(dllimport) int nterms;
extern __declspec(dllimport) struct usracc *othuap;
extern __declspec(dllimport) struct lingo **languages;
extern __declspec(dllimport) int clingo;
extern __declspec(dllimport) struct flddef rtextFDA[];

/* Imported functions (all via thunks) */
HMCVFILE opnmsg(const char *mcvfil);
void clsmsg(HMCVFILE mbptr);
void setmbk(HMCVFILE mb);
GBOOL ynopt(int msgnum);
int chropt(int msgnum);
char *stgopt(int msgnum);
DFAFILE *dfaOpen(const char *filnam, unsigned short maxlen, const char *owner);
void dfaSetBlk(struct dfablk *bbptr);
void dfaRstBlk(void);
GBOOL dfaQuery(const void *key, short keynum, unsigned short qryopt);
GBOOL dfaQueryNP(unsigned short qryopt);
void dfaGetLock(void *recptr, const void *key, short keynum, unsigned short getopt, unsigned short loktyp);
GBOOL dfaAcqLock(void *recptr, const void *key, short keynum, unsigned short obtopt, unsigned short loktyp);
long dfaAbs(void);
void dfaGetAbsLock(void *recptr, long abspos, short keynum, unsigned short loktyp);
void dfaUpdate(void *recptr);
void dfaInsert(void *recptr);
void dfaDelete(void);
void dfaClose(struct dfablk *dfap);
void rtkick(int delay, void (*dstrou)(void));
char *firstwd(char *string);
char *nextwd(void);
char *lastwd(char *string);
void *alcmem(unsigned int size);
GBOOL sameas(const char *stg1, const char *stg2);
GBOOL samend(const char *longs, const char *ends);
char *spr(const char *ctlstg, ...);
char *stzcpy(char *dst, const char *src, unsigned int num);
char *stlcpy(char *dst, const char *src, unsigned int num);
char *skpwht(const char *cp);
char *skpwrd(char *cp);
void outprf(int unum);
void prf(const char *fmt, ...);
void prfmsg(int msgnum, ...);
char *itemidx(const char *ctlstg, int index);
char *gmdnam(const char *mdfnam);
int haskey(const char *lock);
int keynam(const char *keyname);
struct usracc *uacoff(int unum);
int tstcrd(long amt);
int otstcrd(int unum, long amt, GBOOL real);
int usridx(int chan);
int register_module(struct module *mod);
void dclvda(int size);
char *vdaoff(int unum);
void condex(void);
void chkdft(char c);
char getdft(void);
void rstchn(void);
int injoth(void);
void curusr(int uno);
void dfsthn(void);
char *getMsgBlk(int msgnum);
struct user *usroff(int unum);
int baudat(unsigned long baud, int blink);
void bgncnc(void);
int endcnc(void);
char cncchr(void);
int cncint(void);
char cncyesno(void);
char *cncwrd(void);
char *cncall(void);
char morcnc(void);
int cnchex(void);
void shochl(char *legend, char sing, int attr);
GBOOL samepatu(char *sau1, char *sau2, GBOOL exact);
void register_dpkfda(char *appid, char *key, struct flddef *fda);
void register_agent(struct agent *agdptr);
void curreq(int reqid);
GBOOL ismyreq(int reqid, char *appid);
void dclmrq(int minsiz);
char *mrqoff(int reqid);
void cycleme(void (*cycaddr)(void));
void rsp2read(struct saunam *name, unsigned short length, void *value, struct flddef *fda);
void rsp2write(GBOOL ok, unsigned short length, void *data, struct flddef *fda);
GBOOL stdchk(char *key);
void rejectreq(void);
void r2wprf(GBOOL ok);
char *cnvs2d(struct saunam *saunam);
GBOOL vtmsndok(int tochan);
void vtmsend(int srcid, int length, void *value);

#define dfaQueryEQ(k, n)     dfaQuery((k), (n), 55)
#define dfaQueryNX()         dfaQueryNP(56)
#define dfaGetEQ(r, k, n)    dfaGetLock((r), (k), (n), 5, 0)
#define dfaGetAbs(r, p, k)   dfaGetAbsLock((r), (p), (k), 0)
#define dfaAcqEQ(r, k, n)    dfaAcqLock((r), (k), (n), 5, 0)
#define dfaAcqGT(r, k, n)    dfaAcqLock((r), (k), (n), 8, 0)
#define dfaAcqLT(r, k, n)    dfaAcqLock((r), (k), (n), 10, 0)

#define srvrqid(u, r)        ((u) * MAXREQS + (r))
#define isripu()             (samend(languages[clingo]->name, "/RIP"))

#ifdef __cplusplus
}
#endif

#endif /* WGSERVER_H */
