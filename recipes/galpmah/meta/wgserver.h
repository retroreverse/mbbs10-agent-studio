/*
 * wgserver.h -- WGSERVER.EXE API declarations for GALPNQ.DLL.
 *
 * - All 29 [DATA] imports use extern __declspec(dllimport) matching exact
 *   array vs pointer indirection.
 * - All 117 imported functions are in THUNKS (declared WITHOUT dllimport).
 */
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

#define ANSLEN   80
#define EXTHED   20
#define GTOLEN   8

/* FSD field flags */
#define FFFCHG   0x10
#define FFFAVD   0x80

/* FSD special answers */
#define FSDVFY_OK    1
#define FSDVFY_REJ  (-3)

/* CVTAPI field types for flddef */
#define CVTFLD_END      0x0UL
#define CVTFLD_CHAR     0x1UL
#define CVTFLD_SHORT    0x2UL
#define CVTFLD_LONG     0x3UL
#define CVTFLD_DOUBLE   0x5UL
#define CVTSUBFLD_RTEXT 0x00010000UL
#define CVTFLD_RTEXT    (CVTFLD_CHAR | CVTSUBFLD_RTEXT)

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

struct agent {
    char  appid[AIDSIZ];
    void (*read)(int direction, struct saunam *dpknam);
    void (*write)(struct saunam *dpknam, unsigned short length, void *value);
    void (__stdcall *xferdone)(void);
    void (__stdcall *abort)(void);
};

