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
WGSERVER_DATA int            clingo;
WGSERVER_DATA char         **languages;
WGSERVER_DATA char          *prfbuf;
WGSERVER_DATA char          *prfptr;
WGSERVER_DATA struct usracc *usaptr;
WGSERVER_DATA struct usracc *othuap;
WGSERVER_DATA char           acctmp[];
WGSERVER_DATA DFAFILE       *accbb;
WGSERVER_DATA struct sysvbl  sv;
WGSERVER_DATA int            nterms;
WGSERVER_DATA int            usrnum;
WGSERVER_DATA int            othusn;
WGSERVER_DATA void          *usrptr;
WGSERVER_DATA void          *othusp;
WGSERVER_DATA int           *channel;
WGSERVER_DATA char           input[];
WGSERVER_DATA char          *margv[];
WGSERVER_DATA char          *nxtcmd;
WGSERVER_DATA int            margc;
WGSERVER_DATA struct module **module;
WGSERVER_DATA void         (*emlsdrou)(void);
WGSERVER_DATA void         (*syscyc)(void);
WGSERVER_DATA int            inplen;
WGSERVER_DATA int            vdasiz;
WGSERVER_DATA void          *vdaptr;
WGSERVER_DATA unsigned char *vdatmp;
WGSERVER_DATA DFAFILE       *genbb;
WGSERVER_DATA void          *ftfpsp;
WGSERVER_DATA void          *ftfscb;
WGSERVER_DATA char           tshmsg[];
WGSERVER_DATA void         **ftgptr;
WGSERVER_DATA void          *ftgusr;
WGSERVER_DATA void          *ftuptr;
WGSERVER_DATA void          *fsdscb;
WGSERVER_DATA char           fsdemg[];
WGSERVER_DATA void          *fldptr;
WGSERVER_DATA void          *fsdusr;
WGSERVER_DATA int            rtextFDA[];
WGSERVER_DATA void          *mrqptr;
WGSERVER_DATA char          *rsptmp;
WGSERVER_DATA char          *namtmp;
WGSERVER_DATA int            filinfFDA[];
WGSERVER_DATA int            numfils;
WGSERVER_DATA int            numbytp;
WGSERVER_DATA char        ***autscns;
WGSERVER_DATA int            status;
WGSERVER_DATA int            outbsz;
WGSERVER_DATA int            actdet;
WGSERVER_DATA int            maxtags;
WGSERVER_DATA int            alwait;
WGSERVER_DATA char           pmcare;
WGSERVER_DATA char           pmvalu;
WGSERVER_DATA int            hdlpmu;
WGSERVER_DATA void          *ftfbuf;
WGSERVER_DATA int            filheadFDA[];
WGSERVER_DATA int            dirheadFDA[];
WGSERVER_DATA int            endcdrFDA[];
WGSERVER_DATA int            archeadFDA[];
WGSERVER_DATA int            iceheadFDA[];
WGSERVER_DATA int            zooheadFDA[];
WGSERVER_DATA void          *rqdptr;

/* Imported functions (all via THUNKS, no dllimport) */
char *strrpl(char *str, char och, char nch);
long clfit(long size, unsigned short clsize);
GBOOL fnd1st(struct ffblk *fbptr, const char *filspc, int attr);
GBOOL fndnxt(struct ffblk *fbptr);
char *itemidxd(const char *ctlstg, int index, const char *delim);
GBOOL isdir(const char *dname);
GBOOL fndfile(char *dst, const char *spc, int attr);
int gdedcrd(const char *uid, long amt, GBOOL real, GBOOL asmuch);
int gtstcrd(const char *uid, long amt, GBOOL real);
GBOOL uidxst(const char *uid);
char *getShortName(char *dst, const char *src, int len);
char *makePath(char *dst, const char *dir, const char *fn, int sz);
char *normspec(char *dest, const char *src);
void gmkdir(const char *path);
char *fnmcse(char *fname);
GBOOL rsvnam(const char *name);
unsigned short today(void);
unsigned short now(void);
const char *nctime(unsigned short time);
GBOOL dfaQueryNP(unsigned short qryopt);
void dfaGetLock(void *recptr, const void *key, short keynum, unsigned short getopt, unsigned short loktyp);
unsigned short dfaLastLen(void);
void dateDecode(unsigned short dt, int *yr, int *mo, int *dy);
void dfaGetAbsLock(void *recptr, long abspos, short keynum, unsigned short loktyp);
unsigned short dcdate(const char *s);
GBOOL dfaStepLock(void *recptr, unsigned short stpopt, unsigned short loktyp);
unsigned short dctime(const char *s);
unsigned short cofdat(unsigned short date);
unsigned short datofc(unsigned short count);
GBOOL validDate(int yr, int mo, int dy);
HMCVFILE opnmsg(const char *mcvfil);
void clsmsg(HMCVFILE mbptr);
void setmbk(HMCVFILE mb);
GBOOL dfaVirgin(const char *src, const char *dst);
void rstmbk(void);
long lngopt(int msgnum, long floor, long ceiling);
int numopt(int msgnum, int floor, int ceiling);
GBOOL ynopt(int msgnum);
void *alcrsz(void *mptr, unsigned int oldsize, unsigned int newsize);
int chropt(int msgnum);
char *stgopt(int msgnum);
int gnumdb(char *mdfnam);
char *pthopt(int msgnum);
int tokopt(int msgnum, ...);
DFAFILE *dfaOpen(const char *filnam, unsigned short maxlen, const char *owner);
void dfaCreateSpec(const char *fileName, GBOOL overwrite, size_t recordLength,
                   size_t pageSize, int flags, int nPreAllocate, int nKeys,
                   struct dfaKeySpec *keys, const char *altFile);
