/*
 * wgserver.h -- WGSERVER.EXE imports, constants, and structs for galfax.dll.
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
#define KEYSIZ      16
#define MNMSIZ      25
#define MTXSIZ      400
#define INPSIZ      256
#define GCMAXPTH    261
#define GCSTRPTH    261
#define GCMAXFNM    13
#define NUMGRPS     17

/* user runtime flags bits */
#define ACTIVE      0x00000020L
#define ISRIAL      0x00000200L
#define ISGCDI      0x00200000L

/* special GSBL / WGSERVER status codes */
#define CYCLE       240

/* DFA constants */
#define SEGMAX      24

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
#define dfaGetEQ(r, k, n)    dfaGetLock((r), (k), (n), 5, 0)
#define dfaGetNX(r)          dfaGetLock((r), NULL, -1, 6, 0)
#define dfaGetPR(r)          dfaGetLock((r), NULL, -1, 7, 0)
#define dfaGetGT(r, k, n)    dfaGetLock((r), (k), (n), 8, 0)
#define dfaGetGE(r, k, n)    dfaGetLock((r), (k), (n), 9, 0)
#define dfaGetLT(r, k, n)    dfaGetLock((r), (k), (n), 10, 0)
#define dfaGetLE(r, k, n)    dfaGetLock((r), (k), (n), 11, 0)
#define dfaGetLO(r, n)       dfaGetLock((r), NULL, (n), 12, 0)
#define dfaGetHI(r, n)       dfaGetLock((r), NULL, (n), 13, 0)

#define dfaAcqEQ(r, k, n)    dfaAcqLock((r), (k), (n), 5, 0)
#define dfaAcqGT(r, k, n)    dfaAcqLock((r), (k), (n), 8, 0)
#define dfaAcqGE(r, k, n)    dfaAcqLock((r), (k), (n), 9, 0)
#define dfaAcqLT(r, k, n)    dfaAcqLock((r), (k), (n), 10, 0)
#define dfaAcqLE(r, k, n)    dfaAcqLock((r), (k), (n), 11, 0)
#define dfaAcqLO(r, n)       dfaAcqLock((r), NULL, (n), 12, 0)
#define dfaAcqHI(r, n)       dfaAcqLock((r), NULL, (n), 13, 0)

#ifndef WGSERVER_DATA
#define WGSERVER_DATA extern __declspec(dllimport)
#endif

/* Imported [DATA] variables */
WGSERVER_DATA int            vdasiz;
WGSERVER_DATA char          *vdaptr;
WGSERVER_DATA int            usrnum;
WGSERVER_DATA struct sysvbl  sv;
WGSERVER_DATA int           *grpnum;
WGSERVER_DATA int           *channel;
WGSERVER_DATA int            outbsz;
WGSERVER_DATA int            status;
WGSERVER_DATA int            nterms;
WGSERVER_DATA char          *margv[INPSIZ / 2];
WGSERVER_DATA int            margc;
WGSERVER_DATA struct user   *usrptr;
WGSERVER_DATA char          *vdatmp;
WGSERVER_DATA char           input[INPSIZ];

/* Imported functions (all via THUNKS, no dllimport) */
char *gmdnam(const char *mdfnam);
char *getMsgBlk(int msgnum);
void dfsthn(void);
void dfaRstBlk(void);
DFAFILE *dfaOpen(const char *filnam, unsigned short maxlen, const char *owner);
void dfaInsertV(void *recptr, unsigned short length);
char *gmktemp(char *tmpl);
GBOOL dfaAcqLock(void *recptr, const void *key, short keynum, unsigned short obtopt, unsigned short loktyp);
void dclvda(int size);
void dfaClose(struct dfablk *dfap);
void dfaDelete(void);
void dfaGetLock(void *recptr, const void *key, short keynum, unsigned short getopt, unsigned short loktyp);
void curusr(int uno);
int uhskey(const char *uid, const char *key);
void dfaSetBlk(struct dfablk *bbptr);
int crdusr(char *keyuid, const char *tckstg, GBOOL real, GBOOL affall);
int tokopt(int msgnum, ...);
void clsmsg(HMCVFILE mbptr);
void clrmlt(void);
char *stgopt(int msgnum);
void catastro(const char *string, ...);
char *skpwht(const char *cp);
void shocst(const char *brief, const char *detail, ...);
int baudat(unsigned long baud, int blink);
void *alczer(unsigned int nbytes);
GBOOL sameas(const char *stg1, const char *stg2);
void *alcrsz(void *mptr, unsigned int oldsize, unsigned int newsize);
void rstrin(void);
void *alcmem(unsigned int size);
void rstmbk(void);
void rstchn(void);
int register_module(struct module *mod);
void prfmlt(int msgnum, ...);
void parsin(void);
void paccit(void);
void rtkick(int delay, void (*dstrou)(void));
GBOOL sameto(const char *shorts, const char *longs);
void setmbk(HMCVFILE mb);
void shochl(char *legend, char sing, int attr);
HMCVFILE opnmsg(const char *mcvfil);
int onsysn(const char *uid, GBOOL invis);
char *spr(const char *ctlstg, ...);
int numopt(int msgnum, int floor, int ceiling);
char *stlcat(char *dst, const char *src, unsigned int num);
char *stlcpy(char *dst, const char *src, unsigned int num);
char *stpans(char *str);
unsigned short now(void);
char *unpad(char *cp);
struct user *usroff(int unum);
char *vdaoff(int unum);
long lngopt(int msgnum, long floor, long ceiling);
char *l2as(long longin);
GBOOL ynopt(int msgnum);
int injoth(void);

#ifdef __cplusplus
}
#endif

#endif /* WGSERVER_H */
