/*
 * galmsg_int.h -- Internal declarations, recovered per-user structures,
 *                 shared globals, and module function prototypes for GALMSG.DLL.
 */
#ifndef GALMSG_INT_H
#define GALMSG_INT_H

#include "wgserver.h"
#include "galgsbl.h"
#include "galme.h"
#undef LSTCHG
#undef CHGFWD
#include "galtext.h"
#include "galchdir.h"
#include "galmsg.h"

/* Flags stored in msgusr->flags1 (+0x168) */
#define MU1_ATT      0x0002
#define MU1_RRR      0x0004
#define MU1_PRI      0x0008
#define MU1_CC       0x0040
#define MU1_REFATT   0x0080
#define MU1_UPDOK    0x0200
#define MU1_REPLY    0x0400

/* Flags stored in msgusr->flags2 (+0x16A) */
#define MU2_CONCMD   0x0001
#define MU2_CNCMOD   0x0002
#define MU2_QUIET    0x0010
#define MU2_BTK      0x0020
#define MU2_DIST     0x0040
#define MU2_CC       0x0080
#define MU2_SPIN     0x0100
#define MU2_MORE     0x0800

/* Flags stored in usrflg[usrnum] */
#define UF_EMAIL     0x0001
#define UF_EDIT      0x0002
#define UF_XFER      0x0004

typedef void  (*quoter_t)(const struct message *msg, char *txt, unsigned int len);
typedef char *(*ccadder_t)(char *txt, const char *cc, const char *to);

struct btk_entry {
    unsigned short forum;
    long           msgid;
};

struct msgusr {
    short            fld0;         /* +0x000: spinner index / autologoff / count */
    short            pad002;       /* +0x002 */
    int              sav_state;    /* +0x004: saved usrptr->state */
    long             fwd_msgid;    /* +0x008 */
    long             cpy_msgid;    /* +0x00C */
    long             dist_msgid;   /* +0x010 */
    short            fld14;        /* +0x014 */
    short            pad016;       /* +0x016 */
    char            *remtxt;       /* +0x018 */
    unsigned char    btk_idx;      /* +0x01C */
    struct btk_entry btk[5];       /* +0x020 */
    union {
        char raw[256];
        struct {
            char lstnam[DLNMSZ];
            char lstkey[KEYSIZ];
        } sl;
    } u48;                         /* +0x048 */
    long             attbytes;     /* +0x148 */
    short            ccnt;         /* +0x14C */
    short            pad14E;       /* +0x14E */
    char            *cclist;       /* +0x150 */
    int              fld154;       /* +0x154 */
    unsigned short   cclen;        /* +0x158 */
    unsigned short   edtrem;       /* +0x15A */
    void            *fld15C;       /* +0x15C */
    void            *fld160;       /* +0x160 */
    int              fld164;       /* +0x164 */
    short            flags1;       /* +0x168 */
    short            flags2;       /* +0x16A */
    short            pad16C;       /* +0x16C */
    char             dftchr;       /* +0x16E */
    short            curfor;       /* +0x170 */
    char             concmd[130];  /* +0x172 */
    void           (*retfn)(short);/* +0x1F4 */
    GBOOL          (*morefn)(void);/* +0x1F8 */
    char             gmework[GMEWRKSZ]; /* +0x1FC */
    char             extrawrk[0x108];   /* +0x7FC */
    union {                        /* +0x904 */
        char raw[0x4004];
        struct {
            char attpth[0x108];    /* +0x904 */
            struct message curmsg; /* +0xA0C */
            char msgtxt[1];        /* +0xCAC */
        } m;
        struct {
            struct fordsk fdsk;    /* +0x904 */
            char desc[1];          /* +0xBAC */
        } f;
        struct fordef  fdef;       /* +0x904 */
        struct qikdat  qik;        /* +0x904 */
        struct foracc  cfg;        /* +0x904 */
    } u;
};

