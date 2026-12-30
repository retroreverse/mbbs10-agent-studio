/*
 * wgserver.h -- WGSERVER.EXE imports, constants, and structs for galreg.dll.
 * Functions listed in THUNKS are declared without __declspec(dllimport).
 * [DATA] imports use extern __declspec(dllimport).
 */
#ifndef WGSERVER_H
#define WGSERVER_H

#ifdef __cplusplus
extern "C" {
#endif

#define MNMSIZ   25
#define INPSIZ   256
#define UIDSIZ   30
#define PSWSIZ   10
#define NADSIZ   30
#define PHOSIZ   16
#define XRFSIZ   15
#define KEYSIZ   16
#define DATSIZ   9

#define SIDSIZ   5
#define AIDSIZ   9
#define SFXSIZ   40

#define LNGSIZ   16
#define LNGDSC   51
#define LNGEDT   41
#define LNGEXT   5
#define LNGYN    13

#define STGLEN   ((unsigned short)0xFFFF)

#define CYCLE    240
#define X2MAIN   0x00000400L
#define WSGCSU   0x01000000L

#define UIDFND   0
#define UIDPMT   -1
#define UIDCAL   -2

typedef short GBOOL;
typedef void *HMCVFILE;

struct user {
    unsigned long flags;     /* 0x00 */
    unsigned long tckrst;    /* 0x04 */
    unsigned long tckonl;    /* 0x08 */
    long baud;               /* 0x0C */
    int usrcls;              /* 0x10 */
    int *keys;               /* 0x14 */
    int state;               /* 0x18 */
    int substt;              /* 0x1C */
};

struct usracc {
    char userid[UIDSIZ];     /* 0x00 */
    char psword[PSWSIZ];     /* 0x1E */
    char usrnam[NADSIZ];     /* 0x28 */
    char usrad1[NADSIZ];     /* 0x46 */
    char usrad2[NADSIZ];     /* 0x64 */
    char usrad3[NADSIZ];     /* 0x82 */
    char usrad4[NADSIZ];     /* 0xA0 */
    char usrpho[PHOSIZ];     /* 0xBE */
    char systyp;             /* 0xCE */
    char usrprf;             /* 0xCF */
    char ansifl;             /* 0xD0 */
    char scnwid;             /* 0xD1 */
    char scnbrk;             /* 0xD2 */
    char scnfse;             /* 0xD3 */
    char age;                /* 0xD4 */
    char sex;                /* 0xD5 */
    unsigned short credat;   /* 0xD6 */
    unsigned short usedat;   /* 0xD8 */
};

struct module {
    char descrp[MNMSIZ];     /* 0x00 */
    short (*lonrou)(void);   /* 0x1C */
    short (*sttrou)(void);   /* 0x20 */
    void (*stsrou)(void);    /* 0x24 */
    short (*injrou)(void);   /* 0x28 */
    short (*lofrou)(void);   /* 0x2C */
    void (*huprou)(void);    /* 0x30 */
    void (*mcurou)(void);    /* 0x34 */
    void (*dlarou)(char *);  /* 0x38 */
    void (*finrou)(void);    /* 0x3C */
};

struct lingo {
    char name[LNGSIZ];       /* 0x00 */
    char desc[LNGDSC];       /* 0x10 */
    char extans[LNGEXT];     /* 0x43 */
    char extasc[LNGEXT];     /* 0x48 */
    char extibm[LNGEXT];     /* 0x4D */
    char editor[LNGEDT];     /* 0x52 */
    char yes[LNGYN];         /* 0x7B */
    char no[LNGYN];          /* 0x88 */
};

struct uidxrf {
    char xrfstg[XRFSIZ + 1]; /* 0x00 */
    char userid[UIDSIZ];     /* 0x10 */
};

struct flddef {
    unsigned long type;      /* 0x00 */
    int nelem;               /* 0x04 */
    int offset;              /* 0x08 */
    struct flddef *substruct;/* 0x0C */
};

struct dfablk {
    long posblk[32];         /* 0x00 */
    char *filnam;            /* 0x80 */
    unsigned short reclen;   /* 0x84 */
    char *key;               /* 0x88 */
    char *data;              /* 0x8C */
    short lastkn;            /* 0x90 */
    unsigned short keylns[24];
    struct flddef *flddefList[24];
    unsigned short unpackKeySiz[24];
};

typedef struct dfablk DFAFILE;

struct saunam {
    char sysid[SIDSIZ];      /* 0x00 */
    char appid[AIDSIZ];      /* 0x05 */
    char usrid[UIDSIZ];      /* 0x0E */
    char flags;              /* 0x2C */
    char suffix[SFXSIZ];     /* 0x2D */
};

struct agent {
    char appid[AIDSIZ];                                        /* 0x00 */
    void (*read)(int direction, struct saunam *dpknam);        /* 0x0C */
    void (*write)(struct saunam *dpknam, unsigned short length, void *value); /* 0x10 */
    void (__stdcall *xferdone)(void);                          /* 0x14 */
    void (__stdcall *abort)(void);                             /* 0x18 */
};

/* Imported [DATA] variables */
extern __declspec(dllimport) char *prfbuf;
extern __declspec(dllimport) int clingo;
extern __declspec(dllimport) struct lingo **languages;
extern __declspec(dllimport) struct uidxrf uidxrf;
extern __declspec(dllimport) int usrnum;
extern __declspec(dllimport) struct user *usrptr;
extern __declspec(dllimport) char *margv[];
extern __declspec(dllimport) char *nxtcmd;
extern __declspec(dllimport) int margc;
extern __declspec(dllimport) int pfnlvl;
extern __declspec(dllimport) int status;
extern __declspec(dllimport) int vdasiz;
extern __declspec(dllimport) char *vdaptr;
extern __declspec(dllimport) char *vdatmp;
extern __declspec(dllimport) int outbsz;
extern __declspec(dllimport) struct saunam *namtmp;
extern __declspec(dllimport) char *rsptmp;
extern __declspec(dllimport) struct usracc *usaptr;
extern __declspec(dllimport) struct flddef rtextFDA[];
extern __declspec(dllimport) struct flddef shortFDA[];

/* Imported functions (all via thunks) */
const char *ncdate(unsigned short date);
void setmbk(HMCVFILE mb);
void rstmbk(void);
char *stgopt(int msgnum);
void dfaSetBlk(struct dfablk *bbptr);
void dfaRstBlk(void);
GBOOL dfaQuery(const void *key, short keynum, unsigned short qryopt);
GBOOL dfaAcqLock(void *recptr, const void *key, short keynum, unsigned short obtopt, unsigned short loktyp);
void dfaUpdate(void *recptr);
void dfaInsert(void *recptr);
void *alczer(unsigned int nbytes);
GBOOL sameas(const char *stg1, const char *stg2);
GBOOL sameto(const char *shorts, const char *longs);
char *spr(const char *ctlstg, ...);
char *stzcpy(char *dst, const char *src, unsigned int num);
void b2ccpy(char *dest, const char *src, unsigned int length);
char *skpwrd(char *cp);
char *stpans(char *str);
void galfree(void *block);
void prfmsg(int msgnum, ...);
char *itemidxd(const char *ctlstg, int index, const char *delim);
int itemcntd(const char *ctlstg, const char *delim);
int haskey(const char *lock);
void hook_announce(void (*annorou)(void));
void addannom(char *message, char *appid, char *cmdstg);
void addanno(char *message);
void register_agent(struct agent *agdptr);
void rsp2read(struct saunam *name, unsigned short length, void *value, struct flddef *fda);
void rsp2write(GBOOL ok, unsigned short length, void *data, struct flddef *fda);
GBOOL stdchk(const char *key);
void rejectreq(void);
char *cnvs2d(struct saunam *saunam);
char *stp4cs(char *buf);
void reflow(char *buf);
HMCVFILE opnmsg(const char *mcvfil);
char *rawmsg(int msgnum);
void clsmsg(HMCVFILE mbptr);
GBOOL ynopt(int msgnum);
DFAFILE *dfaOpen(const char *filnam, unsigned short maxlen, const char *owner);
GBOOL dfaQueryNP(unsigned short qryopt);
void dfaGetLock(void *recptr, const void *key, short keynum, unsigned short getopt, unsigned short loktyp);
long dfaAbs(void);
void dfaGetAbsLock(void *recptr, long abspos, short keynum, unsigned short loktyp);
void dfaDelete(void);
void dfaClose(struct dfablk *dfap);
void catastro(const char *string, ...);
GBOOL samend(const char *longs, const char *ends);
void outprf(int unum);
void prf(const char *fmt, ...);
char *gmdnam(const char *mdfnam);
void howbuy(void);
void globalcmd(int (*rouptr)(void));
int register_module(struct module *mod);
void dclvda(int size);
void condex(void);
void clrxrf(void);
int hdluid(char *stg);
void rstrin(void);
void dfsthn(void);
void bgncnc(void);
int endcnc(void);
unsigned char cncchr(void);
int cncint(void);
char *cncuid(void);
char *cncall(void);
char morcnc(void);

#define dfaQueryEQ(k, n)     dfaQuery((k), (n), 55)
#define dfaQueryNX()         dfaQueryNP(56)
#define dfaQueryGE(k, n)     dfaQuery((k), (n), 59)
#define dfaGetEQ(r, k, n)    dfaGetLock((r), (k), (n), 5, 0)
#define dfaGetAbs(r, p, k)   dfaGetAbsLock((r), (p), (k), 0)
#define dfaAcqEQ(r, k, n)    dfaAcqLock((r), (k), (n), 5, 0)
#define dfaAcqGT(r, k, n)    dfaAcqLock((r), (k), (n), 8, 0)
#define dfaAcqLT(r, k, n)    dfaAcqLock((r), (k), (n), 10, 0)

#define isripu()             (samend(languages[clingo]->name, "/RIP"))

#ifdef __cplusplus
}
#endif

#endif /* WGSERVER_H */
