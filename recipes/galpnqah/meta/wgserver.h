/* wgserver.h - MajorBBS v10 core host (WGSERVER.EXE) imported API declarations. */
#ifndef WGSERVER_H
#define WGSERVER_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

#define UIDSIZ   30
#define PSWSIZ   10
#define NADSIZ   30
#define PHOSIZ   16
#define KEYSIZ   16
#define MNMSIZ   25
#define XRFSIZ   15
#define AXSSIZ   7
#define DATSIZ   9
#define AIDSIZ   9
#define SIDSIZ   5
#define SFXSIZ   40
#define LNGSIZ   16
#define LNGDSC   51
#define LNGEDT   41
#define LNGEXT   5
#define LNGYN    13
#define SEGMAX   8

typedef short GBOOL;
typedef void *HMCVFILE;

struct flddef {
    unsigned long  type;
    int            nelem;
    int            offset;
    struct flddef *substruct;
};

struct dfablk {
    long           posblk[32];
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

struct saunam {
    char sysid[SIDSIZ];
    char appid[AIDSIZ];
    char usrid[UIDSIZ];
    char flags;
    char suffix[SFXSIZ];
};

struct clstab {
    char           clname[KEYSIZ];
    char           nxtcls[4][KEYSIZ];
    short          limcal;
    short          limday;
    short          dftday;
    long           dbtlmt;
    unsigned short fgvday;
    short          idlday;
    short          flags;
    long           seconds;
    unsigned short users;
    struct clstab *next;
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
    unsigned char  ansifl;
    unsigned char  scnwid;
    unsigned char  scnbrk;
    unsigned char  scnfse;
    unsigned char  age;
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

struct uidxrf {
    char xrfstg[XRFSIZ + 1];
    char userid[UIDSIZ];
};

#ifndef WGSERVER_DATA
#define WGSERVER_DATA extern __declspec(dllimport)
#endif

extern DFAFILE * __import accbb;
extern DFAFILE * __import xrfbb;
extern DFAFILE * __import genbb;
WGSERVER_DATA int            pfnlvl;
WGSERVER_DATA int            pfceil;
WGSERVER_DATA char           strMonths[];
WGSERVER_DATA char           strDays[];
WGSERVER_DATA int            usrnum;
extern int * __import syskey;
extern char * __import prfbuf;
WGSERVER_DATA int            othusn;
WGSERVER_DATA char           moname[][4];

char          *fileparts(short filpart, const char *fullname, char *dstbuf, short dstsiz);
unsigned short today(void);
unsigned short now(void);
const char    *ncdatel(unsigned short date);
const char    *nctime(unsigned short time);
unsigned short dcdate(const char *datstr);
unsigned short cofdat(unsigned short date);
short validDate(int month, int day, int year);
void prnDate(int month, int day, int year, char *buf, int size, int mode, char sep);
int            dayFromDate(int year, int month, int day);
void           dateDecode(const char *date, int *month, int *day, int *year);
const char    *prndat(int fmt, unsigned short date, char sep);
HMCVFILE       opnmsg(const char *mcvfil);
char          *rawmsg(int msgnum);
void           clsmsg(HMCVFILE mbptr);
void           setmbk(HMCVFILE mb);
HMCVFILE       rstmbk();
short          ynopt(int msgnum);
char          *stgopt(int msgnum);
int            numopt(int msgnum, int lo, int hi);
short          dfaQuery(const void *key, short keynum, unsigned short qryopt);
short          dfaQueryNP(unsigned short qryopt);
short          dfaAcqLock(void *recptr, const void *key, short keynum, unsigned short obtopt, unsigned short loktyp);
short          dfaAcqNPLock(void *recptr, short keynum, unsigned short obtopt, unsigned short loktyp);
long           dfaAbs(void);
void           dfaGetAbsLock(void *recptr, long abspos, short keynum, unsigned short loktyp);
short          dfaAcqAbsLock(void *recptr, long abspos, short keynum, unsigned short loktyp);
void           dfaUpdate(void *recptr);
void           dfaUpdateV(void *recptr, unsigned short length);
void           dfaInsert(void *recptr);
void           dfaInsertV(void *recptr, unsigned short length);
short          dfaInsertDup(void *recptr);
void           dfaDelete(void);
void           dfaSetBlk(DFAFILE *bbptr);
void           dfaRstBlk(void);
char          *l2as(long longin);
short          sameas(const char *stg1, const char *stg2);
short          sameto(const char *shorts, const char *longs);
short          samein(const char *sub, const char *str);
char          *stzcpy(char *dst, const char *src, unsigned int num);
char          *stlcpy(char *dst, const char *src, unsigned int num);
char          *stlcat(char *dst, const char *src, unsigned int num);
char          *stpans(char *str);
void           prfmsg(int msgnum, ...);
void           clrprf(void);
int            givkey(const char *uid, char *key);
struct clstab *fndcls(const char *clsname);
void           swtcls(struct usracc *uacc, int makprm, const char *clsnam, int dest, int days);
int            addcrd(const char *uid, const char *tckstg, int real);
int            gdedcrd(const char *uid, long amt, int asmuch, int flag);
int            okbday(char *stg);
void           shocst(const char *brief, const char *detail, ...);
short          alldgs(const char *s);
short validig(int c);
int            hexdig(int c);
int            uhskey(const char *uid, const void *key);
int            onsysn(const char *uid, int flag);
struct usracc *uacoff(int unum);
int            curusr(int u);
char          *uidCaps(char *uid);
int            profan(const char *s);
short isfile(const char *path);
void           galfree(void *ptr);
void           hook_finalshutdown(void (*fn)(void));

#define dfaQueryGE(k, n)     dfaQuery((k), (n), 57)
#define dfaQueryEQ(k, n)     dfaQuery((k), (n), 55)
#define dfaQueryGT(k, n)     dfaQuery((k), (n), 58)
#define dfaQueryLT(k, n)     dfaQuery((k), (n), 60)
#define dfaQueryNX()         dfaQueryNP(56)
#define dfaQueryPR()         dfaQueryNP(57)

#define dfaAcqEQ(r, k, n)    dfaAcqLock((r), (k), (n), 5, 0)
#define dfaAcqGE(r, k, n)    dfaAcqLock((r), (k), (n), 9, 0)
#define dfaAcqLE(r, k, n)    dfaAcqLock((r), (k), (n), 11, 0)
#define dfaAcqAbs(r, p, k)   dfaAcqAbsLock((r), (p), (k), 0)

#ifdef __cplusplus
}
#endif

#endif /* WGSERVER_H */