void dfaSetBlk(struct dfablk *bbptr);
void memcata(void);
void dfaRstBlk(void);
GBOOL dfaAcqLock(void *recptr, const void *key, int keynum, unsigned short obtopt, int loktyp);
void dfaUpdateV(void *recptr, unsigned short length);
unsigned long binFindNear(int *lastComp, const void *target, const void *array,
                          unsigned long numElems, binSearchComp compFunc);
void dfaInsert(void *recptr);
void dfaInsertV(void *recptr, unsigned short length);
void dfaDelete(void);
void hook_cleanup(void (*mcurou)(void));
void hook_createacct(CREATEACCOUNT *crarou);
void hook_delacct(void (*dlarou)(char *userid));
void hook_finalshutdown(void (*ffinrou)(void));
int onsys(const char *uid);
GBOOL absdtdy(void);
void dfaClose(struct dfablk *dfap);
void shwusr(struct usracc *usaptr);
unsigned long dfaCountRec(void);
void rtkick(int delay, void (*dstrou)(void));
void *alcmem(unsigned int size);
void *alcblok(unsigned short qty, unsigned short size);
GBOOL isvalfc(char c);
void *ptrblok(void *bigptr, unsigned short idx);
void *alczer(unsigned int nbytes);
void catastro(const char *string, ...);
GBOOL isfiln(int c, const char *extra);
GBOOL isuidc(int c);
char *l2as(long longin);
char *stlcat(char *dst, const char *src, unsigned int num);
unsigned long crc32(const char *stg, unsigned int nbytes);
int newarr(int incsiz, unsigned int elemsiz);
void *add2arr(int arrhdl, void *newelem);
int ninarr(int arrhdl);
void *arrelem(int arrhdl, int index);
GBOOL sameas(const char *stg1, const char *stg2);
GBOOL sameto(const char *shorts, const char *longs);
GBOOL samein(const char *s1, const char *s2);
GBOOL samend(const char *longs, const char *ends);
char *spr(const char *ctlstg, ...);
char *stzcpy(char *dst, const char *src, unsigned int num);
char *stzcat(char *dst, const char *src, unsigned int num);
char *stlcpy(char *dst, const char *src, unsigned int num);
char *skpwht(const char *cp);
void rmvwht(char *s);
char *getasc(int msgnum);
void outprf(int usrno);
void prf(const char *fmt, ...);
void prfmsg(int msgnum, ...);
FILE *gcfsopen(const char *filename, const char *mode, unsigned short shflag);
void clrprf(void);
void clrmlt(void);
void prfmlt(int msgnum, ...);
void mfytask(int taskid, void (*tskaddr)(int taskid));
char *gmdnam(const char *mdf);
const char *prnday(unsigned short date, int size);
const char *prndat(int mode, unsigned short date, char sep);
const char *prntim(int mode, unsigned short time);
const char *ncedatl(unsigned short date);
void *newpool(int size, int nblks, int nchunks);
int rsvarea(void *pool);
void *areaptr(void *pool, int handle);
void register_pseudok(const char *name, GBOOL (*fn)(int, const char *));
int uhskey(const struct usracc *uap, const char *key);
int haskey(const char *key);
struct usracc *uacoff(int unum);
void *fndcls(const char *cls);
int tstcrd(long amt);
int register_module(struct module *mod);
void dclvda(int size);
void *vdaoff(int usrnum);
void powprf(void);
int onsysn(const char *uid, GBOOL invis);
void parsin(void);
void echonu(int usrno);
int injoth(void);
void curusr(int usrno);
char *getMsgBlk(int msgnum);
void bgncnc(void);
int endcnc(void);
char cncchr(void);
char *cncall(void);
char morcnc(void);
void shocst(const char *brief, const char *detail, ...);
int ftgnew(void);
void ftgsbm(const char *prot);
void setftu(void);
void fsddsp(const char *s);
int vfyadn(int fld, char *buf);
char *fsdfxt(int fld, char *buf, int len);
void tpwipe(char *buf, int a, int b, int c);
int fsdroom(int msgnum, const char *fields, int extra);
void fsdapr(void *ptr, int sz, void *tmp);
void fsdbkg(const char *s);
void fsdego(int (*vfy)(int fld, char *buf), void (*save)(int flag));
void fsdrhd(const char *s);
char *fileparts(short filpart, const char *fullname, char *dstbuf, short dstsiz);
GBOOL setFileTm(const char *fname, unsigned short dtim, unsigned short ddat);
GBOOL isfile(const char *fname);
short validDateDOS(unsigned short dt);
GBOOL dfaQuery(const void *key, short keynum, unsigned short qryopt);
GBOOL dfaAcqNPLock(void *recptr, short keynum, unsigned short qryopt, unsigned short loktyp);
long dfaAbs(void);
GBOOL dfaAcqAbsLock(void *recptr, long abspos, short keynum, unsigned short loktyp);
unsigned short v2ddat(double val);
unsigned short v2dtim(double val);
double d2vdat(unsigned short date, unsigned short time);
char *firstwd(char *s);
char *nextwd(void);
char *lastwd(char *s);
char *skpwrd(const char *s);
char *depad(char *s);
char *stpans(char *str);
char *itemidx(const char *s, int idx);
long hdedcrd(const char *uid, long crd, GBOOL a, GBOOL b);
int crdusr(char *keyuid, const char *tckstg, GBOOL real, GBOOL affall);
void hook_connect(void (*fn)(void));
void hook_disconnect(void (*fn)(void));
void hook_announce(void (*fn)(void));
void addannom(char *buf, const char *mod, const char *msg);
void addanno(const char *s);
void *usroff(int usrno);
short samepatu(const char *pat, const char *s, GBOOL flag);
void register_dpkfda(const char *mod, const char *name, void *fda);
void register_agent(void *agent_blk);
short forreal(void);
void ok2write(const char *path);
short qroom(int usr, int chan);
void *dclmrq(int size);
void cycleme(void (*fn)(void));
void rsp2read(const char *nam, unsigned short len, void *buf, void *fda);
void rsp2write(GBOOL ok, unsigned short len, const char *s, void *fda);
void senddpk(int usr, const char *mod, int chan, char *hdr, unsigned short len, char *data, int flags);
short stdchk(const char *key);
void rejectreq(void);
void r2wprf(GBOOL flag);
char *cnvs2d(char *buf);
short cnvd2s(const char *s, char *buf);
char *stp4cs(char *s);
void cntdir(const char *pattern);
unsigned int clsize(const char *path);
GBOOL setFileGMT(const char *path, unsigned long t);
unsigned long getFileGMT(const char *path);
long dskfre(const char *path);
const char *ncdate(unsigned short date);
const char *ncdatel(unsigned short date);
char *rawmsg(int msgnum);
void dfaUpdate(void *recptr);
GBOOL strsrep(char *stg, char *from, char *to);
char lingyn(char c);
int initask(void (*tskaddr)(int taskid));
int profan(const char *s);
char *keynam(const char *k);
void condex(void);
void injacr(void);
void byenow(int usrno);
void rstrxf(void);
void dfsthn(void);
char *xlttxv(char *s, int len);
void untag(int idx);
char *prnDate(int yr, int mo, int dy, char *buf, int siz, int mode, char sep);
char *unpad(char *cp);
void galfree(void *block);
void register_textvar(const char *name, const char *(*fn)(void));
long lincst(int unum);
char cncyesno(void);
char *cncwrd(void);
int ftgdn1(char *prot, void (*cb)(void));
void ftgdnl(char *prot, void (*cb)(void));
int valdpc(const char *s);
void fileup(const char *fname, const char *proto, int (*cb)(int));
void listing(const char *path, void (*cb)(void));
void cvtData(const void *src, void *dst, int len, void *fda, int a, int b, int c);
void *galmalloc(unsigned int size);
unsigned char zafilid(const unsigned char *buf);

#ifdef __cplusplus
}
#endif

#endif /* WGSERVER_H */
