/*
 * wgserver.h -- WGSERVER.EXE imports, constants, and structs for galsmtp.dll.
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
#define INVISB      0x00004000L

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
    long          flags;      /* 0x00 */
    unsigned long unused[5];  /* 0x04..0x17 */
    int           modno;      /* 0x18 */
    int           state;      /* 0x1C */
};

struct module {
    char  descrp[MNMSIZ];
    GBOOL (*lonrou)(void);
    void  (*sttrou)(void);
    void  (*stsrou)(void);
    GBOOL (*injrou)(void);
    short (*lofrou)(void);
    void  (*huprou)(void);
    void  (*mcurou)(void);
    void  (*dlarou)(char *uid);
    void  (*finrou)(void);
};

typedef int (*binSearchComp)(const void *target, const void *array, unsigned long index);

#ifndef WGSERVER_DATA
#define WGSERVER_DATA extern __declspec(dllimport)
#endif

/* Imported [DATA] variables */
WGSERVER_DATA struct usracc *usaptr;
WGSERVER_DATA int            usrnum;
WGSERVER_DATA struct user   *usrptr;
WGSERVER_DATA int            status;
WGSERVER_DATA void          *vdaptr;
WGSERVER_DATA int            outbsz;
WGSERVER_DATA unsigned long  rsptim;
WGSERVER_DATA char          *vdatmp;
WGSERVER_DATA int            vdasiz;
WGSERVER_DATA int            nterms;
WGSERVER_DATA char          *prfptr;
WGSERVER_DATA char          *prfbuf;
WGSERVER_DATA unsigned int   mxmssz;

/* Imported functions (all via THUNKS, no dllimport) */
long lngopt(int msgnum, long floor, long ceiling);
GBOOL samend(const char *longs, const char *ends);
char *msgscan(const char *mcvfil, const char *key);
void *galmalloc(unsigned int size);
char *skptwht(const char *cp);
GBOOL fndfile(char *dst, const char *spec, int attr);
int strpln(const char *s);
int newarr(int incsiz, unsigned int elemsiz);
void *add2arr(int arrhdl, void *newelem);
int ninarr(int arrhdl);
void *arrelem(int arrhdl, int index);
unsigned long binFindNear(int *lastComp, const void *target, const void *array,
                          unsigned long numElems, binSearchComp compFunc);
void shocst(const char *brief, const char *detail, ...);
char *xlttxv(const char *msg, int maxlen);
char *getMsgBlk(int msgnum);
void dfsthn(void);
int injoth(void);
void stansi(void);
int numonl(int modno);
int numcdi(const char *type);
void rstchn(void);
int onsys(const char *uid);
GBOOL uidxst(const char *uid);
void dclvda(unsigned int nbytes);
int register_module(struct module *modp);
void hook_finalshutdown(void (*ffinrou)(void));
int nliniu(void);
int uhskey(const void *uap, const char *key);
char *strmove(void *dst, const void *src);
const char *gmdnam(const char *mdfnam);
void mfytask(int taskid, void (*tskaddr)(int taskid));
int initask(void (*tskaddr)(int taskid));
void prfmlt(int msgnum, ...);
void clrmlt(void);
void clrprf(void);
void prfmsg(int msgnum, ...);
void outprf(int unum);
GBOOL isfile(const char *fname);
int memstp(char *buf, int len, int c);
char *strrpl(char *str, char och, char nch);
char *strstp(char *str, char c);
char *stpcpy(char *dst, const char *src);
char *stpans(char *str);
char *unpad(char *cp);
char *depad(char *cp);
char *getasc(int msgnum);
char *stlcat(char *dst, const char *src, unsigned int num);
char *stlcpy(char *dst, const char *src, unsigned int num);
char *stzcpy(char *dst, const char *src, unsigned int num);
char *spr(const char *ctlstg, ...);
GBOOL sameto(const char *shorts, const char *longs);
GBOOL sameas(const char *stg1, const char *stg2);
void catastro(const char *string, ...);
void *alczer(unsigned int nbytes);
void *alcmem(unsigned int size);
void rtkick(int delay, void (*dstrou)(void));
void cfgSetStr(const char *sect, int dummy, const char *src, char *dst, unsigned int dstsiz);
char *stgopt(int msgnum);
GBOOL ynopt(int msgnum);
int numopt(int msgnum, int floor, int ceiling);
void rstmbk(void);
void setmbk(HMCVFILE mb);
void clsmsg(HMCVFILE mbptr);
char *rawmsg(int msgnum);
HMCVFILE opnmsg(const char *mcvfil);
const char *nctime(unsigned short time);
const char *ncdate(unsigned short date);
unsigned short daytoday(void);
unsigned short now(void);
char *fileparts(short filpart, const char *fullname, char *dstbuf, short dstsiz);
long dskfre(const char *path);
void galfree(void *block);
void shochl(const char *text, int line, int col);
GBOOL fnd1st(struct ffblk *fbptr, const char *filspc, int attr);
GBOOL fndnxt(struct ffblk *fbptr);
void fixpth(char *path);
char *fnmcse(char *fname);
GBOOL rsvnam(const char *name);
unsigned short today(void);

#ifdef __cplusplus
}
#endif

#endif /* WGSERVER_H */
