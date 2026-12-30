/*
 * wgserver.h -- WGSERVER.EXE imports, constants, and structs for galme.dll.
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

/* gcfsopen sharing flags */
#define GSH_COMPAT  0x00
#define GSH_DENYRW  0x10
#define GSH_DENYWR  0x20
#define GSH_DENYRD  0x30
#define GSH_DENYNO  0x40

/* fileparts() selectors */
#define GCPART_PATH 0
#define GCPART_FNAM 1
#define GCPART_FILE 2
#define GCPART_EXTN 3
#define GCPART_DRVS 4

/* usracc flags bits */
#define HASMST      1
#define UNDAXS      2
#define SUSPEN      4
#define DELTAG      8
#define GOINVB      16

/* user runtime flags bits */
#define NOINJO      0x00000001L
#define INJOIP      0x00000002L
#define BYEBYE      0x00000004L
#define ACTIVE      0x00000020L
#define MASTER      0x00000040L
#define INVISB      0x00004000L

/* DNTAPI prndat / prntim modes */
#define DAT_STD     0
#define TIM_STD     0

/* DFA constants */
#define SEGMAX      24

#define DFACF_VARIABLE   1
#define DFACF_BLANKTRUNC 2
#define DFACF_COMPRESS   8
#define DFACF_KEYONLY    16
#define DFACF_FREESPACE1 64
#define DFACF_FREESPACE2 128

#define DFAST_STRING     0
#define DFAST_INTEGER    1
#define DFAST_FLOAT      2
#define DFAST_DATE       3
#define DFAST_TIME       4
#define DFAST_DECIMAL    5
#define DFAST_MONEY      6
#define DFAST_LOGICAL    7
#define DFAST_NUMERIC    8
#define DFAST_BFLOAT     9
#define DFAST_LSTRING    10
#define DFAST_ZSTRING    11
#define DFAST_BINARY     14
#define DFAST_AUTOINC    15

#define DFASF_ALTCOLLATE 32
#define DFASF_DESCENDING 64

#define DFAKF_DUPLICATE  1
#define DFAKF_MODIFYABLE 2
#define DFAKF_MANUAL     8
#define DFAKF_NULL       512

struct ffblk {
    long           ff_reserved;
    long           ff_fsize;
    unsigned long  ff_attrib;
    unsigned short ff_ftime;
    unsigned short ff_fdate;
    char           ff_name[260];
};

struct clstab;
struct flddef;

struct dfablk {
    long           posblk[128 / 4];
    char          *filnam;
    unsigned short reclen;
    char          *key;
    char          *data;
    short          lastkn;
    unsigned short keylns[SEGMAX];
    struct flddef *flddefList[SEGMAX];
    unsigned short unpackKeySiz[SEGMAX];
};
#define DFAFILE struct dfablk

struct dfaSegSpec {
    size_t position;
    size_t length;
    int    type;
    int    flags;
    char   nullChar;
};