struct csreq {
    char            step;          /* +0x00 */
    unsigned char   flags;         /* +0x01 */
    int             areahdl;       /* +0x04 */
    FILE           *srcfp;         /* +0x08 */
    FILE           *dstfp;         /* +0x0C */
    struct saunam   dpknam;        /* +0x10 */
    union {                        /* +0x68 */
        char gmework[GMEWRKSZ];
        char tagspc[TSLENG];
        struct {
            int            reqid;        /* +0x68 */
            unsigned short ftime;        /* +0x6C */
            unsigned short fdate;        /* +0x6E */
            char           filnam[264];  /* +0x70 */
        } att;
        char forinf[FORNSZ];             /* +0x68 */
        struct {
            unsigned short curgrp;       /* +0x68 */
            char           curkey[16];   /* +0x6A */
            char           path[320];    /* +0x7A */
            int            depth;        /* +0x1BC */
            unsigned short grpstk[20];   /* +0x1C0 */
        } grp;
    } u;
};

struct cs_grpinf {
    unsigned short grpid;
    unsigned short parid;
    char           name[15];
    char           topic[50];
    char           key[15];
    short          flags;
    short          nforums;
    unsigned short forarr[1];
};

struct cs_foracc {
    short          flags;
    char           dftfor[15];
    short          maxqsf;
    long           maxlen;
    short          csmaxcc;
    short          maxgrpfor;
    char           fmgrapid[8];
};

struct cs_forinfo {
    unsigned short forum;
    char           access;
    char           topic[TPCSIZ];
};

struct cs_forcrt {
    short          dfnpv;
    short          dfprv;
    short          mxnpv;
    short          msglif;
    short          chgmsg;
    short          chgrdm;
    short          chgatt;
    short          chgadl;
    short          chgupk;
    short          chgdpk;
    short          ccr;
    short          pfnlvl;
    unsigned long  seqid;
    short          necho;
    char           data[1];
};

struct cs_fordet {
    unsigned short forum;
    long           nthrs;
    long           nmsgs;
    long           nfiles;
    long           nw4app;
    short          dfnpv;
    short          dfprv;
    short          mxnpv;
    short          msglif;
    short          chgmsg;
    short          chgrdm;
    short          chgatt;
    short          chgadl;
    short          chgupk;
    short          chgdpk;
    short          ccr;
    short          pfnlvl;
    double         crdate;
    short          necho;
    unsigned long  seqid;
    char           data[1];
};

struct cs_for_thr {
    short          nmsgs;
    char           topic[TPCSIZ];
};

struct cs_area {
    union {
        struct {
            char            attpth[264]; /* +0x000 */
            char           *cclist;      /* +0x108 */
            long            sv_msgid;    /* +0x10C */
            struct message  curmsg;      /* +0x110 */
            char            msgtxt[1];   /* +0x3B0 */
        } m;
        struct forgrp fgrp;
        struct fordsk fdsk;
        char          raw[0x4002];
    } u;
};

struct cs_err {
    short idx;
    short code;
};

struct cs_msg_req {
    unsigned short pad0;
    unsigned short forum;
    long           msgid;
    struct globid  gmid;
    long           thrid;
    char           attname[12];
    short          flags;
    char           data[1];
};

struct cs_msg_rsp {
    unsigned short forum;
    char           access;
    char           fornm[15];
    long           msgid;
    struct globid  gmid;
    long           thrid;
    char           attname[12];
    double         crdate;
    struct globid  rplto;
    short          nrpl;
    unsigned short flags;
    char           data[1];
};

/* Shared globals across modules */
extern struct msgusr    *msgusr;
extern struct otscan   **scnptr;

extern HMCVFILE          galmsg_mbk;
extern struct ffblk      ff_blk;
extern struct qscfg     *curqsc;
extern short            *usrflg;
extern struct message   *curmsg;
extern char             *msgtxt;
extern char             *attfil;
extern char             *abvcmt;
extern char             *blwcmt;
extern GBOOL             alwcpy;
extern short             nscnpool;
extern int               for_stt;
extern int               eml_stt;
extern short             ccmax;
extern void             *curgme;
extern struct qikdat    *curqik;
extern struct fordef    *curfdef;
extern struct fordsk    *curfdsk;
extern char             *curdsc;
extern char             *msgatr;
extern char             *curech;
extern GBOOL             cb4hdr;
extern char             *tagkey;
extern short             cmt_overhead;
extern int               sav_txtlen;

