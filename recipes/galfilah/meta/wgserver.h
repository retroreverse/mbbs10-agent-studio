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
    char           ff_name[256];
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
extern struct usracc * __import usaptr;
extern struct usracc * __import othuap;
extern DFAFILE * __import accbb;
extern void * __import acctmp;
WGSERVER_DATA int            usrnum;
WGSERVER_DATA int            othusn;
WGSERVER_DATA int            nterms;
WGSERVER_DATA int            clingo;
extern char * __import prfbuf;
extern char * __import prfptr;
extern char * __import nxtcmd;
extern void * __import usrptr;
extern void * __import othusp;
extern int * __import channel;
extern char * __import tshmsg;
extern void * __import ftuptr;
extern DFAFILE * __import genbb;
WGSERVER_DATA int            maxtags;
WGSERVER_DATA char           input[];
extern struct module ** __import module;
WGSERVER_DATA void         (*emlsdrou)(void);
WGSERVER_DATA void         (*syscyc)(void);
WGSERVER_DATA struct sysvbl  sv;
extern char ** __import languages;
WGSERVER_DATA char *margv[];
WGSERVER_DATA int            margc;
WGSERVER_DATA int            inplen;
extern char *** __import autscns;
extern char * __import rsptmp;
extern unsigned char * __import vdatmp;
WGSERVER_DATA int            vdasiz;
extern void * __import vdaptr;
extern void * __import archeadFDA;
extern void * __import iceheadFDA;
extern void * __import zooheadFDA;
extern void * __import filheadFDA;
extern void * __import dirheadFDA;
extern void * __import endcdrFDA;
WGSERVER_DATA int            status;
WGSERVER_DATA int            outbsz;
WGSERVER_DATA int            actdet;
extern void ** __import ftgptr;
extern void * __import ftgusr;
extern void * __import rqdptr;
extern void * __import filinfFDA;
WGSERVER_DATA int            numfils;
WGSERVER_DATA int            numbytp;
extern void * __import fsdscb;
extern void * __import fsdemg;
extern void * __import fldptr;
extern void * __import fsdusr;
WGSERVER_DATA char rtextFDA[];
extern void * __import mrqptr;
extern char * __import namtmp;
WGSERVER_DATA int            alwait;
WGSERVER_DATA int            pmcare;
WGSERVER_DATA int            pmvalu;
WGSERVER_DATA int            hdlpmu;
extern void * __import ftfbuf;
extern void * __import ftfpsp;
extern void * __import ftfscb;

