/*
 * wgserver.h -- WGSERVER.EXE imports used by WGSFSE.DLL.
 *
 * All imported functions appear in WGSFSE.DLL's THUNKS table, so they are
 * declared WITHOUT __declspec(dllimport).  All [DATA] imports use
 * extern __declspec(dllimport).
 */
#ifndef WGSERVER_H
#define WGSERVER_H

#ifdef __cplusplus
extern "C" {
#endif

#ifndef MNMSIZ
#define MNMSIZ 25
#endif
#ifndef UIDSIZ
#define UIDSIZ 30
#endif
#ifndef PSWSIZ
#define PSWSIZ 10
#endif
#ifndef NADSIZ
#define NADSIZ 30
#endif
#ifndef PHOSIZ
#define PHOSIZ 16
#endif
#ifndef KEYSIZ
#define KEYSIZ 16
#endif
#ifndef DATSIZ
#define DATSIZ 9
#endif
#ifndef INPSIZ
#define INPSIZ 1024
#endif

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
    int unk38;               /* 0x38 */
    int lingo;               /* 0x3C */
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
    unsigned char ansifl;    /* 0xD0 */
    unsigned char scnwid;    /* 0xD1 */
    unsigned char scnbrk;    /* 0xD2 */
    unsigned char scnfse;    /* 0xD3 */
    unsigned char age;       /* 0xD4 */
    char sex;                /* 0xD5 */
    unsigned short credat;   /* 0xD6 */
    unsigned short usedat;   /* 0xD8 */
    short csicnt;            /* 0xDA */
    short flags;             /* 0xDC */
    short access[7];         /* 0xDE */
    long emllim;             /* 0xEC */
    char prmcls[KEYSIZ];     /* 0xF0 */
    char curcls[KEYSIZ];     /* 0x100 */
    long timtdy;             /* 0x110 */
    unsigned short daystt;   /* 0x114 */
    unsigned short fgvdys;   /* 0x116 */
    long creds;              /* 0x118 */
    long totcreds;           /* 0x11C */
    long totpaid;            /* 0x120 */
    char birthd[DATSIZ];     /* 0x124 */
};

struct module {
    char descrp[MNMSIZ];     /* 0x00 */
    int (*lonrou)(void);     /* 0x1C */
    int (*sttrou)(void);     /* 0x20 */
    void (*stsrou)(void);    /* 0x24 */
    int (*injrou)(void);     /* 0x28 */
    int (*lofrou)(void);     /* 0x2C */
    void (*huprou)(void);    /* 0x30 */
    void (*mcurou)(void);    /* 0x34 */
    void (*dlarou)(char *);  /* 0x38 */
    void (*finrou)(void);    /* 0x3C */
};

struct ftfscb {
    char fname[8 + 1 + 3 + 1];
    char isopen;
    unsigned short dosdat;
    unsigned short dostim;
    long unxtim;
    long estbyt;
    long actbyt;
    long maxbyt;
    long actpak;
    long acttck;
    long garbag;
    long tmouts;
    long retrys;
    unsigned short stecnt;
    long window;
    unsigned short paksiz;
    unsigned short tryfil;
    unsigned short actfil;
    int state;
    unsigned short tckbyt;
    unsigned short tckstt;
    unsigned short tckfil;
    unsigned short tckact;
    char *abwhy;
};

typedef void *HMCVFILE;

/*--- WGSERVER.EXE [DATA] imports ----------------------------------------*/

extern __declspec(dllimport) HMCVFILE curmbk;
extern __declspec(dllimport) int clingo;
extern __declspec(dllimport) void **languages;
extern __declspec(dllimport) char *prfbuf;
extern __declspec(dllimport) char *prfptr;
extern __declspec(dllimport) char *pfnptr;
extern __declspec(dllimport) struct usracc *usaptr;
extern __declspec(dllimport) int (*bgnedt)(int txtsiz, char *txtbuf, int tpcsiz, char *tpcbuf, void (*dunrou)(int), int flags);
extern __declspec(dllimport) int (*inedit)(int unum, void (*dunrou)(int));
extern __declspec(dllimport) void (*edtimr)(int (*imrrou)(long));
extern __declspec(dllimport) void (*edtpfn)(int pfnlvl);
extern __declspec(dllimport) int nterms;
extern __declspec(dllimport) int usrnum;
extern __declspec(dllimport) int othusn;
extern __declspec(dllimport) struct user *usrptr;
extern __declspec(dllimport) char *margv[];
extern __declspec(dllimport) char *nxtcmd;
extern __declspec(dllimport) int margc;
extern __declspec(dllimport) int inplen;
extern __declspec(dllimport) int pfnlvl;
extern __declspec(dllimport) int pfceil;
extern __declspec(dllimport) int status;
extern __declspec(dllimport) int vdasiz;
extern __declspec(dllimport) void (*hangups)(void);
extern __declspec(dllimport) char *syskey;
extern __declspec(dllimport) int outbsz;
extern __declspec(dllimport) unsigned long eurmsk;
extern __declspec(dllimport) int actdet;
extern __declspec(dllimport) struct ftfscb *ftfscb;
extern __declspec(dllimport) char *ftfbuf;
extern __declspec(dllimport) char *vdatmp;
extern __declspec(dllimport) char input[256];

/*--- WGSERVER.EXE thunked function imports ------------------------------*/

HMCVFILE opnmsg(const char *mcvfil);
void clsmsg(HMCVFILE mbptr);
void setmbk(HMCVFILE mb);
void rstmbk(void);
int numopt(int msgnum, int floor, int ceiling);
void *alczer(unsigned int nbytes);
void catastro(const char *string, ...);
char *l2as(long longin);
short sameas(const char *stg1, const char *stg2);
short sameto(const char *shorts, const char *longs);
short samend(const char *longs, const char *ends);
char *spr(const char *ctlstg, ...);
char *stzcpy(char *dst, const char *src, unsigned int num);
char *stlcpy(char *dst, const char *src, unsigned int num);
char *stpans(char *str);
void outprf(int unum);
void prf(const char *fmt, ...);
void prfmsg(int msgnum, ...);
void clrprf(void);
char lingyn(char c);
char *gmdnam(const char *mdfnam);
int profan(char *stg);
int haskey(const char *lock);
int register_module(struct module *mod);
void clrinp(void);
void rstrxf(void);
void echon(void);
void dftinj(void);
struct user *usroff(int unum);
void bgncnc(void);
int endcnc(void);
unsigned char cncchr(void);
int cncint(void);
long cnclon(void);
unsigned char cncyesno(void);
char *cncall(void);
unsigned char morcnc(void);
void shocst(const char *brief, const char *detail, ...);
int fileup(char *fname, char *prot, int (*fuphdl)(int fupcod));

#ifdef __cplusplus
}
#endif

#endif /* WGSERVER_H */