extern struct cs_area   *cs_area;
extern struct csreq     *cs_req;
extern int               cs_pool;
extern int               csmaxcc;

extern struct flddef     gmid_fda[];
extern struct flddef     cs_msg_req_fda[];
extern struct flddef     cs_msg_rsp_fda[];
extern struct flddef     cs_err_fda[];

/* Exported functions (galmsg.def) */
void     init__galmsg(void);
void     initwc__galmsg(void);
ccadder_t setccadder(ccadder_t newfn);
quoter_t setquoter(quoter_t newfn);

/* galmsg_init.c */
char            *lf2cr(char *txt);
GBOOL            rrgnot(const char *uid);
struct otscan   *rsvscan(int chn);
void             unrscan(int chn);
GBOOL            valfdfnam(const char *fname);
GBOOL            wrtnot(const char *uid, const struct message *msg);

/* galmsg_util.c */
void     addcmt(void);
char    *adrfld(char *src, char *dst, short minlen);
const char *anpstr(short val, short m1, short m2);
GBOOL    ccok(void);
void     ccopyr(void);
void     cdelm(void);
void     cfhlp(void);
char    *cfortvar(void);
void     cfwdr(void);
void     cgetnear(void);
void     cgetprev(void);
void     cgetprnt(void);
void     chkcyc(void);
void     spin(void);
void     cmarkoff(void);
void     cmodr(void);
SHORT    cmtdone(SHORT flags);
void     cnotify(short sts);
void     comment(void (*fn)(short));
void     copyit(void (*fn)(short));
void     creget(void);
void     cxmtxt(void);
void     cycall(void);
void     cygetnext(void);
char    *datlin(unsigned short dt, unsigned short tm);
void     deletem(void (*fn)(short));
char    *dftadcc(char *txt, const char *cc, const char *to);
void     dftquo(const struct message *msg, char *txt, unsigned int len);
void     docyc(short lock);
SHORT    edtdone(SHORT flags);
GBOOL    efcflck(void *wrk, unsigned short forum, long msgid);
int      efdnhl(int tshcod);
void     efdnload(void (*fn)(short));
GBOOL    efimr(long msgid);
int      efuphl(int fupcod);
void     errhlp(int msg1, int msg2);
void     fnotify(short sts);
GBOOL    foppkey(int unum, const char *lock);
void     fwdcpycb(int evt, int arg);
void     fwdit(void (*fn)(short));
void     getnear(short forum, void (*fn)(short));
void     getnext(void (*fn)(short));
void     getprev(void (*fn)(short));
void     getprnt(void (*fn)(short));
void     goedit(int edit_flags);
void     gostt(int msgnum);
void     iniaa(void);
void     lister(void);
void     markoff(void (*fn)(short));
SHORT    meddone(SHORT flags);
GBOOL    pfnwrn(void);
void     reget(void (*fn)(short));
void     replyr(void);
const char *rmodstr(short val, short mask);
void     rstcnc(void);
void     scmtpmt(void);
void     sdlnow(void (*fn)(short));
void     sender(void);
void     sendit(void);
void     sendone(short sts);
void     setmeup(void);
void     shopwm(void);
void     slofwait(void);
void     snamatt(void);
void     spostwrt(void);
GBOOL    srchipg(void);
void     startlst(GBOOL (*more)(void), void (*ret)(short));
void     startmod(void (*fn)(short));
void     startrpl(void (*fn)(short));
void     startwrt(void (*fn)(short));
void     sumams(int msgnum, const struct message *msg);
void     susequo(void);
void     swhotocc(void);
void     wnotify(short sts);
void     wrthlp(void);
void     wrtprg(int evt, int arg);
void     xmtdone(short sts);
void     xmtext(void (*fn)(short));
const char *ynstr(short val, short mask);

/* Cross-module entry points used by util / init / other modules */
extern struct module     eml_mod;
extern struct module     for_mod;