struct dfaKeySpec {
    int                flags;
    int                nSegments;
    struct dfaSegSpec *segs;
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
    long           flags;       /* 000 */
    char           rsv004[12];  /* 004 */
    int            state;       /* 010 */
    char           rsv014[4];   /* 014 */
    int            substt;      /* 018 */
    int            auxstt;      /* 01C */
    char           rsv020[8];   /* 020 */
    long           timeon;      /* 028 */
    char           rsv02C[164]; /* 02C */
    long           flags2;      /* 0D0 */
    char           rsv0D4[44];  /* 0D4 */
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

struct agent {
    char  name[12];
    void  (*reqrou)(int len, char *data);
    void  (*rsp2rou)(char *data, short len, long flags);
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

typedef void CREATEACCOUNT(const struct usracc *pAcct);
typedef int (*binSearchComp)(const void *target, const void *array, unsigned long index);

/* DFA helper macros */
#define dfaGetAbs(r, p, k)   dfaGetAbsLock((r), (p), (k), 0)
#define dfaAcqAbs(r, p, k)   dfaAcqAbsLock((r), (p), (k), 0)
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

#define dfaStepLO(recp)      dfaStepLock((recp), 33, 0)
#define dfaStepNX(recp)      dfaStepLock((recp), 24, 0)
#define dfaStepPR(recp)      dfaStepLock((recp), 35, 0)
#define dfaStepHI(recp)      dfaStepLock((recp), 34, 0)

#ifndef WGSERVER_DATA
#define WGSERVER_DATA extern __declspec(dllimport)
#endif

/* Imported [DATA] variables */
extern struct usracc *__import usaptr;
extern struct usracc *__import othuap;
struct recentCaller {
    unsigned short login, logout;
    char userid[30];
};
extern struct recentCaller *__import recents;
WGSERVER_DATA int nreccl;
WGSERVER_DATA int sysrec;
WGSERVER_DATA int kilipg;
WGSERVER_DATA long mmucrr;
struct teleLanguage {
    char reserved[123];
    char yes[13];
    char no[13];
};
extern struct teleLanguage **__import languages;
char *depad(char *s);
extern DFAFILE       *__import accbb;
extern int            __import usrnum;
extern int            __import nterms;
extern int            __import clingo;
extern char          *__import prfbuf;
extern struct module **__import module;
WGSERVER_DATA void         (*emlsdrou)(void);
WGSERVER_DATA void         (*syscyc)(void);
extern struct sysvbl  __import sv;
extern int            __import margc;
WGSERVER_DATA char *margv[];
extern int            __import shortm;
extern int            __import status;
WGSERVER_DATA void         (*setpfn)(const char *);
WGSERVER_DATA char *margn[];
extern char          *__import namtmp;
extern char          *__import rsptmp;
WGSERVER_DATA char rtextFDA[];
extern unsigned char  __import eurmsk;
WGSERVER_DATA void         (*tlcInvisRou)(int unum);
extern int           *__import channel;
extern int            __import outbsz;
WGSERVER_DATA char input[];
extern int            __import pfnlvl;
extern struct user   *__import usrptr;
extern HMCVFILE       __import mjrmb;
extern int            __import othusn;
extern struct user   *__import othusp;
WGSERVER_DATA struct {
    int rsv00[50];
    int bkgMsg;
    int bkgType;
} *fsdusr;
WGSERVER_DATA struct {
    struct {
        char *flds[1];
    } *scr;
} *fsdscb;
extern char          *__import vdatmp;
WGSERVER_DATA long         (*parsePageCmdRou)(void *, const char *);
WGSERVER_DATA void         (*hdlPageCmdRou)(long, const char *);
WGSERVER_DATA int          (*pagesetUid)(const char *);
WGSERVER_DATA short        (*pageIgnoredRou)(const char *, const char *);
WGSERVER_DATA void         (*tjoinrou)(unsigned short forum);

/* Imported functions (all via THUNKS, no dllimport) */
char *strrpl(char *str, char och, char nch);
void galfree(void *block);
void prfmsg(int msgnum, ...);
void prf(const char *fmt, ...);
void clrprf(void);
char *itemidxd(const char *ctlstg, int index, const char *delim);
char *itemidx(char *ctlstg, int index);
int itemcntd(const char *ctlstg, const char *delim);
char *skpwrd(const char *cp);
void r2wprf(int ok);
void rsp2read(int ok, unsigned short type, const char *data, int flags);
int dedcrd(long amt, GBOOL real);
int uhskey(const struct usracc *uap, const char *key);
int haskey(const char *key);
int gdedcrd(const char *uid, long amt, GBOOL real, GBOOL asmuch);
int gtstcrd(const char *uid, long amt, GBOOL real);
GBOOL uidxst(const char *uid);
int onsysn(const char *uid, GBOOL invis);
char *getMsgBlk(int msgnum);
void shocst(const char *brief, const char *detail, ...);
GBOOL fnd1st(struct ffblk *fbptr, const char *filspc, int attr);
GBOOL fndnxt(struct ffblk *fbptr);
unsigned short cofdat(unsigned short date);
unsigned short datofc(unsigned short count);
DFAFILE *dfaOpen(const char *filnam, unsigned short maxlen, const char *owner);
GBOOL dfaQuery(const void *key, short keynum, unsigned short qryopt);
GBOOL dfaQueryNP(unsigned short qryopt);
void dfaGetLock(void *recptr, const void *key, short keynum, unsigned short getopt, unsigned short loktyp);
unsigned short dfaLastLen(void);
long dfaAbs(void);
void dfaGetAbsLock(void *recptr, long abspos, short keynum, unsigned short loktyp);
GBOOL dfaAcqAbsLock(void *recptr, long abspos, short keynum, unsigned short loktyp);
GBOOL dfaStepLock(void *recptr, unsigned short stpopt, unsigned short loktyp);
void dfaInsertV(void *recptr, unsigned short length);
void dfaDelete(void);
void dfaClose(struct dfablk *dfap);
unsigned long dfaCountRec(void);
GBOOL dfaVirgin(const char *src, const char *dst);
void *alcmem(unsigned int size);
void *alcblok(unsigned short qty, unsigned short size);
void *ptrblok(void *bigptr, unsigned short idx);
void *alczer(unsigned int nbytes);
void *alcrsz(void *mptr, unsigned int oldsize, unsigned int newsize);
char *stzcpy(char *dst, const char *src, unsigned int num);
void *galmalloc(unsigned int size);
int gnumdb(char *mdfnam);
void dfaUpdateV(void *recptr, unsigned short length);
GBOOL setFileTm(const char *fname, unsigned short dtim, unsigned short ddat);
char *stpans(char *str);
void dfaCreateSpec(const char *fileName, GBOOL overwrite, size_t recordLength,
                   size_t pageSize, int flags, int nPreAllocate, int nKeys,
                   struct dfaKeySpec *keys, const char *altFile);
void rtkick(int delay, void (*dstrou)(void));
void memcata(void);
void prfmlt(int msgnum, ...);
int initask(void (*tskaddr)(int taskid));
void mfytask(int taskid, void (*tskaddr)(int taskid));
unsigned long binFindNear(int *lastComp, const void *target, const void *array,
                          unsigned long numElems, binSearchComp compFunc);
struct usracc *uacoff(int unum);
int tstcrd(long amt);
int crdusr(char *keyuid, const char *tckstg, GBOOL real, GBOOL affall);
void hook_cleanup(void (*mcurou)(void));
void hook_createacct(CREATEACCOUNT *crarou);
void hook_delacct(void (*dlarou)(char *userid));
void hook_finalshutdown(void (*ffinrou)(void));
int onsys(const char *uid);
GBOOL absdtdy(void);
int injoth(void);
void shwusr(struct usracc *usaptr);
char *fileparts(short filpart, const char *fullname, char *dstbuf, short dstsiz);
GBOOL isdir(const char *dname);
GBOOL isfile(const char *fname);
GBOOL rsvnam(const char *name);
GBOOL isvalfc(char c);
HMCVFILE opnmsg(const char *mcvfil);
void clsmsg(HMCVFILE mbptr);
long lngopt(int msgnum, long floor, long ceiling);
int tokopt(int msgnum, ...);
GBOOL isuidc(int c);
char *stzcat(char *dst, const char *src, unsigned int num);
char *stlcat(char *dst, const char *src, unsigned int num);
unsigned long crc32(const char *stg, unsigned int nbytes);
int newarr(int incsiz, unsigned int elemsiz);
void *add2arr(int arrhdl, void *newelem);
int ninarr(int arrhdl);
void *arrelem(int arrhdl, int index);
void dfaUpdate(void *recptr);
GBOOL dfaAcqLock(void *recptr, const void *key, short keynum, unsigned short obtopt, unsigned short loktyp);
GBOOL dfaAcqNPLock(void *recptr, short keynum, unsigned short obtopt, unsigned short loktyp);
void dfaRstBlk(void);
void dfaSetBlk(struct dfablk *bbptr);
char *stgopt(int msgnum);
GBOOL ynopt(int msgnum);
char *unpad(char *cp);
char *skpwht(const char *cp);
char *skptwht(char *cp);
short isvalfn(const char *name);
long pageUserMessage(void *user, const char *text);
GBOOL strsrep(char *stg, char *from, char *to);
char *stlcpy(char *dst, const char *src, unsigned int num);
char *spr(const char *ctlstg, ...);
GBOOL samend(const char *longs, const char *ends);
GBOOL sameto(const char *shorts, const char *longs);
GBOOL sameas(const char *stg1, const char *stg2);
char *l2as(long longin);
FILE *gcfsopen(const char *filename, const char *mode, unsigned short shflag);
void catastro(const char *string, ...);
int numopt(int msgnum, int floor, int ceiling);
void rstmbk(void);
void setmbk(HMCVFILE mb);
char *rawmsg(int msgnum);
const char *prnday(unsigned short date, int size);
const char *prndat(int mode, unsigned short date, char sep);
const char *prntim(int mode, unsigned short time);
const char *ncedatl(unsigned short date);
const char *nctime(unsigned short time);
unsigned short now(void);
unsigned short today(void);
char *fnmcse(char *fname);
char *normspec(char *dest, const char *src);
int globalcmd(int (*rou)(void));
void rstrin(void);
void outprf(int unum);
void clrmlt(void);
const char *ncdatel(unsigned short date);
void register_textvar(const char *name, const char *(*rou)(void));
void register_dpkfda(const char *app, const char *cmd, const char *sep);
void dfaInsert(void *recptr);
struct user *usroff(int unum);
GBOOL qroom(int chan, int nbytes);
short cnvd2s(const char *src, char *dst);
void senddpk(int chan, const char *app, int type, const char *uid, int len, const void *data, int flags);
void hook_startup(void (*rou)(void));
void hook_shutdown(void (*rou)(void));
char chropt(int msgnum);
void b2ccpy(char *dst, const char *src, int len);
void c2bcpy(char *dst, const char *src, int len);
void curusr(int unum);
void byenow(int msgnum);
void parsin(void);
int incusr(int unum, int a, int b);
int register_module(struct module *mod);
char *gmdnam(const char *mdf);
void injacr(void);
void condex(void);
void rstrxf(void);
void dfsthn(void);
int onbbs(const char *uid, int flag);
int hasmkey(int key);
void howbuy(void);
void bgncnc(void);
char cncchr(void);
void morcnc(void);
char *cncall(void);
int endcnc(void);
int cncint(void);
char cncyesno(void);
void register_agent(struct agent *ag);
GBOOL stdmchk(int msgno);
void rejectreq(void);
char *cnvs2d(char *str);
GBOOL samepatu(const char *pat, const char *str, int a);
void rsp2write(int flag, int handle, void *data, void *rtext);
void cycleme(void (*fn)(void));
char *pthopt(int msgno);
int gmkdir(const char *path);
char *makePath(char *dst, const char *dir, const char *file, int maxsiz);
void stp4cs(char *str);
void hook_disconnect(void (*rou)(void));
void hook_connect(void (*rou)(void));
char *alcdup(const char *s);
char hexdig(int v);
short validig(char c);
void pageLoadRecord(const char *uid, void *rec);
void pageSaveRecord(const char *uid, const void *rec);

WGSERVER_DATA int (*canPageHook)(const char *uid);
WGSERVER_DATA char *(*pageGetInfoHook)(const char *uid);
WGSERVER_DATA short (*pageOutputHook)(const char *uid);
WGSERVER_DATA int (*pageHowmnyHook)(const char *pfx, short exact, char *out);
WGSERVER_DATA int (*hdlusrson)(int unum, char *uid);

#ifdef __cplusplus
}
#endif

#endif /* WGSERVER_H */
