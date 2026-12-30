/*
 * wgserver.h -- Win32 x86 Worldgroup/MajorBBS Server imports & definitions
 *               for GALMSG.DLL.
 *
 * Critical linkage rules:
 *   - All 144 imported functions from WGSERVER.EXE are in THUNKS and MUST be
 *     declared WITHOUT __declspec(dllimport).
 *   - All 52 imported [DATA] variables MUST use extern __declspec(dllimport)
 *     with exact array/struct vs pointer types.
 */
#ifndef WGSERVER_H
#define WGSERVER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <direct.h>
#include <io.h>
#include <share.h>
#include <time.h>

#ifdef __cplusplus
extern "C" {
#endif

#ifndef VOID
typedef void           VOID;
#endif
typedef char           CHAR;
typedef unsigned char  UCHAR;
typedef short          SHORT;
typedef unsigned short USHORT;
typedef int            INT;
typedef unsigned int   UINT;
typedef long           LONG;
typedef unsigned long  ULONG;
#ifndef _GBOOL_DEFINED
#define _GBOOL_DEFINED
typedef short          GBOOL;
#endif
typedef float          FLOAT;
typedef double         DOUBLE;

#ifndef TRUE
#define TRUE  1
#endif
#ifndef FALSE
#define FALSE 0
#endif

#define WGSEXP
#define WGSEXPV(x)   extern __declspec(dllimport) x
#define WGSEXPF(r,n) extern __declspec(dllimport) r (*n)

#define abs(a)    (((a) < 0) ? -(a) : (a))
#define min(a,b)  (((a) < (b)) ? (a) : (b))
#define max(a,b)  (((a) > (b)) ? (a) : (b))
#define nelems(x) (sizeof(x) / sizeof((x)[0]))
#define fldoff(s,f) ((int)(size_t)&(((struct s *)0)->f))
#define NULSTR(s) ((s) == NULL || *(s) == '\0')
#define movmem(s,d,n) memmove((d), (s), (n))

#define MAXNTERM  256
#define INPSIZ    256
#define MTXSIZ    400
#define NCOMTY    8
#define NAGEBK    5
#define CTNUOS    2
#define MNMSIZ    25
#define TVRSIZ    16
#define KEYSIZ    16
#define LOKSIZ    48
#define UIDSIZ    30
#define PSWSIZ    10
#define NADSIZ    30
#define PHOSIZ    16
#define XRFSIZ    15
#define AXSSIZ    7
#define DATSIZ    9
#define SIDSIZ    5
#define AIDSIZ    9
#define FLGSIZ    1
#define SFXSIZ    40

#define GCMAXFNM  13
#define GCMAXPTH  261
#define GCSTRPTH  261
#define GCSTRFNM  64
#define MAXPATH   260

#define FOPRA     "rt"
#define FOPWA     "wt"
#define FOPRWA    "r+t"
#define FOPWRA    "w+t"
#define FOPAA     "at"
#define FOPRB     "rb"
#define FOPWB     "wb"
#define FOPRWB    "r+b"
#define FOPWRB    "w+b"
#define FOPAB     "ab"

#define GSH_COMPAT   _SH_COMPAT
#define GSH_DENYRW   _SH_DENYRW
#define GSH_DENYWR   _SH_DENYWR
#define GSH_DENYRD   _SH_DENYRD
#define GSH_DENYNONE _SH_DENYNO
#define GSH_DENYNO   _SH_DENYNO

#define FAMRON    0x01
#define FAMHID    0x02
#define FAMSYS    0x04
#define FAMVID    0x08
#define FAMDIR    0x10
#define FAMARC    0x20
#define FA_DIREC  0x10

#define GCPART_PATH 0
#define GCPART_FNAM 1
#define GCPART_FILE 2
#define GCPART_EXTN 3
#define GCPART_DRVS 4

/* User flags & status */
#define NOINJO    0x00000001L
#define INJOIP    0x00000002L
#define BYEBYE    0x00000004L
#define NOHDWE    0x00000008L
#define OPCHAT    0x00000010L
#define ACTIVE    0x00000020L
#define MASTER    0x00000040L
#define CONCEX    0x00000800L
#define NOGLOB    0x00002000L
#define INVISB    0x00004000L
#define ABOIP     0x00008000L
#define ISGCSU    0x00800000L

#define ACTUSR    6
#define CYCLE     240
#define FSESTS    191
#define POLSTS    192

#define NO_MESSAGE 0
#define PAMSG     -1

/* Editor flags */
#define ED_FILIMP 1
#define ED_READON 2
#define ED_CLRTOP 4
#define ED_CLRTXT 8
#define ED_FILESD 16
#define ED_FIXTOP 64
#define ED_QUITEX 256

/* User account flags */
#define ANSON     1
#define ANSMAN    2
#define PRFLIN    1

/* File transfer & upload constants */
#define TSLENG    17
#define TSHLEN    80
#define TSHDSC    1
#define TSHVIS    2
#define TSHSCN    3
#define TSHNXT    4
#define TSHBEG    5
#define TSHEND    6
#define TSHSKP    7
#define TSHFIN    8
#define TSHHUP    9
#define TSHUNT    10

#define FTGWLD    0x01
#define FTGABL    0x02

#define FTFBYE    0x01
#define FUPMUL    0x04
#define FTFREF    0x10
#define FUPAFN    0x20
#define FUPIPG    0x80

#define FUPPTH    2
#define FUPBEG    5
#define FUPEND    6
#define FUPSKP    7
#define FUPFIN    8
#define FUPHUP    9
#define FUPREF    10

/* GCSP constants */
#define STGLEN    ((USHORT)0xFFFF)
#define BACKGND   1
#define NORMAL    3
#define CRASH     5

/* FSD constants */
#define ANSLEN    80
#define EXTHED    20
#define GTOLEN    8
#define FFFMCH    0x01
#define FFFALT    0x02
#define FFFMMX    0x04
#define FFFNSP    0x08
#define FFFCHG    0x10
#define FFFNNG    0x20
#define FFFSEC    0x40
#define FFFAVD    0x80

#define VFYOK     -1
#define VFYCHK    -2
#define VFYREJ    -3
#define VFYDEF    -4

/* CVTAPI constants */
#define CVTSUBFLD_RTEXT  (0x00010000L)
#define CVTSUBFLD_ZVBSTG (0x00020000L)
#define CVTFLD_END       (0x0)
#define CVTFLD_CHAR      (0x1)
#define CVTFLD_SHORT     (0x2)
#define CVTFLD_LONG      (0x3)
#define CVTFLD_FLOAT     (0x4)
#define CVTFLD_DOUBLE    (0x5)
#define CVTFLD_OPAQUE    (0x6)
#define CVTFLD_VBDATE    (0x7)
#define CVTFLD_DDATE     (0x8)
#define CVTFLD_DTIME     (0x9)
#define CVTFLD_STRUCT    (0x10)
#define CVTFLD_RTEXT     (CVTFLD_CHAR | CVTSUBFLD_RTEXT)
#define CVTFLD_ZVBSTG    (CVTFLD_CHAR | CVTSUBFLD_ZVBSTG)
#define CVTFLD_RZVBSTG   (CVTFLD_CHAR | CVTSUBFLD_RTEXT | CVTSUBFLD_ZVBSTG)

/* Language struct */
#define LNGSIZ 16
#define LNGDSC 51
#define LNGEDT 41
#define LNGEXT 5
#define LNGYN  13

struct lingo {
    CHAR name[LNGSIZ];
    CHAR desc[LNGDSC];
    CHAR extans[LNGEXT];
    CHAR extasc[LNGEXT];
    CHAR extibm[LNGEXT];
    CHAR editor[LNGEDT];
    CHAR yes[LNGYN];
    CHAR no[LNGYN];
};

#define isripu()   (samend(languages[clingo]->name, "/RIP"))
#define isripo(u)  (samend(languages[usroff((u))->lingo]->name, "/RIP"))

/* File find struct */
#ifndef _FFBLK_DEF
#define _FFBLK_DEF
struct ffblk {
    long           ff_reserved;
    long           ff_fsize;
    unsigned long  ff_attrib;
    unsigned short ff_ftime;
    unsigned short ff_fdate;
    char           ff_name[260];
};
#endif

/* DFA / Btrieve block */
#define SEGMAX 24
struct flddef {
    ULONG type;
    INT nelem;
    INT offset;
    struct flddef *substruct;
};

struct dfablk {
    LONG posblk[128 / 4];
    CHAR *filnam;
    USHORT reclen;
    CHAR *key;
    CHAR *data;
    SHORT lastkn;
    USHORT keylns[SEGMAX];
    struct flddef *flddefList[SEGMAX];
    USHORT unpackKeySiz[SEGMAX];
};
#define DFAFILE struct dfablk

/* Message block */
struct msgblk {
    FILE *msgfp;
    LONG *msgloc;
    USHORT *lengths;
    INT *mslidx;
    CHAR *filnam;
    INT lstmsg;
    LONG lnglist;
    LONG lenlist;
    LONG loclist;
    SHORT lngcnt;
    SHORT msgcnt;
};
typedef struct msgblk *HMCVFILE;

/* Module structure */
struct module {
    CHAR descrp[MNMSIZ];
    GBOOL (*lonrou)(VOID);
    GBOOL (*sttrou)(VOID);
    VOID (*stsrou)(VOID);
    GBOOL (*injrou)(VOID);
    SHORT (*lofrou)(VOID);
    VOID (*huprou)(VOID);
    VOID (*mcurou)(VOID);
    VOID (*dlarou)(CHAR *uid);
    VOID (*finrou)(VOID);
};

/* User / Accounting structs (Win32 Server v10 layout) */
struct clstab {
    CHAR clname[KEYSIZ];
    CHAR nxtcls[4][KEYSIZ];
    SHORT limcal;
    SHORT limday;
    SHORT dftday;
    LONG dbtlmt;
    USHORT fgvday;
    SHORT idlday;
    SHORT flags;
    LONG seconds;
    USHORT users;
    struct clstab *next;
};

struct user {
    ULONG flags;
    ULONG tckrst;
    ULONG tckonl;
    LONG baud;
    INT usrcls;
    INT *keys;
    INT state;
    INT substt;
    INT lofstt;
    INT usetmr;
    INT minut4;
    INT countr;
    INT pfnacc;
    INT nazapc;
    INT linlim;
    INT lingo;
    INT entstt;
    struct clstab *cltptr;
    VOID (*polrou)();
    SHORT crdrat;
};

struct usracc {
    CHAR userid[UIDSIZ];
    CHAR psword[PSWSIZ];
    CHAR usrnam[NADSIZ];
    CHAR usrad1[NADSIZ];
    CHAR usrad2[NADSIZ];
    CHAR usrad3[NADSIZ];
    CHAR usrad4[NADSIZ];
    CHAR usrpho[PHOSIZ];
    CHAR systyp;
    CHAR usrprf;
    CHAR ansifl;
    CHAR scnwid;
    CHAR scnbrk;
    CHAR scnfse;
    CHAR age;
    CHAR sex;
    USHORT credat;
    USHORT usedat;
    SHORT csicnt;
    SHORT flags;
    SHORT access[AXSSIZ];
    LONG emllim;
    CHAR prmcls[KEYSIZ];
    CHAR curcls[KEYSIZ];
    LONG timtdy;
    USHORT daystt;
    USHORT fgvdys;
    LONG creds;
    LONG totcreds;
    LONG totpaid;
    CHAR birthd[DATSIZ];
};

struct uidxrf {
    CHAR xrfstg[XRFSIZ + 1];
    CHAR userid[UIDSIZ];
};

struct sysvbl {
    CHAR key[4];
    CHAR dspopt[6];
    LONG calls[8];
    CHAR lonmsg[MTXSIZ];
    LONG dwnlds;
    LONG uplds;
    LONG msgtot;
    USHORT emlopn;
    USHORT sigopn;
    SHORT hisign;
    CHAR monmal;
    CHAR savmin;
};

/* C/S structs */
struct saunam {
    CHAR sysid[SIDSIZ];
    CHAR appid[AIDSIZ];
    CHAR usrid[UIDSIZ];
    CHAR flags;
    CHAR suffix[SFXSIZ];
};

struct filinf {
    CHAR name[GCMAXFNM];
    USHORT time;
    USHORT date;
    LONG size;
};

struct agent {
    CHAR appid[AIDSIZ];
    VOID (*read)(INT direction, struct saunam *dpknam);
    VOID (*write)(struct saunam *dpknam, USHORT length, VOID *value);
    VOID (*xferdone)(VOID);
    VOID (*abort)(VOID);
};

/* File transfer structs */
struct ftg {
    CHAR tagspc[TSLENG];
    CHAR flags;
    INT (*tshndl)(INT tshcod);
};

struct ftfpsp;

struct ftfscb {
    CHAR fname[8 + 1 + 3 + 1];
    CHAR isopen;
    USHORT dosdat;
    USHORT dostim;
    LONG unxtim;
    LONG estbyt;
    LONG actbyt;
    LONG maxbyt;
    LONG actpak;
    LONG acttck;
    LONG garbag;
    LONG tmouts;
    LONG retrys;
    USHORT stecnt;
    LONG window;
    USHORT paksiz;
    USHORT tryfil;
    USHORT actfil;
    INT state;
    USHORT tckbyt;
    USHORT tckstt;
    USHORT tckfil;
    USHORT tckact;
    CHAR *abwhy;
};

struct ftuser {
    FILE *fp;
    struct ftfpsp *ftfpsp;
    CHAR flags;
    CHAR filid;
    INT numftg;
    struct ftg *ftgptr;
    struct ftg ftg;
    INT stchg;
    INT oubsiz;
    VOID (*retrou)(VOID);
    INT (*fuphdl)(INT fupcod);
    CHAR msgbuf[TSHLEN + 1];
    struct ffblk fb;
    FILE *fiep;
    INT savetags;
};

/* FSD structs */
struct ainscb {
    CHAR state;
};

struct fsdfld {
    CHAR ansgto[GTOLEN + 1];
    CHAR width;
    CHAR xwidth;
    CHAR attr;
    CHAR flags;
    CHAR fldtyp;
    INT fspoff;
    INT tmpoff;
    INT mbpoff;
    INT ansoff;
    CHAR anslen;
};

struct fsdscb {
    CHAR *fldspc;
    struct fsdfld *flddat;
    CHAR *mbpunc;
    CHAR *newans;
    INT (*fldvfy)(INT fldno, CHAR *answer);
    CHAR crsatr;
    INT numfld;
    INT numtpl;
    INT mbleng;
    INT maxans;
    CHAR hlplen;
    CHAR hlpgto[GTOLEN + 1];
    CHAR hlpatr;
    INT hlpoff;
    INT allans;
    CHAR state;
    CHAR ansbuf[ANSLEN + 1];
    CHAR anslen;
    CHAR ansptr;
    CHAR typahd[EXTHED];
    CHAR ahdptr;
    CHAR hdlahd;
    CHAR entfld;
    CHAR crsfld;
    CHAR shffld;
    CHAR *ftmptr;
    CHAR flags;
    CHAR *altptr;
    INT xitkey;
    CHAR chgcnt;
    CHAR maxy;
};

struct fsdbbs {
    struct fsdscb fsdscb;
    struct ainscb ainscb;
    HMCVFILE curmbk;
    INT tmpmsg;
    INT amode;
    CHAR flags;
    VOID (*whndun)(INT save);
};

typedef GBOOL (*pseudoKeyFunc)(INT unum, const CHAR *lock);

/*--------------------------------------------------------------------------*/
/* Imported DATA variables (52) -- MUST use __declspec(dllimport)           */
/*--------------------------------------------------------------------------*/
WGSEXPV(INT) greqid;
WGSEXPV(struct flddef) filinfFDA[];
WGSEXPV(CHAR*) annomem;
WGSEXPV(struct flddef) longsFDA[];
WGSEXPV(struct flddef) shortFDA[];
WGSEXPV(CHAR*) fprlock;
WGSEXPV(struct saunam*) namtmp;
WGSEXPV(CHAR*) rsptmp;
WGSEXPV(CHAR*) mrqptr;
WGSEXPV(CHAR*) syskey;
WGSEXPV(ULONG) rsptim;
WGSEXPV(INT) pfceil;
WGSEXPV(struct flddef) rtextFDA[];
WGSEXPV(struct flddef) longFDA[];
WGSEXPV(GBOOL) infsdhup;
WGSEXPV(CHAR) fsdemg[];
WGSEXPV(struct fsdscb*) fsdscb;
WGSEXPF(VOID, tjoinrou)(USHORT forum);
WGSEXPV(CHAR*) nxtcmd;
WGSEXPV(struct sysvbl) sv;
WGSEXPV(CHAR*) prfptr;
WGSEXPV(INT) status;
WGSEXPV(INT) margc;
WGSEXPV(CHAR*) margn[INPSIZ / 2];
WGSEXPV(CHAR*) margv[INPSIZ / 2];
WGSEXPV(DFAFILE*) accbb;
WGSEXPV(CHAR) alwait;
WGSEXPV(struct ftuser*) ftuptr;
WGSEXPV(struct ftg*) ftgusr;
WGSEXPV(struct ftg*) ftgptr;
WGSEXPV(CHAR) tshmsg[TSHLEN + 1];
WGSEXPV(struct ftfscb*) ftfscb;
WGSEXPV(INT) outbsz;
WGSEXPV(CHAR*) vdatmp;
WGSEXPV(CHAR*) vdaptr;
WGSEXPV(INT) shortm;
WGSEXPV(INT) pfnlvl;
WGSEXPV(CHAR) input[INPSIZ];
WGSEXPV(struct user*) usrptr;
WGSEXPV(INT) usrnum;
WGSEXPV(INT) nterms;
WGSEXPF(VOID, edtpfn)(INT pfnlvl);
WGSEXPF(VOID, edtimr)(GBOOL (*imradr)());
WGSEXPF(INT, bgnedt)(INT, CHAR *, INT, CHAR *, SHORT (*)(SHORT), INT);
WGSEXPV(struct uidxrf) uidxrf;
WGSEXPV(struct usracc*) usaptr;
WGSEXPV(CHAR*) prfbuf;
WGSEXPV(struct lingo**) languages;
WGSEXPV(INT) clingo;
WGSEXPV(struct flddef) shortsFDA[];
WGSEXPV(CHAR) msysid[SIDSIZ];
WGSEXPV(CHAR*) ftfbuf;

/*--------------------------------------------------------------------------*/
/* Imported THUNK functions (144) -- MUST NOT use __declspec(dllimport)     */
/*--------------------------------------------------------------------------*/
WGSEXP VOID shocst(const CHAR *brief, const CHAR *detail, ...);
WGSEXP INT itemcntd(const CHAR *ctlstg, const CHAR *delim);
WGSEXP CHAR *itemidxd(const CHAR *ctlstg, INT index, const CHAR *delim);
WGSEXP CHAR *b2ccvt(CHAR *str, INT bufsiz);
WGSEXP CHAR *stp4cs(CHAR *buf);
WGSEXP GBOOL cnvd2s(CHAR *saustg, struct saunam *saunam);
WGSEXP CHAR *cnvs2d(struct saunam *saunam);
WGSEXP VOID r2rgdp(INT direction, struct saunam *dpknam);
WGSEXP GBOOL stdchk(CHAR *key);
WGSEXP GBOOL iswrite(VOID);
WGSEXP VOID register_agent(struct agent *agdptr);
WGSEXP VOID register_dpkfda(CHAR *appid, CHAR *key, struct flddef *fda);
WGSEXP VOID writegdp(struct saunam *name, USHORT length, VOID *value, struct flddef *fda);
WGSEXP USHORT readgdpEQ(struct saunam *name, USHORT length, VOID *dest, struct flddef *fda);
WGSEXP VOID dclanno(INT size);
WGSEXP VOID addanno(CHAR *message);
WGSEXP VOID addannom(CHAR *message, CHAR *appid, CHAR *cmdstg);
WGSEXP VOID hook_announce(VOID (*annorou)(VOID));
WGSEXP GBOOL lsfxval(ULONG *result, CHAR *str);
WGSEXP GBOOL isfxval(UINT *result, CHAR *str);
WGSEXP VOID rejectreq(VOID);
WGSEXP VOID senddpk(INT chan, CHAR *dstapp, INT priority, struct saunam *dpknam, USHORT length, VOID *value, struct flddef *fda);
WGSEXP VOID rsp2write(GBOOL ok, USHORT length, VOID *data, struct flddef *fda);
WGSEXP VOID rsp2read(struct saunam *name, USHORT length, VOID *value, struct flddef *fda);
WGSEXP VOID cycleme(VOID (*cycaddr)(VOID));
WGSEXP CHAR *mrqoff(INT reqid);
WGSEXP VOID dclmrq(INT minsiz);
WGSEXP GBOOL qroom(INT chan, INT priority);
WGSEXP VOID ok2write(CHAR *filespec);
WGSEXP GBOOL ismyreq(INT reqid, CHAR *appid);
WGSEXP GBOOL forreal(VOID);
WGSEXP VOID curreq(INT reqid);
WGSEXP VOID hook_disconnect(VOID (*dscrou)(VOID));
WGSEXP VOID hook_connect(VOID (*conrou)(VOID));
WGSEXP INT nliniu(VOID);
WGSEXP INT profan(CHAR *stg);
WGSEXP VOID unrarea(INT poolhdl, INT areahdl);
WGSEXP VOID *areaptr(INT poolhdl, INT areahdl);
WGSEXP INT rsvarea(INT poolhdl);
WGSEXP INT newpool(UINT areasiz, INT nareas, INT ninmem);
WGSEXP CHAR *unpad(CHAR *cp);
WGSEXP GBOOL alldgs(const CHAR *string);
WGSEXP VOID c2bcpy(CHAR *dest, const CHAR *src, UINT length);
WGSEXP VOID b2ccpy(CHAR *dest, const CHAR *src, UINT length);
WGSEXP GBOOL sameto(const CHAR *shorts, const CHAR *longs);
WGSEXP DOUBLE d2vdat(USHORT dosdat, USHORT dostim);
WGSEXP GBOOL setFileTm(const CHAR *fname, USHORT dtim, USHORT ddat);
WGSEXP VOID fsdrhd(CHAR *titl);
WGSEXP VOID fsdego(INT (*vfyrou)(INT, CHAR *), VOID (*dunrou)(INT));
WGSEXP VOID fsdbkg(CHAR *templt);
WGSEXP VOID fsdapr(CHAR *sesbuf, INT sbleng, CHAR *answers);
WGSEXP INT fsdroom(INT tmpmsg, CHAR *fldspc, INT amode);
WGSEXP INT fsdord(INT fldi);
WGSEXP CHAR *fsdnan(INT fldi);
WGSEXP INT vfyadn(INT fldno, CHAR *answer);
WGSEXP CHAR *fsdrft(VOID);
WGSEXP VOID fsddsp(CHAR *templt);
WGSEXP INT injoth(VOID);
WGSEXP INT onsys(const CHAR *uid);
WGSEXP GBOOL uidxst(const CHAR *uid);
WGSEXP VOID prfmlt(INT msgnum, ...);
WGSEXP VOID *galmalloc(UINT size);
WGSEXP INT noalen(CHAR *stg);
WGSEXP CHAR *stzcpy(CHAR *dst, const CHAR *src, UINT num);
WGSEXP GBOOL samepatu(CHAR *sau1, CHAR *sau2, GBOOL exact);
WGSEXP const CHAR *ncedat(USHORT date);
WGSEXP const CHAR *nctime(USHORT time);
WGSEXP const CHAR *ncdatel(USHORT date);
WGSEXP CHAR *normspec(CHAR *dest, const CHAR *src);
WGSEXP LONG cnclon(VOID);
WGSEXP INT cncint(VOID);
WGSEXP INT endcnc(VOID);
WGSEXP VOID bgncnc(VOID);
WGSEXP VOID dfsthn(VOID);
WGSEXP VOID chkdft(CHAR c);
WGSEXP VOID condex(VOID);
WGSEXP INT register_module(struct module *mod);
WGSEXP INT tstcrd(LONG amt);
WGSEXP INT keynam(const CHAR *keyname);
WGSEXP CHAR *gmdnam(const char *mdfnam);
WGSEXP VOID clsmsg(HMCVFILE mbptr);
WGSEXP CHAR *fileparts(SHORT filpart, const CHAR *fullname, CHAR *dstbuf, SHORT dstsiz);
WGSEXP VOID setftu(VOID);
WGSEXP INT fileup(CHAR *fname, CHAR *prot, INT (*fuphdl)(INT fupcod));
WGSEXP INT ftgsbm(CHAR *prot);
WGSEXP INT ftgnew(VOID);
WGSEXP UCHAR morcnc(VOID);
WGSEXP CHAR *cncall(VOID);
WGSEXP CHAR *cncwrd(VOID);
WGSEXP UCHAR cncyesno(VOID);
WGSEXP UCHAR cncchr(VOID);
WGSEXP struct user *usroff(INT usrnum);
WGSEXP CHAR *getMsgBlk(INT msgnum);
WGSEXP VOID echon(VOID);
WGSEXP VOID rstrxf(VOID);
WGSEXP VOID byenow(INT msgnum, ...);
WGSEXP CHAR getdft(VOID);
WGSEXP VOID parsin(VOID);
WGSEXP INT hdluid(CHAR *stg);
WGSEXP VOID clrxrf(VOID);
WGSEXP VOID clrinp(VOID);
WGSEXP VOID injacr(VOID);
WGSEXP CHAR *vdaoff(INT unum);
WGSEXP VOID dclvda(INT size);
WGSEXP INT register_textvar(const char *name, CHAR *(*varrou)());
WGSEXP VOID howbuy(VOID);
WGSEXP INT haskey(const CHAR *lock);
WGSEXP INT register_pseudok(const CHAR *pskbeg, pseudoKeyFunc pskrou);
WGSEXP VOID clrprf(VOID);
WGSEXP VOID prfmsg(INT msgnum, ...);
WGSEXP VOID prf(const char *fmt, ...);
WGSEXP VOID outprf(INT usrnum);
WGSEXP VOID galfree(VOID *block);
WGSEXP CHAR *stpans(CHAR *str);
WGSEXP VOID padfld(CHAR *stg, INT len);
WGSEXP CHAR *getasc(INT msgnum);
WGSEXP CHAR *skpwht(const CHAR *cp);
WGSEXP CHAR *stlcat(CHAR *dst, const CHAR *src, UINT num);
WGSEXP CHAR *stlcpy(CHAR *dst, const CHAR *src, UINT num);
WGSEXP CHAR *spr(const CHAR *ctlstg, ...);
WGSEXP GBOOL samend(const CHAR *longs, const CHAR *ends);
WGSEXP GBOOL sameas(const CHAR *stg1, const CHAR *stg2);
WGSEXP HMCVFILE opnmsg(const char *mcvfil);
WGSEXP CHAR *rawmsg(INT msgnum);
WGSEXP VOID rstmbk(VOID);
WGSEXP VOID *alcmem(UINT size);
WGSEXP VOID *alcblok(USHORT qty, USHORT size);
WGSEXP VOID *ptrblok(VOID *bigptr, USHORT idx);
WGSEXP CHAR *strrpl(CHAR *str, CHAR och, CHAR nch);
WGSEXP CHAR *ul2as(ULONG ulongin);
WGSEXP GBOOL fnd1st(struct ffblk *fbptr, const CHAR *filspc, INT attr);
WGSEXP CHAR *fnmcse(CHAR *fname);
WGSEXP const CHAR *prntim(INT mode, USHORT time);
WGSEXP const CHAR *prndat(INT mode, USHORT date, CHAR sep);
WGSEXP const CHAR *prnday(USHORT date, INT size);
WGSEXP VOID setmbk(HMCVFILE mb);
WGSEXP INT numopt(INT msgnum, INT floor, INT ceiling);
WGSEXP GBOOL ynopt(INT msgnum);
WGSEXP CHAR *stgopt(INT msgnum);
WGSEXP CHAR *lastwd(CHAR *string);
WGSEXP VOID *alczer(UINT nbytes);
WGSEXP VOID *alcrsz(VOID *mptr, UINT oldsize, UINT newsize);
WGSEXP VOID catastro(const char *string, ...);
WGSEXP CHAR *l2as(LONG longin);

#define getmsg   getMsgBlk
#define samepat(sau1,sau2) samepatu((sau1),(sau2),TRUE)
#define malloc   galmalloc
#define free     galfree

#ifdef __cplusplus
}
#endif

#endif /* WGSERVER_H */