struct module {
    char   descrp[MNMSIZ];
    int  (*lonrou)(void);
    int  (*sttrou)(void);
    void (*stsrou)(void);
    int  (*injrou)(void);
    short (*lofrou)(void);
    void (*huprou)(void);
    void (*mcurou)(void);
    void (*dlarou)(char *uid);
    void (*finrou)(void);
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

struct user {
    unsigned long  flags;
    unsigned long  tckrst;
    unsigned long  tckonl;
    long           baud;
    int            usrcls;
    int           *keys;
    int            state;
    int            substt;
    int            lofstt;
    int            usetmr;
    int            minut4;
    int            countr;
    int            pfnacc;
    int            nazapc;
    int            linlim;
    int            lingo;
    int            entstt;
    struct clstab *cltptr;
    void         (*polrou)(void);
    short          crdrat;
    unsigned short tspxt;
    char           col;
    char           wid;
    char           ech;
    char           byecnt;
    char           lcstat;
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

struct lingo {
    char name[LNGSIZ];
    char desc[LNGDSC];
    char extans[LNGEXT];
    char extasc[LNGEXT];
    char extibm[LNGEXT];
    char editor[LNGEDT];
    char yes[LNGYN];
    char no[LNGYN];
};

struct uidxrf {
    char xrfstg[XRFSIZ + 1];
    char userid[UIDSIZ];
};

struct fsdfld {
    char ansgto[GTOLEN + 1];
    char width;
    char xwidth;
    unsigned char attr;
    char flags;
    char fldtyp;
    int  fspoff;
    int  tmpoff;
    int  mbpoff;
    int  ansoff;
    char anslen;
};

struct fsdscb {
    char           *fldspc;
    struct fsdfld  *flddat;
    char           *mbpunc;
    char           *newans;
    int           (*fldvfy)(int fldno, char *answer);
    char            crsatr;
    int             numfld;
    int             numtpl;
    int             mbleng;
    int             maxans;
    char            hlplen;
    char            hlpgto[GTOLEN + 1];
    char            hlpatr;
    int             hlpoff;
    int             allans;
    char            state;
    char            ansbuf[ANSLEN + 1];
    char            anslen;
    char            ansptr;
    char            typahd[EXTHED];
    char            ahdptr;
    char            hdlahd;
    char            entfld;
    char            crsfld;
    char            shffld;
    char           *ftmptr;
    char            flags;
    char           *altptr;
    int             xitkey;
    char            chgcnt;
    char            maxy;
};

struct ainscb {
    char state;
};

struct fsdbbs {
    struct fsdscb fsdscb;
    struct ainscb ainscb;
    HMCVFILE      curmbk;
    int           tmpmsg;
    int           amode;
    char          flags;
    void        (*whndun)(short save);
};

/*--------------------------------------------------------------------------*/
/* Imported [DATA] symbols (extern __declspec(dllimport))                   */
/*--------------------------------------------------------------------------*/
#ifndef WGSERVER_DATA
#define WGSERVER_DATA extern __declspec(dllimport)
#endif

WGSERVER_DATA int            clingo;
extern struct lingo ** __import languages;
extern char * __import prfbuf;
extern struct usracc * __import usaptr;
WGSERVER_DATA struct uidxrf  uidxrf;
WGSERVER_DATA int            ripdfd;
WGSERVER_DATA int            ripidx;
WGSERVER_DATA int          (*bgnedt)(int maxlen, char *buf, int titlen, char *title, int (*donefn)(int), int flags);
WGSERVER_DATA int          (*inedit)(int usn, int (*exipnt)(int));
WGSERVER_DATA int            nterms;
extern struct user * __import othusp;
WGSERVER_DATA char          *margv[];
WGSERVER_DATA int            margc;
WGSERVER_DATA int            vdasiz;
extern struct fsdscb * __import fsdscb;
extern struct fsdfld * __import fldptr;
extern struct fsdbbs * __import fsdusr;
WGSERVER_DATA struct flddef  shortFDA[];
WGSERVER_DATA struct flddef  rtextFDA[];
extern DFAFILE * __import accbb;
WGSERVER_DATA char           msysid[SIDSIZ];
extern void * __import mrqptr;
extern char * __import rsptmp;
extern struct saunam * __import namtmp;
extern char * __import vdatmp;
extern char * __import vdaptr;
WGSERVER_DATA int            status;
extern struct user * __import usrptr;
WGSERVER_DATA int            usrnum;
WGSERVER_DATA int            pfnlvl;
WGSERVER_DATA char           syskey[];
WGSERVER_DATA int            pfceil;
WGSERVER_DATA int            othusn;
extern DFAFILE * __import genbb;

/*--------------------------------------------------------------------------*/
/* Imported THUNK functions (NO __declspec(dllimport))                      */
/*--------------------------------------------------------------------------*/
char          *fileparts(short filpart, const char *fullname, char *dstbuf, short dstsiz);
char          *fnmcse(char *fname);
short          rsvnam(const char *name);
unsigned short today(void);
unsigned short now(void);
const char    *ncdatel(unsigned short date);
const char    *nctime(unsigned short time);
unsigned short dcdate(const char *datstr);
unsigned short cofdat(unsigned short date);
unsigned short datofc(unsigned short count);
short          validDateDOS(unsigned short date);
HMCVFILE       opnmsg(const char *mcvfil);
char          *rawmsg(int msgnum);
void           clsmsg(HMCVFILE mbptr);
void           setmbk(HMCVFILE mb);
short          ynopt(int msgnum);
char          *stgopt(int msgnum);
DFAFILE       *dfaOpen(const char *filnam, unsigned short maxlen, const char *owner);
void           dfaSetBlk(DFAFILE *bbptr);
void           dfaRstBlk(void);
short          dfaQuery(const void *key, short keynum, unsigned short qryopt);
short          dfaQueryNP(unsigned short qryopt);
short          dfaGetLock(void *recptr, const void *key, short keynum, unsigned short getopt, unsigned short loktyp);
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
void           dfaClose(DFAFILE *dfap);
void          *alczer(unsigned int nbytes);
void           galfree(void *ptr);
void           catastro(const char *fmt, ...);
char          *l2as(long longin);
short          sameas(const char *stg1, const char *stg2);
short          sameto(const char *shorts, const char *longs);
short          samein(const char *sub, const char *str);
short          samend(const char *longs, const char *ends);
char          *spr(const char *ctlstg, ...);
char          *stzcpy(char *dst, const char *src, unsigned int num);
char          *stlcpy(char *dst, const char *src, unsigned int num);
char          *stlcat(char *dst, const char *src, unsigned int num);
char          *getasc(int msgnum);
char          *stpans(char *str);
void           outprf(int unum);
void           prf(const char *fmt, ...);
void           prfmsg(int msgnum, ...);
void           clrprf(void);
char          *rawmsg(int msgnum);
void           rstmbk(void);
int            numopt(int msgnum, int minval, int maxval);
short          alldgs(const char *s);
int            curusr(int);
void           hook_finalshutdown(void (*fn)(void));
struct usracc *uacoff(int unum);
int            uhskey(const char *uid, const char *key);
int            onsysn(const char *uid, int mode);
char hexdig(int c);
short          validig(int c);
int            profan(const char *s);
int            keynam(const char *key);
int            gdedcrd(const char *uid, long amt, int flag1, int flag2);
char          *gmdnam(const char *mdfnam);
int            hasmkey(int keymsgno);
int            haskey(const char *key);
int            givkey(const char *uid, const char *key);
struct clstab *fndcls(const char *clsname);
void           swtcls(struct usracc *uacc, int makprm, const char *clsnam, int dest, int days);
int            dedcrd(long amt, int asmuch);
int            addcrd(const char *uid, const char *tckstg, int real);
void           hook_disconnect(void (*huprou)(void));
int            register_module(struct module *mod);
void           dclvda(int size);
char          *vdaoff(int unum);
void           condex(void);
void           clrinp(void);
void           clrxrf(void);
int            hdluid(char *stg);
void           chkdft(char c);
char           getdft(void);
void           dfsthn(void);
struct user   *usroff(int unum);
int            okbday(char *stg);
char          *stripb(char *str);
void           bgncnc(void);
int            endcnc(void);
unsigned char  cncchr(void);
unsigned char  cncyesno(void);
char          *cncall(void);
unsigned char  morcnc(void);
void           shocst(const char *brief, const char *detail, ...);
void           fsddsp(char *templt);
int            vfyadn(int fldno, char *answer);
char          *fsdfxt(int fldi, char *buffer, int length);
char          *fsdnan(int fldi);
int            fsdord(int fldi);
void           tpwipe(char *templt, int fldi, int preitems, int postitems);
void           shofld(int fldi, int mode);
int            fsdroom(int tmpmsg, char *fldspc, int amode);
void           fsdapr(char *sesbuf, int sbleng, char *answers);
void           fsdbkg(char *templt);
void           fsdego(int (*fldvfy)(int fldno, char *answer), void (*whndun)(short save));
void           fsdrhd(char *titl);
void           fsdsan(int fldi, const char *val);
void           register_dpkfda(char *appid, char *key, struct flddef *fda);
void           register_agent(struct agent *agdptr);
void           dclmrq(int minsiz);
unsigned short v2ddat(double val);
double         d2vdat(unsigned short date);
char          *firstwd(char *str);
void          *alcrsz(void *mptr, unsigned int oldsize, unsigned int newsize);
void           b2ccpy(char *dest, const char *src, unsigned int length);
void           c2bcpy(char *dest, const char *src, unsigned int length);
void           b2ccvt(char *buf, unsigned int length);
void           c2bcvt(char *buf, unsigned int length);
char          *itemidxd(const char *ctlstg, int index, const char *delim);
int            itemcntd(const char *ctlstg, const char *delim);
int            gen_haskey(const char *key, int chan, struct user *u);
void           hook_announce(void (*rouptr)(void));
void           addannom(const char *txt, const char *appid, const char *tag);
void           addanno(const char *txt);
short          qroom(int chan, int priority);
void           cycleme(void (*cycaddr)(void));
void           rsp2read(struct saunam *name, unsigned short length, void *value, struct flddef *fda);
void           rsp2write(int ok, unsigned short length, void *data, struct flddef *fda);
void           senddpk(int chan, char *dstapp, int priority, struct saunam *dpknam, unsigned short length, void *value, struct flddef *fda);
short          stdmchk(int mode);
void           rejectreq(void);
void           r2wprf(GBOOL ok);
char          *stp4cs(char *buf);

#define dfaQueryGE(k, n)     dfaQuery((k), (n), 57)
#define dfaQueryEQ(k, n)     dfaQuery((k), (n), 55)
#define dfaQueryGT(k, n)     dfaQuery((k), (n), 58)
#define dfaQueryLT(k, n)     dfaQuery((k), (n), 60)
#define dfaQueryNX()         dfaQueryNP(56)
#define dfaQueryPR()         dfaQueryNP(57)

#define dfaGetEQ(r, k, n)    dfaGetLock((r), (k), (n), 5, 0)
#define dfaGetAbs(r, p, k)   dfaGetAbsLock((r), (p), (k), 0)
#define dfaAcqEQ(r, k, n)    dfaAcqLock((r), (k), (n), 5, 0)
#define dfaAcqGE(r, k, n)    dfaAcqLock((r), (k), (n), 9, 0)
#define dfaAcqLE(r, k, n)    dfaAcqLock((r), (k), (n), 11, 0)
#define dfaAcqAbs(r, p, k)   dfaAcqAbsLock((r), (p), (k), 0)

#ifdef __cplusplus
}
#endif

#endif /* WGSERVER_H */