/* galmsg_eml.c */
GBOOL    emllon(VOID);
GBOOL    emlinp(VOID);
VOID     emlsts(VOID);
VOID     emlhup(VOID);
VOID     emlsht(VOID);
void     btdone(short sts);
void     btodone(short sts);
void     btxdone(short sts);
void     chk4new(short sts);
void     ckinbox(short sts);
void     ckoutbox(short sts);
void     deldone(short sts);
void     dsetprf(int msgnum);
void     eccdone(short sts);
void     ecpdone(short sts);
void     edldone(short sts);
void     edndone(short sts);
void     efcdone(short sts);
void     efwdone(short sts);
void     emarkrd(short sts);
void     emddone(short sts);
void     emrkdone(short sts);
void     entrthr(void);
void     erdone(short sts);
void     eslstd(short sts);
GBOOL    eslstr(void);
void     esndone(short sts);
CHAR    *esystv(void);
void     exithr(void);
void     get4mod(short sts);
void     gordstt(void);
void     goscan(short sts);
void     goscstt(void);
void     gqikpmt(void);
void     gspecfn(void);
void     gspecfs(void);
void     iniaaeml(void);
void     moddone(short sts);
void     nocscn(short sts);
void     nocscp(short sts);
void     nxtscn(short sts);
void     prvscn(short sts);
void     retmain(void);
void     scan(void);
void     seforop(void);
void     semainm(void);
void     sentfwd(void);
void     seread(void);
void     sescan(void);
void     sewhoto(void);
void     showqik(const struct qikdat *q);
GBOOL    startat(short flg, int hlpmsg);
void     startcpy(const char *to);
void     startfwd(const char *to);
void     syslstd(short sts);
GBOOL    syslstr(void);
void     thrprnt(short sts);
void     valrpl(unsigned short forum);
void     wlstd(short sts);
GBOOL    wlstl(void);

/* galmsg_for.c */
GBOOL    forinp(VOID);
VOID     forsts(VOID);
VOID     forhup(VOID);

/* galmsg_forcfg.c */
extern GBOOL fortlc;
extern char *fsdtpl;
GBOOL       alcfsdc(void);
void        authop(UCHAR ch, int hlpmsg);
void        ccrtfor(void);
void        cedtfor(void);
void        fchk4new(short sts);
void        cinifor(void);
void        clrots(void);
void        cshowhlp(void);
const char *curfnm(void);
const char *curftpc(void);
void        fdeldone(short sts);
GBOOL       dnldok(unsigned short forum);
void        edfhlp(char *topic);
SHORT       efhdone(SHORT code);
void        fentrthr(void);
void        fexithr(void);
void        faccnot(unsigned short forum, char *uid);
void        fccdone(short sts);
void        fcpdone(short sts);
void        fcrtdun(short save);
void        fcrtprp(int tmpmsg, int amode);
int         fcrtvfy(int fldno, char *answer);
void        fdldone(short sts);
void        fdndone(short sts);
void        fedtdun(int save);
void        fedtprp(int tmpmsg, int amode);
int         fedtvfy(int fldno, char *answer);
void        ffcdone(short sts);
void        ffwdone(short sts);
void        fgtnear(unsigned short forum, void (*fn)(short));
void        fgtprev(void (*fn)(short));
void        fgtnext(void (*fn)(short));
void        flstd(short sts);
GBOOL       flstr(void);
void        fmarkrd(short sts);
void        fmddone(short sts);
void        fmrkdone(short sts);
void        forerr(int msgnum);
void        frdone(short sts);
void        fsdcrt(void);
void        fsndone(short sts);
void        gedtfor(void);
void        fget4mod(short sts);
void        gfmain(GBOOL shrt);
void        gfoprdst(void);
void        fgordstt(void);
void        fgoscan(short sts);
void        fgoscstt(void);
void        hdlleav(void);
void        hdlprev(void);
void        hdlnext(void);
void        iniaafor(void);
GBOOL       isauth(void);
void        joinfor(unsigned short forum);
void        jumpto(long msgid);
void        listcbk(int evt, int arg);
void        listecho(void);
void        listfor(int ret_state);
void        lstmrkd(short sts);
void        lstxtd(short sts);
void        fmoddone(short sts);
void        fnocscn(short sts);
void        fnocscp(short sts);
void        nunapv(short sts);
void        nxtmil(void);
void        fnxtscn(short sts);
void        otfld(short sts);
GBOOL       otflr(void);
const char *pflstr(short lvl);
const char *chcred(int chg);
void        fprvscn(short sts);
void        punapv(short sts);
void        fretmain(void);
void        fscan(void);
void        scancbk(int evt, int arg);
void        sedtform(void);
void        sfmainm(void);
void        sforto(void);
void        sforuid(void);
void        sfread(void);
void        shwhlp2(short sts);
void        swhatfor(void);
GBOOL       fstartat(GBOOL newflg, int hlpmsg);
void        startscn(void);
void        stmsglst(void);
void        swhocpy(void);
void        swhofwd(void);
void        fthrprnt(short sts);
void        vwotsf(int ret_state);
void        vwqsf(void);
char       *csaddcmt(char *buf, const char *src, char *txt);

