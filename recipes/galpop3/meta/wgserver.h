/*
 * wgserver.h -- WGSERVER.EXE imports, constants, and structs for galpop3.dll.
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

#define SEGMAX 24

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
    unsigned long unused1[3]; /* 0x04..0x0F */
    int           subst;      /* 0x10 */
    unsigned long unused2;    /* 0x14 */
    int           modno;      /* 0x18 */
    int           state;      /* 0x1C */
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

#ifndef WGSERVER_DATA
#define WGSERVER_DATA extern __declspec(dllimport)
#endif

/* Imported [DATA] variables */
WGSERVER_DATA char          *prfbuf;
WGSERVER_DATA struct usracc *othuap;
WGSERVER_DATA DFAFILE       *accbb;
WGSERVER_DATA int            usrnum;
WGSERVER_DATA struct user   *usrptr;
WGSERVER_DATA int            status;
WGSERVER_DATA int            vdasiz;
WGSERVER_DATA void          *vdaptr;
WGSERVER_DATA char          *vdatmp;
WGSERVER_DATA int            outbsz;
WGSERVER_DATA int            mxmssz;
WGSERVER_DATA struct usracc *usaptr;
WGSERVER_DATA int            kilipg;
WGSERVER_DATA int            errcod;

/* Imported functions (all via THUNKS, no __declspec(dllimport)) */
char *fileparts(short filpart, const char *fullname, char *dstbuf, short dstsiz);
long dskfre(const char *path);
GBOOL fnd1st(struct ffblk *fbptr, const char *filspc, int attr);
GBOOL fndnxt(struct ffblk *fbptr);
void fixpth(char *path);
unsigned short today(void);
unsigned short now(void);
HMCVFILE opnmsg(const char *mcvfil);
void clsmsg(HMCVFILE mbptr);
void setmbk(HMCVFILE mb);
void rstmbk(void);
int numopt(int msgnum, int floor, int ceiling);
GBOOL ynopt(int msgnum);
char *stgopt(int msgnum);
void dfaSetBlk(struct dfablk *bbptr);
void dfaRstBlk(void);
GBOOL dfaAcqLock(void *recptr, const void *key, short keynum,
                 unsigned short obtopt, unsigned short loktyp);
char *cfgGetStr(const char *sect, int dummy, const char *dflt, char *dst,
                unsigned int dstsiz, const char *src);
void *alczer(unsigned int nbytes);
char *l2as(long longin);
GBOOL sameas(const char *stg1, const char *stg2);
GBOOL sameto(const char *shorts, const char *longs);
char *spr(const char *ctlstg, ...);
char *stzcpy(char *dst, const char *src, unsigned int num);
char *stlcpy(char *dst, const char *src, unsigned int num);
char *stlcat(char *dst, const char *src, unsigned int num);
char *getasc(int msgnum);
char *unpad(char *cp);
char *stpans(char *str);
char *strstp(char *str, char c);
char *strrpl(char *str, char och, char nch);
int memstp(char *buf, int len, int c);
void outprf(int unum);
void prf(const char *ctlstg, ...);
void prfmsg(int msgnum, ...);
void clrprf(void);
const char *gmdnam(const char *mdfnam);
char *skptwht(const char *cp);
char *strmove(void *dst, const void *src);
int uhskey(const void *uap, const char *key);
int ndedcrd(const char *uid, long amt, GBOOL real, GBOOL asmuch);
int ntstcrd(const char *uid, long amt, GBOOL real);
int register_module(struct module *modp);
void dclvda(unsigned int nbytes);
int onsysn(const char *uid, GBOOL invis);
void rstchn(void);
int numcdi(const char *type);
int numonl(int modno);
void stansi(void);
char *getMsgBlk(int msgnum);
char *xlttxv(const char *msg, int maxlen);
void shocst(const char *brief, const char *detail, ...);
void shochl(const char *text, int line, int col);
const char *ncdate(unsigned short date);
const char *nctime(unsigned short time);

#ifdef __cplusplus
}
#endif

#endif /* WGSERVER_H */