/* Imported functions (all via THUNKS, no dllimport) */
char *strrpl(char *str, char och, char nch);
char *strmove(char *dst, const char *src);
void galfree(void *block);
void prfmsg(int msgnum, ...);
void clrprf(void);
char *itemidxd(const char *ctlstg, int index, const char *delim);
int itemcntd(const char *ctlstg, const char *delim);
int xfrfil(FILE *src, FILE *dst, int n);
short isvalfn(const char *fn);
int hexdig(int c);
char *uidCaps(const char *uid);
short validig(char c);
short alldgs(const char *s);
char *mkdosn(const char *s);
int uhskey(const void *uap, const char *key);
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
void dfaUpdate(void *recptr);
void dfaInsert(void *recptr);
void dfaInsertV(void *recptr, unsigned short length);
unsigned int clsize(const char *path);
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
void dfaRstBlk(void);
void dfaSetBlk(struct dfablk *bbptr);
char *stgopt(int msgnum);
GBOOL ynopt(int msgnum);
char *unpad(char *cp);
char *skpwht(const char *cp);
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
const char *ncdate(unsigned short date);
const char *ncdatel(unsigned short date);
const char *nctime(unsigned short time);
void rstrxf(void);
GBOOL fndfile(char *dst, const char *spc, int attr);
void setftu(void);
int profan(const char *s);
void rmvwht(char *s);
GBOOL isfiln(char c, const char *extra);
GBOOL samein(const char *s1, const char *s2);
void register_textvar(const char *name, const char *(*fn)(void));
void register_pseudok(const char *name, int (*fn)(int, const char *));
unsigned short now(void);
unsigned short today(void);
WGSERVER_DATA char strDays[][10];
WGSERVER_DATA char strMonths[][10];
int dayFromDate(int year, int month, int day);
void addDaysToDate(int count, int *year, int *month, int *day);
char *gmktemp(char *path);
char *ncedat(unsigned short date);
char *commas(const char *value);
char *fnmcse(char *fname);
char *normspec(char *dest, const char *src);
void curusr(int usrno);
void *usroff(int usrno);
long clfit(long size, unsigned short clsize);
long dskfre(const char *path);
void prf(const char *fmt, ...);
void outprf(int usrno);
char *prnDate(int yr, int mo, int dy, char *buf, int siz, int mode, char sep);
GBOOL validDate(int yr, int mo, int dy);
void dateDecode(const char *s, int *yr, int *mo, int *dy);
unsigned short dcdate(const char *s);
void gmkdir(const char *path);
void *newpool(int size, int nblks, int nchunks);
int rsvarea(void *pool);
void *areaptr(void *pool, int handle);
int register_module(struct module *mod);
int fsdroom(int msgnum, const char *fields, int extra);
void fsdapr(void *ptr, int sz, void *tmp);
void fsdbkg(const char *s);
void fsdego(int (*vfy)(int fld, char *buf), void (*save)(int flag));
void fsdrhd(const char *s);
void fsdfxt(int fld, char *buf, int len);
void fsddsp(const char *s);
void tpwipe(char *buf, int a, int b, int c);
int vfyadn(int fld, char *buf);
char *getasc(int msgnum);
void powprf(void);
unsigned short dctime(const char *s);
int ftgnew(void);
void ftgsbm(const char *prot);
void echonu(int usrno);
int parsin(void);
unsigned char zafilid(const unsigned char *buf);
void cvtData(const void *src, void *dst, int len, void *fda, int a, int b, int c);
double d2vdat(unsigned short d1, unsigned short d2, unsigned short d3, int a, char *buf, int b);
char *pthopt(int msgnum);
int lincst(int msgnum);
int cncyesno(void);
char *cncwrd(void);
int ftgdn1(char *prot, void (*cb)(void));
int ftgdnl(char *prot, void (*cb)(void));
int valdpc(const char *s);
void fileup(const char *fname, const char *proto, int (*cb)(int));
void listing(const char *path, void (*cb)(void));
void untag(int idx);
int keynam(const char *k);
int condex(void);
void injacr(void);
void byenow(int usrno);
void dfsthn(void);
void xlttxv(char *s, int len);
int lingyn(int msgnum);
char chropt(int msgnum);
void register_agent(void *agent_blk);
void hook_connect(void (*fn)(void));
void hook_disconnect(void (*fn)(void));
void hook_announce(void (*fn)(void));
void *dclmrq(int size);
void register_dpkfda(const char *mod, const char *name, void *fda);
void gmdnam(const char *mdf);
char *getShortName(char *dst, const char *src, int len);
void bgncnc(void);
char cncchr(void);
char morcnc(void);
char *cncall(void);
int endcnc(void);
char *makePath(char *dst, const char *dir, const char *fn, int sz);
void clrmlt(void);
int dclvda(int size);
void *vdaoff(int usrnum);
void *fndcls(const char *cls);
char *cnvs2d(char *buf);
short stdchk(const char *s, const char *mod);
short samepatu(const char *pat, const char *s, int flag);
void r2wprf(int flag);
void rsp2write(int a, int b, const char *s, int c);
void rsp2read(const char *nam, int len, void *buf, void *fda);
short qroom(int usr, int chan);
short cnvd2s(const char *s, char *buf);
void senddpk(int usr, const char *mod, int chan, char *hdr, int len, char *data, int flags);
void rejectreq(void);
void cycleme(void (*fn)(void));
char *firstwd(char *s);
char *nextwd(void);
char *lastwd(char *s);
char *skpwrd(const char *s);
char *stp4cs(char *s);
char *depad(char *s);
void addanno(const char *s);
void addannom(char *buf, const char *mod, const char *msg);
int hdedcrd(const char *uid, int crd, int a, int b);
short forreal(void);
void ok2write(const char *path);
short validDateDOS(unsigned short dt);
unsigned short v2ddat(double val);
unsigned short v2dtim(double val);
char *itemidx(const char *s, int idx);
GBOOL dfaAcqNPLock(void *recptr, short keynum, unsigned short qryopt, unsigned short loktyp);
unsigned long getFileGMT(const char *path);
void setFileGMT(const char *path, unsigned long t);
void cntdir(const char *pattern);

#ifdef __cplusplus
}
#endif

#endif /* WGSERVER_H */
