/*
 * wgserver.h -- WGSERVER.EXE imports, constants, and structs for galnntp.dll.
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
typedef struct dfablk DFAFILE;

#ifndef fldoff
#define fldoff(struc, field) offsetof(struct struc, field)
#endif

/* Sizes and general limits */
#define UIDSIZ      30
#define PSWSIZ      10
#define NADSIZ      30
#define PHOSIZ      16
#define KEYSIZ      16
#define AXSSIZ      7
#define DATSIZ      9
#define MNMSIZ      25
#define MTXSIZ      400
#define INPSIZ      256
#define GCMAXPTH    261
#define GCSTRPTH    261
#define GCMAXFNM    13

/* fileparts() selectors */
#define GCPART_PATH 0
#define GCPART_FNAM 1
#define GCPART_FILE 2
#define GCPART_EXTN 3
#define GCPART_DRVS 4

/* user runtime flags bits */
#define NOINJO      0x00000001L
#define INJOIP      0x00000002L
#define BYEBYE      0x00000004L
#define ACTIVE      0x00000020L
#define MASTER      0x00000040L
#define INVISB      0x00002000L

struct ffblk {
    long           ff_reserved;
    long           ff_fsize;
    unsigned long  ff_attrib;
    unsigned short ff_ftime;
    unsigned short ff_fdate;
    char           ff_name[260];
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
    char           ansifl;
    char           scnwid;
    char           scnbrk;
    char           scnfse;
    char           age;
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

struct module {
    char  descrp[MNMSIZ];
    GBOOL (*lonrou)(void);
    GBOOL (*sttrou)(void);
    void  (*stsrou)(void);
    GBOOL (*injrou)(void);
    short (*lofrou)(void);
    void  (*huprou)(void);
    void  (*mcurou)(void);
    void  (*dlarou)(char *uid);
    void  (*finrou)(void);
};

/* DFA helper macros */
#define dfaGetAbs(r, p, k)   dfaGetAbsLock((r), (p), (k), 0)
#define dfaAbsRec(r, k)      dfaGetAbsLock((r), dfaAbs(), (k), 0)
#define dfaQueryEQ(k, n)     dfaQuery((k), (n), 55)
#define dfaQueryNX()         dfaQueryNP(56)
#define dfaQueryPR()         dfaQueryNP(57)
#define dfaQueryGT(k, n)     dfaQuery((k), (n), 58)
#define dfaQueryGE(k, n)     dfaQuery((k), (n), 59)
#define dfaQueryLT(k, n)     dfaQuery((k), (n), 60)
#define dfaQueryLE(k, n)     dfaQuery((k), (n), 61)
#define dfaQueryLO(k)        dfaQuery(NULL, (k), 62)
#define dfaQueryHI(k)        dfaQuery(NULL, (k), 63)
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
WGSERVER_DATA int            errcod;
WGSERVER_DATA int            kilipg;
WGSERVER_DATA unsigned long  rsptim;
WGSERVER_DATA int            nterms;
WGSERVER_DATA struct usracc *usaptr;
WGSERVER_DATA unsigned int   mxmssz;
WGSERVER_DATA int            usrnum;
WGSERVER_DATA struct user   *usrptr;
WGSERVER_DATA int            status;
WGSERVER_DATA void          *vdaptr;
WGSERVER_DATA char          *vdatmp;
WGSERVER_DATA int            outbsz;
WGSERVER_DATA int            vdasiz;
WGSERVER_DATA char          *prfbuf;

/* Imported functions (all via THUNKS, no dllimport) */
char          *msgscan(const char *mcvfil, const char *key);
void           dfaClose(DFAFILE *dfap);
DFAFILE       *dfaOpen(const char *filnam, unsigned short maxlen, const char *owner);
void           clsmsg(HMCVFILE mbptr);
HMCVFILE       opnmsg(const char *mcvfil);
char          *fileparts(short filpart, const char *fullname, char *dstbuf, short dstsiz);
void           shochl(const char *text, int line, int col);
void           shocst(const char *brief, const char *detail, ...);
char          *xlttxv(char *msg, int maxlen);
char          *getMsgBlk(int msgnum);
void           dfsthn(void);
void           stansi(void);
int            numonl(int modno);
int            numcdi(const char *chtype);
void           rstchn(void);
void           dclvda(unsigned int nbytes);
int            register_module(struct module *modp);
int            nliniu(void);
int            low_haskey(const char *key, int unum, struct user *up);
void           loadkeys(const char *clsname);
char          *strmove(void *dst, const void *src);
char          *skptwht(const char *cp);
unsigned long  crc32(const void *buf, unsigned int len);
const char    *gmdnam(const char *mdfnam);
void           mfytask(int taskid, void (*tskaddr)(int taskid));
int            initask(void (*tskaddr)(int taskid));
void           clrprf(void);
void           prfmsg(int msgnum, ...);
void           prf(const char *fmt, ...);
void           outprf(int unum);
void           galfree(void *block);
char          *strrpl(char *str, char och, char nch);
char          *stpans(char *str);
char          *unpad(char *cp);
char          *getasc(int msgnum);
char          *rmvwht(char *str);
GBOOL          alldgs(const char *str);
char          *stlcat(char *dst, const char *src, unsigned int num);
char          *stlcpy(char *dst, const char *src, unsigned int num);
char          *stzcpy(char *dst, const char *src, unsigned int num);
char          *spr(const char *ctlstg, ...);
GBOOL          samend(const char *longs, const char *ends);
GBOOL          sameto(const char *shorts, const char *longs);
GBOOL          sameas(const char *stg1, const char *stg2);
char          *l2as(long longin);
void           catastro(const char *string, ...);
void          *alcrsz(void *block, unsigned int oldsiz, unsigned int newsiz);
void          *alczer(unsigned int nbytes);
void          *alcmem(unsigned int size);
void           rtkick(int delay, void (*dstrou)(void));
void           cfgSetStr(const char *sect, int dummy, const char *src, char *dst, unsigned int dstsiz);
char          *cfgGetStr(const char *sect, int dummy, const char *dflt, char *dst, unsigned int dstsiz, const char *appinf);
void           dfaDelete(void);
void           dfaGetAbsLock(void *recptr, long abspos, short keynum, unsigned short loktyp);
long           dfaAbs(void);
GBOOL          dfaAcqLock(void *recptr, const void *key, short keynum, unsigned short obtopt, unsigned short loktyp);
GBOOL          dfaQueryNP(unsigned short qryopt);
GBOOL          dfaQuery(const void *key, short keynum, unsigned short qryopt);
void           dfaRstBlk(void);
void           dfaSetBlk(DFAFILE *bbptr);
char          *stgopt(int msgnum);
GBOOL          ynopt(int msgnum);
int            numopt(int msgnum, int floor, int ceiling);
void           rstmbk(void);
void           setmbk(HMCVFILE mb);
long           dskfre(const char *path);
void           dfaInsert(void *recptr);
void           dfaUpdate(void *recptr);
unsigned short cofdat(unsigned short date);
void           hook_finalshutdown(void (*ffinrou)(void));
int            memstp(char *buf, int len, int c);
char          *strstp(char *str, char c);
int            strpln(const char *s);
GBOOL          fnd1st(struct ffblk *fbptr, const char *filspc, int attr);
GBOOL          fndnxt(struct ffblk *fbptr);
void           fixpth(char *path);
unsigned short today(void);
unsigned short now(void);
const char    *ncdate(unsigned short date);
const char    *nctime(unsigned short time);

#ifdef __cplusplus
}
#endif

#endif /* WGSERVER_H */
