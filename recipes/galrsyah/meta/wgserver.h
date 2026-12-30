/*
 * wgserver.h -- WGSERVER.EXE imports, structures, and API declarations for GALRSY.DLL
 *
 * All WGSERVER.EXE functions listed in THUNKS (cmp/analysis.txt) are called
 * through linker jmp [IAT] thunks and must be declared WITHOUT __declspec(dllimport).
 * All imported DATA globals must use extern __declspec(dllimport).
 *
 * Special case: WGSERVER!_clshead is a CODE export in WGSERVER.EXE (@340) that
 * csrsy.c reads directly via the thunk symbol `_clshead` (without dllimport),
 * whereas remsys.c/remsys2.c access `__imp__clshead` (with dllimport).
 */
#ifndef WGSERVER_H
#define WGSERVER_H

#include <stdio.h>
#include <time.h>

#ifdef __cplusplus
extern "C" {
#endif

#ifndef TRUE
#define TRUE        1
#define FALSE       0
#endif

#define SIDSIZ      5
#define AIDSIZ      9
#define UIDSIZ      30
#define PSWSIZ      10
#define NADSIZ      30
#define PHOSIZ      16
#define KEYSIZ      16
#define XMSGSZ      640
#define DATSIZ      9
#define AXSSIZ      7
#define SFXSIZ      40
#define MTXSIZ      400
#define INPSIZ      256
#define MNMSIZ      25
#define LGNSIZ      47
#define NUMGRPS     17
#define NCOMTY      8
#define NAGEBK      5
#define SEGMAX      24
#define TSLENG      17
#define TSHLEN      80
#define KLSTOF      30
#define GCMAXPTH    261
#define GCSTRPTH    261
#define GCMAXFNM    13

#define FA_DIREC    0x10

#define BACKGND     1
#define NORMAL      3
#define CRASH       5

#define STGLEN      ((unsigned short)0xFFFF)

typedef short GBOOL;

/* user usrcls codes */
#define VACANT      0
#define ONLINE      1
#define BBSPRV      2
#define SUPIPG      3
#define SUPLON      4
#define SUPLOF      5
#define ACTUSR      6

/* user runtime flag bit values */
#define NOINJO      0x00000001L
#define INJOIP      0x00000002L
#define BYEBYE      0x00000004L
#define NOHDWE      0x00000008L
#define OPCHAT      0x00000010L
#define ACTIVE      0x00000020L
#define MASTER      0x00000040L
#define IS2698      0x00000080L
#define NOZAP       0x00000100L
#define ISRIAL      0x00000200L
#define X2MAIN      0x00000400L
#define CONCEX      0x00000800L
#define ISX25       0x00001000L
#define NOGLOB      0x00002000L
#define INVISB      0x00004000L
#define ABOIP       0x00008000L
#define MONALL      0x00010000L
#define MONINP      0x00020000L

/* usracc flags */
#define HASMST      1
#define UNDAXS      2
#define SUSPEN      4
#define DELTAG      8
#define GOINVB      16

/* incusr() negative returns */
#define ISCURU      (-1)
#define UIDNGD      (-2)
#define INVSON      (-3)

/* reset-mode codes */
#define NORMRS      0
#define BUSYRS      'B'
#define NANSRS      'N'

/* fileparts() selector */
#define GCPART_PATH 0
#define GCPART_FNAM 1
#define GCPART_FILE 2
#define GCPART_EXTN 3
#define GCPART_DRVS 4

/* incusr / incusr codes */
#define HVCALL      0

/* rsysop flags */
#define CRTCLS      1
#define EDTCLS      2
#define EDTKYR      4

/* csrsy_mrq flags */
#define CSR_DIR     0x01
#define CSR_CPY     0x02
#define CSR_DEL     0x04
#define CSR_TYP     0x08
#define CSR_GET     0x10
#define CSR_PUT     0x20

struct flddef;
typedef struct msgblk *HMCVFILE;

#ifndef __BORLANDC__
struct ffblk {
    long           ff_reserved;
    long           ff_fsize;
    unsigned long  ff_attrib;
    unsigned short ff_ftime;
    unsigned short ff_fdate;
    char           ff_name[260];
};
#else
#include <dir.h>
#endif

typedef struct dfablk {
    long           posblk[32];
    char          *filnam;
    unsigned short reclen;
    char          *key;
    char          *data;
    short          lastkn;
    unsigned short keylns[SEGMAX];
    void          *flddefList[SEGMAX];
    unsigned short unpackKeySiz[SEGMAX];
} DFAFILE;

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

struct uidxrf {
    char xrfstg[16];
    char userid[UIDSIZ];
};

struct acclass {
    char           clname[KEYSIZ];
    char           nxtcls[4][KEYSIZ];
    short          limcal;
    short          limday;
    short          dftday;
    long           dbtlmt;
    short          fgvday;
    short          idlday;
    short          flags;
    long           seconds;
    unsigned short users;
    char           msgs[2][XMSGSZ];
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

struct sysvb2 {
    char           ky2[4];
    unsigned short matrix[NCOMTY][NAGEBK];
    short          nliniu[48];
    short          lstzer;
    long           x25kps;
    unsigned short x25ps;
    long           x25mbs;
    long           x25bs;
    unsigned long  numact;
    unsigned long  numfem;
    unsigned long  numcor;
    unsigned long  numans;
    unsigned long  paidpst;
    unsigned long  freepst;
    long           totcalls;
    short          lastmcu;
};

struct sysvb3 {
    char ky3[4];
    long secghr[NUMGRPS - 1][24];
    long crdghr[NUMGRPS - 1][24];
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

struct mdstats {
    char          mdname[MNMSIZ];
    unsigned long seconds;
    unsigned long creds;
};

typedef struct tagAUDFILE *HAUDFILE;

struct audEntry {
    char stamp[16];
    char brief[33];
    char channel[17];
    char detail[128];
};

struct audOldStyle {
    char stamp[14];
    char brief[33];
    char channel[8];
    char unused[12];
    char detail[65];
};

struct saunam {
    char sysid[SIDSIZ];
    char appid[AIDSIZ];
    char usrid[UIDSIZ];
    char flags;
    char suffix[SFXSIZ];
};

struct filinf {
    char           name[GCMAXFNM];
    unsigned short time;
    unsigned short date;
    long           size;
};

struct agent {
    char  appid[AIDSIZ];
    void (*read)(int direction, struct saunam *dpknam);
    void (*write)(struct saunam *dpknam, unsigned short length, void *value);
    void (*xferdone)(void);
    void (*abort)(void);
};

struct ftfscb {
    char           fname[13];
    char           isopen;
    unsigned short dosdat;
    unsigned short dostim;
    long           unxtim;
    long           estbyt;
    long           actbyt;
    long           maxbyt;
    long           actpak;
    long           acttck;
    long           garbag;
    long           tmouts;
    long           retrys;
    unsigned short stecnt;
    long           window;
    unsigned short paksiz;
    unsigned short tryfil;
    unsigned short actfil;
    int            state;
    unsigned short tckbyt;
    unsigned short tckstt;
    unsigned short tckfil;
    unsigned short tckact;
    char          *abwhy;
};

struct ftg {
    char  tagspc[TSLENG];
    char  flags;
    int (*tshndl)(int tshcod);
};

struct ftuser {
    void          *fp;
    void          *ftfpsp;
    char           flags;
    char           filid;
    int            numftg;
    struct ftg    *ftgptr;
    struct ftg     ftg;
    int            stchg;
    int            oubsiz;
    void         (*retrou)(void);
    int          (*fuphdl)(int fupcod);
    char           msgbuf[TSHLEN + 1];
    struct ffblk   fb;
    void          *fiep;
    int            savetags;
};

struct uidisp {
    char sing;
    char attrib;
    char labl[LGNSIZ];
};

struct rsysop {
    FILE          *sfp;
    FILE          *dfp;
    long           fpos;
    int            chan;
    int            rkilctr;
    int            flags;
    int            genctr;
    char           dftinp;
    struct usracc  acc;
    struct ffblk   dirblk;
    char           sfname[GCMAXPTH];
    char           dfname[GCMAXPTH];
    struct clstab *cltptr;
    union {
        char text[MTXSIZ];
        struct {
            char _rsy_txtpad[100];
            char uplnam[300];
        };
    };
};

struct csrsy_mrq {
    char          cmd[40];          /* +0x00 */
    unsigned long flags;            /* +0x28 */
    long          reqid;            /* +0x2C (also paid / srch_fld) */
    union {                         /* +0x30 */
        struct {
            char uid[UIDSIZ];       /* +0x30 */
            char tck[34];           /* +0x4E */
        } pst;
        struct {
            long  op;               /* +0x30 */
            long  rec;              /* +0x34 */
            char  key[256];         /* +0x38 */
        } srch;
        struct {
            short op;               /* +0x30 */
            short op_pad;           /* +0x32 */
            long  rec;              /* +0x34 */
            char  key[256];         /* +0x38 */
        } aud;
        struct {
            long         op;        /* +0x30 */
            long         bytes;     /* +0x34 */
            short        wild;      /* +0x38 */
            FILE        *sfp;       /* +0x3C */
            FILE        *dfp;       /* +0x40 */
            struct ffblk fb;        /* +0x44 (ff_name at +0x54) */
            char         path1[GCMAXPTH]; /* +0x158 */
            char         path2[GCMAXPTH]; /* +0x25D */
            char         path3[GCMAXPTH]; /* +0x362 */
            char         path4[GCMAXPTH]; /* +0x467 */
        } f;
    } u;
};

/* Imported DATA globals */
#define WGSDATA extern __declspec(dllimport)

WGSDATA int             greqid;
WGSDATA char           *rsptmp;
WGSDATA struct saunam  *namtmp;
WGSDATA char           *vdatmp;
WGSDATA char           *mrqptr;
WGSDATA char           *kysbuf;
WGSDATA struct usracc  *othuap;
WGSDATA struct uidxrf   uidxrf;
WGSDATA DFAFILE        *clsbb;
WGSDATA int           (*bgnedt)(int, char *, int, int, int (*)(int), int);
WGSDATA int           (*inedit)(int usn, int (*exipnt)(int));
WGSDATA int             detflg;
WGSDATA int             uisusn;
WGSDATA struct user    *othusp;
WGSDATA char            input[INPSIZ];
WGSDATA char           *margv[INPSIZ / 2];
WGSDATA char           *nxtcmd;
WGSDATA int             margc;
WGSDATA int             inplen;
WGSDATA int             status;
WGSDATA char           *vdaptr;
WGSDATA void          (*ntfysopr)(char *audrec);
WGSDATA int             outbsz;
WGSDATA int             chnemd;
WGSDATA int             rmtsys;
WGSDATA struct ftfscb  *ftfscb;
WGSDATA char           *ftfbuf;
WGSDATA char            tshmsg[TSHLEN + 1];
WGSDATA struct ftg     *ftgptr;
WGSDATA struct ftuser  *ftuptr;
WGSDATA int             vdasiz;
WGSDATA char            subvers[];
WGSDATA char            version[];
WGSDATA int            *channel;
WGSDATA HAUDFILE        hAuditTrail;
WGSDATA struct user    *usrptr;
WGSDATA int             othusn;
WGSDATA int             usrnum;
WGSDATA int             hichp1;
WGSDATA int             nterms;
WGSDATA int             sysload[];
WGSDATA char           *sysstg[];
WGSDATA void          (*shomal_hook)(void);
WGSDATA struct sysvb3   sv3;
WGSDATA struct sysvb2   sv2;
WGSDATA struct sysvbl   sv;
WGSDATA struct mdstats *mdstats;
WGSDATA int             nmods;
WGSDATA struct module **module;
WGSDATA char            msysid[SIDSIZ];
WGSDATA int             curdlls;
WGSDATA int             kilipg;
WGSDATA int             vispsw;
WGSDATA int            *rsmodes;
WGSDATA int             rsmode;
WGSDATA unsigned long   rsptim;
WGSDATA char           *sysstg[];
WGSDATA DFAFILE        *mnubb;
WGSDATA int             mnudnl;
WGSDATA DFAFILE        *accbb;
WGSDATA struct clstab  *clsptr;
WGSDATA unsigned short  dtrack;
WGSDATA struct usracc  *usaptr;
WGSDATA struct flddef   shortsFDA[];
WGSDATA int             rsetop;
WGSDATA int             kilctr;
WGSDATA int             kilsrc;
WGSDATA int             errcod;
WGSDATA int             namdft, safpsw, pfnlvl;
WGSDATA void            (*setpfn)(char *);
WGSDATA int             minuid;
WGSDATA int             minpwd;
WGSDATA struct uidisp  *uidarr;
WGSDATA struct dfablk  *xrfbb;

struct xrfrec {
    char key[16];
    char userid[UIDSIZ];
};

#ifdef CSRSY_NO_IMPORT_CLSHEAD
extern struct clstab *clshead;
#else
WGSDATA struct clstab *clshead;
#endif

/* Thunked WGSERVER.EXE functions (NO __declspec(dllimport)) */
short          setFileTm(const char *fname, unsigned short dtim, unsigned short ddat);
short          setFileGMT(const char *fname, unsigned long gmt70);
unsigned long  getFileGMT(const char *fname);
long           dskfre(const char *path);
short          fnd1st(struct ffblk *fbptr, const char *filspc, int attr);
short          fndnxt(struct ffblk *fbptr);
short          isdir(const char *dname);
short          fndfile(struct ffblk *fb, const char *fname, int attr);
char          *normspec(char *dest, const char *src);
short          rsvnam(const char *name);
FILE          *gcfsopen(const char *filename, const char *mode, unsigned short shflag);
unsigned short today(void);
unsigned short now(void);
const char    *ncdate(unsigned short date);
const char    *ncdatel(unsigned short date);
const char    *nctime(unsigned short time);
unsigned short dcdate(const char *datstr);
unsigned short cofdat(unsigned short date);
short          ynopt(int msgnum);
char          *stgopt(int msgnum);
DFAFILE       *dfaOpen(const char *filnam, unsigned short maxlen, const char *owner);
void           dfaMode(short mode);
void           galfree(void *p);
void           rstmbk(void);
short          uidxst(const char *uid);
short          isfile(const char *fn);
void           dfaSetBlk(struct dfablk *bbptr);
void           dfaRstBlk(void);
short          dfaAcqLock(void *recptr, const void *key, short keynum, unsigned short obtopt, unsigned short loktyp);
short          dfaAcqAbsLock(void *recptr, long abspos, short keynum, unsigned short loktyp);
short          dfaQuery(const void *key, short keynum, unsigned short op);
short          dfaQueryNP(unsigned short op);
void           dfaUpdate(void *recptr);
long           dfaAbs(void);
void           dfaGetAbsLock(void *recptr, long abspos, short keynum, unsigned short loktyp);
short          dfaStepLock(void *recptr, unsigned short stpopt, unsigned short loktyp);
void           dfaClose(struct dfablk *dfap);
unsigned long  audfNumRecs(HAUDFILE haud);
int            audfReadOldStyle(HAUDFILE haud, unsigned long recNum, struct audOldStyle *buf, size_t bufSiz);
int            audfReadEntry(HAUDFILE haud, unsigned long recNum, void *buf, size_t bufSiz);
void           sDecodeDTDOS(const void *dt, unsigned short *dat, unsigned short *tim);
char          *strBirthdate(const char *s);
int            okbday(const char *s);
char          *prntim(int format, unsigned short t);
char          *prndat(int format, unsigned short d, int flags);
short          getShortName(char *shortPath, const char *longPath, int maxsiz);
char          *stzcat(char *dst, const char *src, unsigned int num);
void           strrpl(char *s, char from, char to);
void           getgen(void *record,const char *name);
WGSDATA char **languages;
WGSDATA int nlingo;
char *firstwd(char *);
char *nextwd();
short validig(char);
void           setgen(void *record);
char          *depad(char *s);
char          *stripb(char *s);
short          allhex(const char *s);
short          alldgs(const char *s);
int            hexval(char c);
char           hexdig(int v);
int            findstg(char *stg, char *body);
char          *l2as(long longin);
char          *ul2as(unsigned long longin);
short          sameas(const char *stg1, const char *stg2);
short          sameto(const char *shorts, const char *longs);
short          samend(const char *longs, const char *ends);
char          *spr(const char *ctlstg, ...);
char          *stlcpy(char *dst, const char *src, unsigned int num);
char          *stlcat(char *dst, const char *src, unsigned int num);
char          *skpwht(const char *cp);
char          *skptwht(const char *cp);
char          *skpwrd(char *cp);
char          *itemidx(const char *ctlstg, int index);
struct usracc *uacoff(int unum);
struct clstab *fndcls(const char *clsname);
void           swtcls(struct usracc *uacc, int makprm, const char *clsnam, int dest, int days);
int            addcrd(char *keyuid, const char *tckstg, int real);
int            saycrd(const char *tckstg, int real);
void           xltctls(char *txtbuf);
int            usridx(int chan);
void           dclvda(int size);
int            onsysn(const char *uid, int invis);
void           prepff(void);
void           curusr(int uno);
int            incusr(int unum, int iginv, int inccur);
void           kilchn(int num);
struct user   *usroff(int unum);
char          *dbytes(unsigned long bytes);
void           shocst(const char *brief, const char *detail, ...);
void           fupkil(void);
void           snd2ch(int chan, char *text);
void           snd2al(char *text);
short          isRunAsService(void);
short          hasaxs(struct usracc *uap, int cmd);
short          samepatu(char *sau1, char *sau2, int exact);
void           writegdp(struct saunam *name, unsigned short length, void *value, struct flddef *fda);
void           register_agent(struct agent *agdptr);
void           curreq(int reqid);
short          ismyreq(int reqid, char *appid);
void           ok2write(char *filespec);
short          qroom(int chan, int priority);
void           dclmrq(int minsiz);
char          *mrqoff(int reqid);
void           cycleme(void (*cycaddr)(void));
void           rsp2read(struct saunam *name, unsigned short length, void *value, struct flddef *fda);
void           rsp2write(int ok, unsigned short length, void *data, struct flddef *fda);
void           senddpk(int chan, char *dstapp, int priority, struct saunam *dpknam, unsigned short length, void *value, struct flddef *fda);
short          stdchk(char *key);
void           rejectreq(void);
void           r2rgdp(int direction, struct saunam *dpknam);
char          *cnvs2d(struct saunam *saunam);
char          *stp4cs(char *buf);
char          *fileparts(short filpart, const char *fullname, char *dstbuf, short dstsiz);
char          *fnmcse(char *fname);
HMCVFILE       opnmsg(const char *mcvfil);
void           setmbk(HMCVFILE mb);
void           dfaGetLock(void *recptr, const void *key, short keynum, unsigned short getopt, unsigned short loktyp);
void           dfaUpdate(void *recptr);
void          *alcmem(unsigned int size);
void           catastro(const char *fmt, ...);
char          *stzcpy(char *dst, const char *src, unsigned int num);
void           outprf(int usrnum);
void           prf(const char *fmt, ...);
void           prfmsg(int msgnum, ...);
void           clrprf(void);
char          *gmdnam(const char *mdfnam);
void           nkyrec(const char *uid);
int            getlst(const char *uid, char *buffer);
int            givkey(const char *uid, char *keylist);
void           rmvkey(const char *uid, char *keylist);
int            keynam(const char *keyname);
void           dlkeys(const char *uid);
void           axschg(const char *uid);
int            crtclass(struct acclass *cptr);
int            namacls(char *clsname);
void           dltcls(struct clstab *tabptr);
void           cpykey(char *dest, const char *src);
int            delacct(const char *userid);
void           begin_polling(int unum, void (*rouptr)(void));
void           stop_polling(int unum);
int            register_module(struct module *mod);
char          *vdaoff(int unum);
void           injacr(void);
void           clrxrf(void);
int            hdluid(char *stg);
int            onbbs(const char *uid, int invis);
void           parsin(void);
void           chkdft(char c);
void           rstchn(void);
void           dfsthn(void);
void           loscar(void);
int            opfile(char *filnam);
int            rdfile(void);
void           shwusr(struct usracc *uaptr);
void           bgncnc(void);
int            endcnc(void);
char           cncchr(void);
int            cncint(void);
long           cnclon(void);
char          *cncuid(int flags);
char           cncyesno(void);
char          *cncwrd(void);
char          *cncall(void);
char           morcnc(void);
int            cnchex(void);
char          *cncnum(int maxd);
void           emuchn(int chn2em);
void           lvchat(void);
void           entcht(void);
int            ftgnew(void);
int            ftgsbm(char *prot);
void           fileup(char *fname, char *prot, int (*fuphdl)(int fupcod));
int            copyuser(char *olduid, char *newuid, int zero, struct usracc *uap);
short          isvalds(char c);
void           clsmsg(HMCVFILE mbptr);
void           rtkick(int delay, void (*dstrou)(void));
void           clrmlt(void);
void           prfmlt(int msgnum, ...);
void           condex(void);
char           getdft(void);
void           echon(void);
int            injoth(void);
void           hupall(void);

#define dfaAcqEQ(r, k, n)       dfaAcqLock((r), (k), (n), 5, 0)
#define dfaGetEQ(r, k, n)       dfaGetLock((r), (k), (n), 5, 0)
#define dfaGetAbs(r, p, k)      dfaGetAbsLock((r), (p), (k), 0)
#define dfaStepLO(recp)         dfaStepLock((recp), 33, 0)
#define dfaStepNX(recp)         dfaStepLock((recp), 24, 0)
#define dfaStepPR(recp)         dfaStepLock((recp), 35, 0)
#define dfaStepHI(recp)         dfaStepLock((recp), 34, 0)

#define samepat(sau1, sau2)     samepatu((sau1), (sau2), TRUE)
#define samepato(s, l)          samepatu((s), (l), FALSE)

#define rsyptr                  ((struct rsysop *)vdaptr)
#define remoff(u)               ((struct rsysop *)vdaoff(u))

#ifdef __cplusplus
}
#endif

#endif /* WGSERVER_H */