/* galmsg_cs.c */
void     ccpyatt(void);
void     ccscpyit(void);
void     ccsfwdit(void);
char    *chrcat(char *s, char ch);
void     crd4att(void);
void     crd4cpy(void);
void     crd4fwd(void);
GBOOL    cscflchk(void *wrk, unsigned short forum, long msgid);
void     cscopy(struct saunam *dpk, char *txt);
void     cscpyit(void);
void     csefcon(void);
void     csefdisc(void);
void     csfwd(struct saunam *dpk, char *txt);
void     csfwdit(void);
void     csndnew(void);
void     csndrpl(void);
void     cssetup(void);
void     cswrtcbk(int evt, int arg);
void     cswrtup(void);
void     dowrite(GBOOL is_rpl);
void     efcurreq(int reqid);
void     gcclst(struct saunam *dpk, char *cclist);
void     getlex(struct saunam *dpk);
GBOOL    hdlatt(void);
void     inics(void);
unsigned int iotck(void);
char    *longstr(unsigned long val);
struct cs_msg_rsp *msg2dpk(struct message *msg, char *txt, struct cs_msg_rsp *rsp, GBOOL inc_txt);
GBOOL    ndpk2msg(struct cs_msg_req *req, struct message *msg, char *txt, char *attpth);
GBOOL    pfnerr(char *stg, unsigned short forum);
void     rd4att(void);
void     rd4cpy(void);
void     rd4fwd(void);
short    readir(int step, void *wrk, struct message *msg, char *txt);
void     rejcfwd(long rc);
void     rejwrt(struct cs_err *err);
GBOOL    rsvwrtb(void);
void     sndnew(void);
void     sndrpl(void);
void     startsnd(void);
void     uladone(void);
void     uplabt(void);
void     uplatt(struct saunam *dpk, struct filinf *finf);
GBOOL    valtpc(const char *s);
void     vdamsg(void);
void     wrtabt(void);
void     wrtnew(struct saunam *dpk, struct cs_msg_req *req);
void     wrtrpl(struct saunam *dpk, struct cs_msg_req *req);

/* galmsg_cseml.c */
void     eread(int direction, struct saunam *dpk);
void     ewrite(struct saunam *dpk, unsigned short len, void *val);
void     exdone(void);
void     eabort(void);
void     cdetail(int dir, struct saunam *dpk, GBOOL sysflag);
void     cfindnew(void);
void     clretag(long msgid);
void     cmrkoff(void);
void     crdbktk(void);
void     creademl(void);
void     crsvrdbuf(void);
void     cseanno(void);
short    emsgacc(void);
void     ersp2rd(void);
void     fillcdet(char *buf, short idx, const struct expinfo *einfo);
void     findnew(void);
void     goread(char step, struct saunam *dpk, unsigned char flags);
void     inicseml(void);
void     mrkoff(void);
void     rd4ainf(void);
void     rdbktk(void);
void     reademl(void);
void     rsvrdbuf(void);


/* galmsg_csfor.c */
void     fordisc(void);
void     inicsfor(void);
GBOOL    cpynot(const char *uid);
GBOOL    fwdnot(const char *uid);

#endif /* GALMSG_INT_H */
