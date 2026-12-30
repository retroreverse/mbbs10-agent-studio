/*
 * wgserver.h -- WGSERVER.EXE ordinal imports used by GALDMA.DLL.
 */
#ifndef WGSERVER_H
#define WGSERVER_H

#ifdef __cplusplus
extern "C" {
#endif

#ifndef MNMSIZ
#define MNMSIZ 25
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
    int rsv38;               /* 0x38 */
    int clingo;              /* 0x3C */
    int rsv40;               /* 0x40 */
    void *clsptr;            /* 0x44 */
};

struct usracc {              /* 0x130 bytes */
    char userid[30];         /* 0x00 */
    char psword[10];         /* 0x1E */
    char username[30];       /* 0x28 */
    char pad46[0xCF - 0x46]; /* 0x46 */
    unsigned char flags;     /* 0xCF */
    unsigned char ttype;     /* 0xD0 */
    unsigned char scnwid;    /* 0xD1 */
    unsigned char scnhgt;    /* 0xD2 */
    unsigned char scnlen;    /* 0xD3 */
    char padD4[2];           /* 0xD4 */
    unsigned short credat;   /* 0xD6 */
    unsigned short usedat;   /* 0xD8 */
    char padDA[2];           /* 0xDA */
    unsigned char sysflg;    /* 0xDC */
    char padDD[0xF0 - 0xDD]; /* 0xDD */
    char savcls[16];         /* 0xF0 */
    char clsname[16];        /* 0x100 */
    char pad110[4];          /* 0x110 */
    short credits;           /* 0x114 */
    short rsv116;            /* 0x116 */
    char pad118[0x124 - 0x118]; /* 0x118 */
    char bday[9];            /* 0x124 */
    char pad12D[3];          /* 0x12D */
};

struct usrcls {
    char pad00[0x40];        /* 0x00 */
    char nxtcls[20];         /* 0x40 */
    short credits;           /* 0x54 */
    char pad56[0x60 - 0x56]; /* 0x56 */
    unsigned char flags;     /* 0x60 */
    char pad61[7];           /* 0x61 */
    short nusers;            /* 0x68 */
};

struct module {
    char descrp[MNMSIZ];     /* 0x00 */
    int (*lonrou)(void);     /* 0x1C */
    int (*sttrou)(void);     /* 0x20 */
    void (*stsrou)(void);    /* 0x24 */
    int (*injrou)(void);     /* 0x28 */
    short (*lofrou)(void);   /* 0x2C */
    void (*huprou)(void);    /* 0x30 */
    void (*mcurou)(void);    /* 0x34 */
    void (*dlarou)(char *);  /* 0x38 */
    void (*finrou)(void);    /* 0x3C */
};

/*--- WGSERVER.EXE [DATA] imports ----------------------------------------*/

extern __declspec(dllimport) int mxmssz;
extern __declspec(dllimport) int nlingo;
extern __declspec(dllimport) int clingo;
extern __declspec(dllimport) char *prfbuf;
extern __declspec(dllimport) struct usracc *usaptr;
extern __declspec(dllimport) struct usrcls *clsptr;
extern __declspec(dllimport) void *accbb;
extern __declspec(dllimport) int decusn;
extern __declspec(dllimport) struct user *decusp;
extern __declspec(dllimport) int deccst;
extern __declspec(dllimport) void (*decusr)(void);
extern __declspec(dllimport) struct module **module;
extern __declspec(dllimport) int usrnum;
extern __declspec(dllimport) int uisusn;
extern __declspec(dllimport) struct user *usrptr;
extern __declspec(dllimport) void *supmb;
extern __declspec(dllimport) char *nxtcmd;
extern __declspec(dllimport) void (*hdlrst)(void);
extern __declspec(dllimport) void (*loncdi)(void);
extern __declspec(dllimport) void (*hdlrlg)(void);
extern __declspec(dllimport) short (*alwsup)(void);
extern __declspec(dllimport) int vdasiz;
extern __declspec(dllimport) char *vdatmp;
extern __declspec(dllimport) char genbuf[];
extern __declspec(dllimport) int sgnusz;
extern __declspec(dllimport) int minuid;
extern __declspec(dllimport) int (*chkuid)(char *);
extern __declspec(dllimport) int (*chkacc)(void);
extern __declspec(dllimport) short (*vallon)(void);
extern __declspec(dllimport) int actdet;
extern __declspec(dllimport) char *poslng;
extern __declspec(dllimport) int nterms;

/*--- WGSERVER.EXE thunked function imports ------------------------------*/

unsigned short today(void);
void *opnmsg(const char *mcvfil);
void setmbk(void *mbk);
void rstmbk(void);
long lngopt(int msgnum, long floor, long ceiling);
int numopt(int msgnum, int floor, int ceiling);
char ynopt(int msgnum);
char *stgopt(int msgnum);
void dfaSetBlk(void *blk);
void dfaRstBlk(void);
void dfaInsert(void *rec);
int lngfnd(const char *name);
void *alczer(unsigned int nbytes);
void catastro(const char *string, ...);
char *spr(const char *ctlstg, ...);
void stzcpy(char *dst, const char *src, int maxsiz);
char *getasc(int msgnum);
char *stpans(char *stg);
void *galmalloc(unsigned int size);
void galfree(void *block);
void outprf(int unum);
void prf(const char *ctlstg, ...);
void prfmsg(int msgnum, ...);
void clrprf(void);
void nkyrec(void *rec);
void loadkeys(const char *cls);
int haskey(const char *key);
struct usrcls *fndcls(const char *cls);
void tfcchg(long bytes, long rate);
void addxrf(void *rec);
int getgen(char *buf, struct usracc *usa);
int onbbs(struct usracc *usa, int flag);
void byenow(int msgnum);
int numcdi(const char *chtype);
void bbsdsc(int unum);
void rstrxf(void);
void stansi(void);
void echon(void);
void lonstf(void);
void audlon(void);
char *getMsgBlk(int msgnum);
struct user *usroff(int unum);
void gopage(const char *pagename, int a, int b);
char *xlttxv(char *stg, int maxsiz);
int okbday(const char *bday);
int valuid(const char *uid);
void loadup(void);
void endsup(void);
void shocst(const char *brief, const char *detail, ...);
void shochl(const char *text, int a, int b);
void bgnaus(int flag);
int cntcand(void);

#ifdef __cplusplus
}
#endif

#endif /* WGSERVER_H */
