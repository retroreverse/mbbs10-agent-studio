/*
 * galme.h -- Public API, message constants, structs, data exports, and function
 *            prototypes for GALME.DLL (MajorBBS Message Engine).
 *
 * All 245 exported functions are called via link-time thunks (no dllimport).
 * All 44 exported DATA variables use __declspec(dllimport) for consumers.
 */
#ifndef GALME_H
#define GALME_H

#include "wgserver.h"

#ifdef __cplusplus
extern "C" {
#endif

/*--------------------------------------------------------------------------*/
/* Message-number definitions derived from "galme.msg"                      */
/*--------------------------------------------------------------------------*/
#define EMLKEY      1
#define EMSCHG      2
#define EATKEY      3
#define EATCHG      4
#define EPKCHG      5
#define RRRKEY      6
#define RRRCHG      7
#define PRIKEY      8
#define PRICHG      9
#define QIKKEY     10
#define MASSKY     11
#define LSTCHG     12
#define EDSTKY     13
#define CHGFWD     14
#define EMRCHG     15
#define EDACHG     16
#define EDKCHG     17
#define FORCCR     18
#define FMSCHG     19
#define FMRCHG     20
#define FULCHG     21
#define FKUCHG     22
#define FDLCHG     23
#define FKDCHG     24
#define FOPMFD     25
#define FORPRV     26
#define FORSYS     27
#define MSGSIZ     29
#define EMLDPTH    30
#define EMLDPTH2   31
#define DLSTPTH    32
#define DFCARP     33
#define DFLONP     34
#define DFFORP     35
#define DFQUOP     36
#define DFBRWP     37
#define DFCMTP     38
#define ESYSUID    39
#define EMLLIF     40
#define AUTQSC     41
#define SUPU2S     42
#define NUEMTO     43
#define NUEMTP     44
#define NUEMHD     45
#define NEWUEM     46
#define SUPE2U     47
#define E2UFRM     48
#define E2UTPC     49
#define E2UTXT     50
#define E2UATT     51
#define E2UANM     52
#define E2URRR     53
#define ALWEAT     54
#define ALWRRR     55
#define ALWPRI     56
#define EWRAUD     57
#define EUPAUD     58
#define ERDAUD     59
#define EDNAUD     60
#define EDAAUD     61
#define FWRAUD     62
#define FUPAUD     63
#define FRDAUD     64
#define FDNAUD     65
#define FDAAUD     66
#define FCRTAUD    67
#define FMODAUD    68
#define FDELAUD    69
#define GCRTAUD    70
#define GMODAUD    71
#define GDELAUD    72
#define MAXQSF2    73
#define FORLIF     74
#define DFTFOR     75
#define DSTDLY     76
#define STRXCK     77
#define CFMSGS     78
#define BGMCUP     79
#define BGMDLY     80
#define CFFORS     81
#define MAXFGRP    82
#define GRPNMEM    83
#define GPUID      84
#define GPTPC      85
#define GPNOTI     86
#define RRTPC      88
#define RRTEXT     89
#define SCNHDR     90

/*--------------------------------------------------------------------------*/
/* General GME constants                                                    */
/*--------------------------------------------------------------------------*/
#define GMEWRKSZ   1536
#define FORNSZ     16
#define MAXADR     256
#define TPCSIZ     51
#define HSTSIZ     57
#define MAXSKWD    80
#define MAXNQSF    2400
#define MAXQSR     qsrlen(MAXNQSF)
#define MAXGRPF    1000
#define DLNMSZ     10
#define MINLCH     0
#define MAXLCH     32000
#define MAXBLK     65530U
#define BIGBLK     256
#define SMLBLK     16
#define MAXPARSZ   (MAXBLK / sizeof(void *))

#define MAXGMERQ   65535L
#define MAXBTV     5
#define EMLID      0U
#define ROOTGRP    0U
#define FIRSTM     0L
#define LASTM      0x7FFFFFFFL
#define FORIDC     '/'
#define NOIDX      (-1)
#define ALLINF     "** ALL **"

#define PFXSIZ     4
#define EXPNSZ     16
#define EXPDSZ     51
#define MAXQIK     40

/*--------------------------------------------------------------------------*/
/* Export / import visibility macros                                        */
/*--------------------------------------------------------------------------*/
#define GMEEXP
#ifdef BUILDING_GALME
#define GMEEXPV(decl)      extern decl
#define GMEEXPF(ret, name) extern ret (*name)
#else
#define GMEEXPV(decl)      extern __declspec(dllimport) decl
#define GMEEXPF(ret, name) extern __declspec(dllimport) ret (*name)
#endif

/*--------------------------------------------------------------------------*/
/* Quickscan & configuration structures                                     */
/*--------------------------------------------------------------------------*/
struct qscfg {
    char           userid[UIDSIZ];
    char           fwdee[MAXADR];
    unsigned short fwdate;
    char           kwds[MAXSKWD];
    unsigned short curfor;
    short          nforums;
    short          flags;
    long           stmsg;
    char           accmsg[1];
};

/* qscfg->flags bit definitions */
#define CLARPL     0x0001
#define GORTIN     0x0002
#define P4NEWM     0x0004
#define FORUM2     0x0008
#define ALWQUO     0x0010
#define MSGQUO     0x0020
#define USRSET     0x0040
#define QWKATT     0x0080
#define CMBHDR     0x0100
#define NEWMSG     0x0200
#define WATONL     0x0400
#define TOMEONL    0x0800
#define FRMEONL    0x1000
#define ALWCMT     0x2000
#define CFWCMT     0x4000

GMEEXPV(int qssiz);
GMEEXPV(int _maxqsf);
#define MAXQSF _maxqsf

typedef unsigned long GMEUSERHANDLE;

/* Message reading sequence codes */
#define ESQTOU     1
#define ESQFRU     2
#define ESQTHR     3
#define FSQFOR     4
#define FSQTHR     5
#define FSQSCN     6

/* Message read direction codes */
#define RDLEGT     0
#define RDLTGE     1
#define RDGELT     2
#define RDGTLE     3
#define RDNEXT     4
#define RDPREV     5
#define RDEXCT     6

#define LEGT       RDLEGT
#define LTGE       RDLTGE
#define GELT       RDGELT
#define GTLE       RDGTLE

struct otscan {
    char           keywds[MAXSKWD];
    long           stmsgid;
    char           flags;
    short          nforums;
    unsigned short forlst[1];
};

/* otscan->flags bits */
#define SCNEW      0x01
#define SCATT      0x02
#define SCTOU      0x04
#define SCFRU      0x08
#define SCALL      0x10

/*--------------------------------------------------------------------------*/
/* Message & forum structures                                               */
/*--------------------------------------------------------------------------*/
struct globid {
    long sysid;
    long msgid;
};

struct message {
    long           msgid;
    long           thrid;
    struct globid  gmid;
    unsigned short forum;
    char           from[MAXADR];
    char           to[MAXADR];
    char           topic[TPCSIZ];
    char           history[HSTSIZ];
    char           attname[GCMAXFNM];
    unsigned short crdate;
    unsigned short crtime;
    struct globid  rplto;
    short          nrpl;
    long           flags;
};

/* message->flags bit definitions */
#define NONSYSF    0x0000FFFFL
#define SYSFLGS    0xFFFF0000L
#define PRIMSG     0x00000001L
#define EXEMPT     0x00000002L
#define RECREQ     0x00000010L
#define FILIND     0x00000020L
#define FILATT     0x00000040L
#define FILAPV     0x00000080L
#define NODEL      0x00000100L
#define NOMOD      0x00000200L
#define GMFERR     0x00000400L
#define ISMPTR     0x00010000L
#define ISTCPY     0x00020000L
#define FRCLR      0x00040000L
#define TOCLR      0x00080000L

GMEEXPV(unsigned int _txtlen);
#define TXTLEN _txtlen

struct fordef {
    unsigned short forum;
    char           name[FORNSZ];
    char           topic[TPCSIZ];
    char           forop[UIDSIZ];
    int            dfnum;
    char          *attpath;
    unsigned short nthrs;
    unsigned short nmsgs;
    unsigned short nfiles;
    unsigned short nw4app;
    char           forlok[KEYSIZ];
    char           dfnpv;
    char           dfprv;
    char           mxnpv;
    short          msglif;
    short          chgmsg;
    short          chgrdm;
    short          chgatt;
    short          chgadl;
    short          chgupk;
    short          chgdpk;
    short          ccr;
    char           pfnlvl;
    unsigned short crdate;
    unsigned short crtime;
    unsigned short seqid;
    short          necho;
    char          *echoes;
};

struct fordsk {
    unsigned short forum;
    char           name[FORNSZ];
    char           topic[TPCSIZ];
    char           forop[UIDSIZ];
    char           datfil[GCSTRPTH];
    char           attpath[GCSTRPTH];
    unsigned short nthrs;
    unsigned short nmsgs;
    unsigned short nfiles;
    unsigned short nw4app;
    char           forlok[KEYSIZ];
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
    unsigned short crdate;
    unsigned short crtime;
    short          necho;
    unsigned short seqid;
    char           info[1];
};

struct foracc {
    short dfnpv;
    short dfprv;
    short mxnpv;
    char  forlok[KEYSIZ];
};

/* Forum access codes */
#define NOAXES     0
#define RDAXES     2
#define DLAXES     4
#define WRAXES     6
#define ULAXES     8
#define COAXES     10
#define OPAXES     12
#define SYAXES     14
#define NOTSET     15
#define DFTPFN     4

#define MAXFDV     (16384 - fldoff(fordsk, info))
#define MAXFDESC   MAXFDV
#define MAXECHO    (MAXFDV / MAXADR)

typedef char adr_t[MAXADR];

struct fmidky {
    unsigned short forum;
    long           msgid;
};

struct forgrp {
    unsigned short grpid;
    unsigned short parid;
    char           name[FORNSZ];
    char           topic[TPCSIZ];
    char           key[KEYSIZ];
    short          flags;
    short          nforums;
    unsigned short forarr[1];
};
#define grprlen(n) (fldoff(forgrp, forarr) + (n) * sizeof(unsigned short))

struct qikdat {
    char  userid[UIDSIZ];
    short idx[MAXQIK];
    char  list[1];
};
#define MAXQKR     (fldoff(qikdat, list) + MAXQIK * MAXADR)

struct exporter {
    char        prefix[PFXSIZ];
    char        name[EXPNSZ];
    char        desc[EXPDSZ];
    char        exmp[MAXADR];
    char        wrtkey[KEYSIZ];
    short       wrtchg;
    char        attkey[KEYSIZ];
    short       attchg;
    short       apkchg;
    char        rrrkey[KEYSIZ];
    short       rrrchg;
    char        prikey[KEYSIZ];
    short       prichg;
    short       flags;
    const char *(*helpmsg)(void);
    GBOOL       (*valadr)(const char *addr);
    const char *(*attspc)(const char *to, const struct message *msg);
    int         (*sndmsg)(const char *to, const struct message *msg,
                          const char *text, const char *filatt);
};

struct expinfo {
    char  prefix[PFXSIZ];
    char  name[EXPNSZ];
    char  desc[EXPDSZ];
    char  exmp[MAXADR];
    char  wrtkey[KEYSIZ];
    short wrtchg;
    char  attkey[KEYSIZ];
    short attchg;
    short apkchg;
    char  rrrkey[KEYSIZ];
    short rrrchg;
    char  prikey[KEYSIZ];
    short prichg;
    short flags;
};

/* Exporter feature flags */
#define EXPATT     0x0001
#define EXPRRR     0x0002
#define EXPPRI     0x0004
#define EXPFMT     0x0008

/* GME request status codes */
#define GMEAGAIN   0
#define GMEOK      1
#define GMEAFWD    2
#define GMERRG     3
#define GMEERR     (-1)
#define GMEDUP     (-2)
#define GME2MFR    (-3)
#define GMENFID    (-4)
#define GMENFND    (-5)
#define GMENDEL    (-6)
#define GMENMOD    (-7)
#define GMEFDV     (-8)
#define GMECRD     (-9)
#define GMEMEM     (-10)
#define GMEIVA     (-11)
#define GMENOAT    (-12)
#define GMEACC     (-13)
#define GMENRGM    (-14)
#define GMENCFL    (-15)
#define GMERST     (-16)
#define GMEUSE     (-17)
#define GMENAPV    (-18)
#define GME2MFL    (-19)
#define GMENSRC    (-20)
#define GMENDST    (-21)

/* Feature validation codes */
#define VALYES     1
#define VALNO      (-1)
#define VALACC     (-2)
#define VALCRD     (-3)

/* setgmecb() callback event codes */
#define EVTSTRT    0
#define EVTDONE    1
#define EVTCCST    2
#define EVTDSTS    3
#define EVTDSTD    4
#define EVTCPYS    5
#define EVTCPYD    6
#define EVTNEWF    7
#define EVTNEWM    8

/* hook_gme() hook type codes */
#define GMEHOOK_NONE        0
#define GMEHOOK_NOT_NEWMSG  1
#define GMEHOOK_NOT_NEWMSGL 2
#define GMEHOOK_NOT_NEWFOR  3
#define GMEHOOK_NOT_UPDMSG  4
#define GMEHOOK_NOT_UPDFOR  5
#define GMEHOOK_NOT_DELMSG  6
#define GMEHOOK_NOT_DELMSGL 7
#define GMEHOOK_NOT_DELFOR  8
#define GMEHOOK_NOT_DELFORL 9
#define GMEHOOK_NOT_NEWGRP  10
#define GMEHOOK_NOT_UPDGRP  11
#define GMEHOOK_NOT_DELGRP  12
#define GMEHOOK_NOT_DELGRPL 13
#define GMEHOOK_NOT_INIUSR  14
#define GMEHOOK_NOT_CLSUSR  15
#define GMEHOOK_NOT_INIUSRL 16
#define GMEHOOK_NOT_CLSUSRL 17

#define GMEHOOK_PRIBASE     10000
#define GMEHOOK_HDL_AUTOFWD 10001

#define GMEHOOKPRI_HIGHEST  0
#define GMEHOOKPRI_HIGH     64
#define GMEHOOKPRI_NORMAL   128
#define GMEHOOKPRI_LOW      192
#define GMEHOOKPRI_LOWEST   255

#define NEWMSG_WRITE 0
#define NEWMSG_REPLY 1
#define NEWMSG_IMPRT 2
#define NEWMSG_DISTR 3
#define NEWMSG_CCOPY 4
#define NEWMSG_COPY  5
#define NEWMSG_FORWD 6
#define NEWMSG_RTRCP 7

#define UPDMSG_MODFY 0
#define UPDMSG_REPLY 1
#define UPDMSG_APINF 2
#define UPDMSG_EXMT  3
#define UPDMSG_APRV  4

#define DELMSG_NORM  0
#define DELMSG_FORWD 1
#define DELMSG_CLNUP 2

/*--------------------------------------------------------------------------*/
/* Hook and callback typedefs                                               */
/*--------------------------------------------------------------------------*/
typedef void  (*voidfunc)(void);
typedef GBOOL (*cflfunc)(void *pWork, unsigned short forum, long msgid);
typedef void  (*gmehook_not_newmsg)(int newtype, const struct message *msg, const char *text);
typedef void  (*gmehook_not_newmsgl)(const struct message *msg, const char *text);
typedef void  (*gmehook_not_newfor)(const struct fordsk *newdef, const char *desc, const char *echoes);
typedef void  (*gmehook_not_grpchg)(const struct forgrp *grpbuf);
typedef void  (*gmehook_not_updmsg)(int updtype, const struct message *msg, const char *text);
typedef void  (*gmehook_not_updfor)(const struct fordef *newdef, const char *desc, const char *echoes);
typedef void  (*gmehook_not_delmsg)(int deltype, const struct message *msg, const char *text);
typedef void  (*gmehook_not_delmsgl)(unsigned short forum, long msgid);
typedef void  (*gmehook_not_delfor)(const struct fordsk *def, const char *desc, const char *echoes);
typedef void  (*gmehook_not_delforl)(unsigned short forum);
typedef void  (*gmehook_not_delgrpl)(unsigned short grpid);
typedef void  (*gmehook_not_iniclsu)(const char *userid);
typedef int   (*gmehook_hdl_autofwd)(char *fwdee, const struct message *pMsg);

/*--------------------------------------------------------------------------*/
/* Exported DATA variables (42 config/state + 2 hooks = 44 total)           */
/*--------------------------------------------------------------------------*/
GMEEXPV(short          forccr);
GMEEXPV(short          forlif);
GMEEXPV(short          fmschg);
GMEEXPV(short          fmrchg);
GMEEXPV(short          fulchg);
GMEEXPV(short          fkuchg);
GMEEXPV(short          fdlchg);
GMEEXPV(short          fkdchg);
GMEEXPV(GBOOL          fopmfd);
GMEEXPV(GBOOL          fdnaud);
GMEEXPV(GBOOL          fupaud);
GMEEXPV(char          *forsys);
GMEEXPV(char          *forprv);
GMEEXPV(unsigned short dftfor);

GMEEXPV(GBOOL          e2urrr);
GMEEXPV(short          emllif);
GMEEXPV(short          emschg);
GMEEXPV(short          eatchg);
GMEEXPV(short          epkchg);
GMEEXPV(short          rrrchg);
GMEEXPV(short          prichg);
GMEEXPV(short          lstchg);
GMEEXPV(short          emrchg);
GMEEXPV(short          edachg);
GMEEXPV(short          edkchg);
GMEEXPV(short          dfpref);
GMEEXPV(GBOOL          alweat);
GMEEXPV(GBOOL          alwrrr);
GMEEXPV(GBOOL          alwpri);
GMEEXPV(GBOOL          chgfwd);
GMEEXPV(GBOOL          ednaud);
GMEEXPV(GBOOL          eupaud);
GMEEXPV(char          *emlkey);
GMEEXPV(char          *eatkey);
GMEEXPV(char          *rrrkey);
GMEEXPV(char          *prikey);
GMEEXPV(char          *qikkey);
GMEEXPV(char          *massky);
GMEEXPV(char          *edstky);

GMEEXPF(GBOOL, hdlimphook)(struct message *msg, const char *text, const char *filatt);
GMEEXPF(void,  newmsghook)(const char *msgtyp, const struct message *msg, const char *fwdee);

#define WRITENOT "WRITE"
#define REPLYNOT "REPLY"
#define IMPRTNOT "IMPORT"
#define DISTRNOT "DISTRIBUTE"
#define CCOPYNOT "CARBON COPY"
#define MCOPYNOT "COPY"
#define FORWDNOT "FORWARD"
#define RTRCPNOT "RETURN RECEIPT"

/*--------------------------------------------------------------------------*/
/* Function-like macros                                                     */
/*--------------------------------------------------------------------------*/
#define isforum(s)              (*(s) == FORIDC)
#define isdlst(s)               (*(s) == '!' || *(s) == '@')
#define inqs(qsc, fid)          (qsidx((qsc), (fid)) != NOIDX)
#define qsrlen(n)               (fldoff(qscfg, accmsg) \
                                 + sizeof(struct fmidky) * (n) \
                                 + sizeof(char) * ((n) + 1) / 2)
#define qsonsys(uid)            (onsqsp(uid) != NULL)
#define noatt(msg)              ((msg)->flags &= ~(FILATT | FILAPV | FILIND))
#define fidxst(fid)             ((fid) != EMLID && fididx(fid) != NOIDX)
#define fnmxst(name)            (fnmidx(name) != NOIDX)
#define fidok(fid)              ((fid) == EMLID || fididx(fid) != NOIDX)
#define forAdrXst(foradr)       (getAdrForID(foradr) != EMLID)
#define alcpar(p, n, b)         alcarr((void **)(p), sizeof(void *), (n), (b))
#define alciar(p, n, b)         alcarr((void **)(p), sizeof(int), (n), (b))

#define readmsgf(wrk, msg, txt)      frdmsg((wrk), RDEXCT, (msg), (txt))
#define nextmsgf(wrk, msg, txt)      frdmsg((wrk), RDNEXT, (msg), (txt))
#define prevmsgf(wrk, msg, txt)      frdmsg((wrk), RDPREV, (msg), (txt))
#define nearmsgf                     frdmsg
#define nextseqf(wrk, seq, msg, txt) frdseq((wrk), RDNEXT, (seq), (msg), (txt))
#define prevseqf(wrk, seq, msg, txt) frdseq((wrk), RDPREV, (seq), (msg), (txt))

/*--------------------------------------------------------------------------*/
/* Exported API function prototypes (245 functions matching galme.def)      */
/*--------------------------------------------------------------------------*/
GMEEXP void                init__galme(void);
GMEEXP void                initwc__galme(void);
GMEEXP unsigned int        txtlen(void);
GMEEXP int                 maxqsf(void);
GMEEXP GBOOL               hook_gme(int hooktype, voidfunc hookfunc);
GMEEXP GBOOL               hook_gme_p(int hooktype, voidfunc hookfunc, int priority);
GMEEXP int                 inigmeu(void);
GMEEXP void                clsgmeu(void);
GMEEXP int                 gmeUserOpen(struct usracc *pAcct, GMEUSERHANDLE *phUsr);
GMEEXP int                 gmeUserReference(const char *uid, GMEUSERHANDLE *phUsr);
GMEEXP struct qscfg       *gmeUserGetQS(GMEUSERHANDLE hUsr);
GMEEXP void                gmeUserClose(GMEUSERHANDLE hUsr);
GMEEXP void                inigmerq(void *pWork);
GMEEXP void                clsgmerq(void *pWork);
GMEEXP GBOOL               gmerqopn(void *pWork);
GMEEXP void                setgmecb(void *pWork, void (*callback)(int, int));
GMEEXP const char         *gmexinf(void);
GMEEXP GBOOL               setcfl(cflfunc cflchk);
GMEEXP GBOOL               chkcfl(void *pWork);
GMEEXP GBOOL               chkmycfl(void *pWork, unsigned short forum, long msgid);
GMEEXP GBOOL               gencfl(void *pWork, unsigned short forum, long msgid);
GMEEXP long                gmeSysID(void);
GMEEXP long                gmeReg2SysID(const char *regno);
GMEEXP char               *gmeSysID2Reg(long sysid, char *regno);
GMEEXP const char         *gmeEmlSysUID(void);
GMEEXP void                setscan(void *pWork, struct otscan *newscn);
GMEEXP struct otscan      *getscan(void *pWork);
GMEEXP void                addf2ots(struct otscan *ots, unsigned short forum);
GMEEXP int                 scnfidx(const struct otscan *ots, unsigned short forum);
GMEEXP unsigned short      fstscnf(const char *userid, const struct otscan *ots);
GMEEXP long                fstscnm(const char *userid, const struct otscan *ots, unsigned short forum);
GMEEXP GBOOL               adrxst(const char *adr);
GMEEXP GBOOL               fixadr(const char *from, char *adr);
GMEEXP GBOOL               islocal(const char *adr);
GMEEXP int                 fnmidx(const char *name);
GMEEXP int                 fididx(unsigned short fid);
GMEEXP unsigned short      getfid(const char *name);
GMEEXP unsigned short      getAdrForID(const char *faddr);
GMEEXP const char         *extAdrForNam(const char *faddr);
GMEEXP const char         *getfnm(unsigned short fid);
GMEEXP const char         *getftpc(unsigned short fid);
GMEEXP GBOOL               valfornm(const char *name);
GMEEXP GBOOL               faccok(unsigned short forum);
GMEEXP int                 setaxes(unsigned short fid, const char *uid, int acc);
GMEEXP int                 cpyaxes(const char *dstusr, const char *srcusr);
GMEEXP struct qscfg       *onsqsp(const char *uid);
GMEEXP struct qscfg       *othqsp(const char *uid);
GMEEXP struct qscfg       *uqsptr(int unum);
GMEEXP struct qscfg       *myqsptr(void);
GMEEXP void                gmeLoadQS(struct qscfg *qsc, const char *uid);
GMEEXP void                gmeSaveQS(const struct qscfg *qsc);
GMEEXP void                initqs(struct qscfg *qsc, const char *uid);
GMEEXP GBOOL               sfinqs(struct qscfg *qsc, unsigned short fid, GBOOL turnon);
GMEEXP struct otscan      *qsc2ots(const struct qscfg *qsc, struct otscan *ots);
GMEEXP int                 absadqs(struct qscfg *qsc, unsigned short fid);
GMEEXP int                 qsidx(const struct qscfg *qsc, unsigned short fid);
GMEEXP int                 add2qs(struct qscfg *qsc, unsigned short fid);
GMEEXP void                delqs(struct qscfg *qsc, unsigned short forum);
GMEEXP GBOOL               sethi(struct qscfg *qsc, unsigned short forum, long msgid);
GMEEXP GBOOL               setac(struct qscfg *qsc, unsigned short forum, int acc);
GMEEXP long                gethi(const struct qscfg *qsc, unsigned short forum);
GMEEXP void                idelqs(struct qscfg *qsc, int idx);
GMEEXP void                isethi(struct qscfg *qsc, int idx, long msgid);
GMEEXP void                isetac(struct qscfg *qsc, int idx, int acc);
GMEEXP unsigned short      igetfid(const struct qscfg *qsc, int idx);
GMEEXP long                igethi(const struct qscfg *qsc, int idx);
GMEEXP int                 igetac(const struct qscfg *qsc, int idx);
GMEEXP int                 qsdelf(const struct qscfg *qsc);
GMEEXP int                 qsoldm(const struct qscfg *qsc);
GMEEXP int                 qsoldr(const struct qscfg *qsc);
GMEEXP GBOOL               alcarr(void **ppar, unsigned int itmsiz, unsigned int nitems, unsigned int blksiz);
GMEEXP char               *zpad(char *s, unsigned int len);
GMEEXP char               *parscc(char *addr, const char *list);
GMEEXP GBOOL               fmdir(const char *dirname);
GMEEXP GBOOL               makedir(const char *dirname);
GMEEXP GBOOL               dexist(const char *dirname);
GMEEXP GBOOL               fexist(const char *name);
GMEEXP GBOOL               valfnm(const char *name);
GMEEXP const char         *tpcfnm(const char *tpc);
GMEEXP char               *tmpanam(char *dest);
GMEEXP GBOOL               istmp(const char *fname);
GMEEXP GBOOL               dlstxst(const char *name);
GMEEXP int                 nxtslst(char *lstnam, char *lstkey, short *surchg);
GMEEXP int                 getslst(char *lstnam, char *lstkey, short *surchg);
GMEEXP int                 slstfil(const char *lstnam, char *lstpath);
GMEEXP int                 newslst(void *pWork, const char *lstnam, const char *lstkey, short surchg);
GMEEXP int                 delslst(const char *lstnam);
GMEEXP int                 edtslst(void *pWork, const char *lstnam);
GMEEXP int                 addslst(void *pWork, const char *addr);
GMEEXP int                 rstlstp(void *pWork);
GMEEXP const char         *udlnam(void);
GMEEXP int                 setslst(const char *lstnam, const char *lstfil);
GMEEXP GBOOL               nxtsys(void *pWork, char *addr);
GMEEXP struct qikdat      *getqik(struct qikdat *qikbuf, const char *userid);
GMEEXP void                savqik(const struct qikdat *qikbuf);
GMEEXP struct qikdat      *iniqik(struct qikdat *qikbuf, const char *userid);
GMEEXP void                insqik(int pos, const char *entry, struct qikdat *qikbuf);
GMEEXP void                delqik(int pos, struct qikdat *qikbuf);
GMEEXP GBOOL               valslnm(const char *name);
GMEEXP void                gmePlainText(char *text);
GMEEXP void                gmeSetAppInfo(void *pWork, const char *appinf);
GMEEXP const char         *gmeGetAppInfo(void);
GMEEXP int                 gmeModAppInfo(void *pWork, const char *appinf);
GMEEXP char               *gmeGetAppSect(char *dst, const char *src, const char *sect);
GMEEXP GBOOL               gmeSetAppSect(char *dst, const char *src, const char *sect);
GMEEXP int                 inifdef(void *pWork, struct fordsk *newdef);
GMEEXP void                gmeGetForDft(struct fordsk *newdef, const char *forop);
GMEEXP int                 gmeRecommend(void *pWork, char *datfil);
GMEEXP int                 creatfor(void *pWork, struct fordsk *newdef, const char *desc, const char *echoes);
GMEEXP int                 gmeGCreateFor(void *pWork, struct fordsk *newdef, const char *desc, const char *echoes);
GMEEXP long                himsgid(void);
GMEEXP int                 numforums(void);
GMEEXP const struct fordef *getdefp(unsigned short forum);
GMEEXP struct fordef      *getdefb(unsigned short forum, struct fordef *workdef);
GMEEXP const struct fordef *fiddefp(int idx);
GMEEXP struct fordef      *fiddefb(int idx, struct fordef *workdef);
GMEEXP const struct fordef *seqdefp(unsigned short seqid);
GMEEXP struct fordef      *seqdefb(unsigned short seqid, struct fordef *workdef);
GMEEXP const struct fordef *nxtdefp(const char *name);
GMEEXP struct fordef      *nxtdefb(const char *name, struct fordef *workdef);
GMEEXP const struct fordef *prvdefp(const char *name);
GMEEXP struct fordef      *prvdefb(const char *name, struct fordef *workdef);
GMEEXP void                getecho(unsigned short forum, char *echoes);
GMEEXP void                getdesc(unsigned short forum, char *desc);
GMEEXP void                getallf(unsigned short forum, struct fordsk *workdef, char *desc, char *echoes);
GMEEXP int                 cfgfacc(unsigned short forum, const struct foracc *acc);
GMEEXP int                 modfor(void *pWork, struct fordef *newdef, const char *desc, const char *echoes);
GMEEXP int                 gmeGModifyFor(void *pWork, struct fordef *newdef, const char *desc, const char *echoes);
GMEEXP int                 delfor(void *pWork, unsigned short forum);
GMEEXP int                 gmeGDeleteFor(void *pWork, unsigned short forum);
GMEEXP int                 gmeMaxGrpFor(void);
GMEEXP GBOOL               gmeGrpExist(unsigned short grpid);
GMEEXP int                 gmeCreateGrp(void *workb, struct forgrp *crtbuf);
GMEEXP int                 gmeGCreateGrp(void *workb, struct forgrp *crtbuf);
GMEEXP int                 gmeModifyGrp(void *workb, struct forgrp *grpbuf);
GMEEXP int                 gmeGModifyGrp(void *workb, struct forgrp *grpbuf);
GMEEXP int                 gmeModGrpHdr(void *workb, struct forgrp *grpbuf);
GMEEXP int                 gmeGModGrpHdr(void *workb, struct forgrp *grpbuf);
GMEEXP int                 gmeModGrpFor(void *workb, unsigned short grpid, int nforums, const unsigned short *forlst);
GMEEXP int                 gmeGModGrpFor(void *workb, unsigned short grpid, int nforums, const unsigned short *forlst);
GMEEXP int                 gmeAddGrpFor(void *workb, unsigned short grpid, unsigned short forum);
GMEEXP int                 gmeGAddGrpFor(void *workb, unsigned short grpid, unsigned short forum);
GMEEXP int                 gmeDelGrpFor(void *workb, unsigned short grpid, unsigned short forum);
GMEEXP int                 gmeGDelGrpFor(void *workb, unsigned short grpid, unsigned short forum);
GMEEXP int                 gmeDeleteGrp(void *workb, unsigned short grpid);
GMEEXP int                 gmeGDeleteGrp(void *workb, unsigned short grpid);
GMEEXP unsigned short      gmeGetGrpID(const char *path);
GMEEXP const struct forgrp *gmeGetGrpP(unsigned short grpid);
GMEEXP struct forgrp      *gmeGetGrpB(unsigned short grpid, struct forgrp *grpbuf);
GMEEXP const struct forgrp *gmeNamedGrpP(unsigned short pargrp, const char *name);
GMEEXP struct forgrp      *gmeNamedGrpB(unsigned short pargrp, const char *name, struct forgrp *grpbuf);
GMEEXP const struct forgrp *gmeNextGrpP(unsigned short pargrp, const char *name);
GMEEXP struct forgrp      *gmeNextGrpB(unsigned short pargrp, const char *name, struct forgrp *grpbuf);
GMEEXP const struct forgrp *gmePrevGrpP(unsigned short pargrp, const char *name);
GMEEXP struct forgrp      *gmePrevGrpB(unsigned short pargrp, const char *name, struct forgrp *grpbuf);
GMEEXP const struct fordef *gmeGetGrpFDefP(unsigned short grpid, const char *name);
GMEEXP struct fordef      *gmeGetGrpFDefB(unsigned short grpid, const char *name, struct fordef *defbuf);
GMEEXP const struct fordef *gmeNextGrpFDefP(unsigned short grpid, const char *name);
GMEEXP struct fordef      *gmeNextGrpFDefB(unsigned short grpid, const char *name, struct fordef *defbuf);
GMEEXP const struct fordef *gmePrevGrpFDefP(unsigned short grpid, const char *name);
GMEEXP struct fordef      *gmePrevGrpFDefB(unsigned short grpid, const char *name, struct fordef *defbuf);
GMEEXP int                 gmeGetGrpFIdx(const struct forgrp *grpbuf, const char *name);
GMEEXP int                 gmePrevGrpFIdx(const struct forgrp *grpbuf, const char *name);
GMEEXP int                 gmeNextGrpFIdx(const struct forgrp *grpbuf, const char *name);
GMEEXP int                 valadr(void *pWork, const char *from, char *to, unsigned short forum);
GMEEXP int                 valatt(void *pWork, const char *from, const char *to, unsigned short forum);
GMEEXP int                 valrrr(void *pWork, const char *from, const char *to, unsigned short forum);
GMEEXP int                 valpri(void *pWork, const char *from, const char *to, unsigned short forum);
GMEEXP int                 vfwdadr(void *pWork, const char *from, char *to, unsigned short forum);
GMEEXP int                 vfwdatt(void *pWork, const char *from, const char *to, unsigned short forum);
GMEEXP int                 vfwdpri(void *pWork, const char *from, const char *to, unsigned short forum);
GMEEXP int                 val2gme(int valcode);
GMEEXP const char         *ulname(const struct message *msg);
GMEEXP const char         *dlname(const struct message *msg);
GMEEXP long                sendchg(void *pWork, const struct message *msg, long attsiz);
GMEEXP int                 simpsnd(struct message *msg, const char *text, const char *filatt);
GMEEXP int                 gsndmsg(void *pWork, struct message *msg, const char *text, const char *filatt);
GMEEXP int                 gmeSendMsg(void *pWork, struct message *msg, const char *text, const char *filatt, const char *cclist);
GMEEXP int                 reply(void *pWork, struct message *msg, const char *text, const char *filatt, const char *cclist);
GMEEXP int                 copymsg(void *pWork, struct message *msg, const char *text);
GMEEXP int                 fwdmsg(void *pWork, struct message *msg, const char *text);
GMEEXP int                 gmeGForward(void *pWork, GBOOL delorig, struct message *msg, const char *text);
GMEEXP int                 tagatt(void *pWork, const struct message *msg, char *tag);
GMEEXP long                msgintg(const char *tag);
GMEEXP unsigned short      forintg(const char *tag);
GMEEXP GBOOL               dlstart(char *tag);
GMEEXP void                dlabt(char *tag);
GMEEXP void                dldone(char *tag);
GMEEXP GBOOL               gdlstart(const char *userid, char *tag);
GMEEXP void                gdlabt(const char *userid, char *tag);
GMEEXP void                gdldone(const char *userid, char *tag);
GMEEXP GBOOL               gdlatt(const char *userid, char *tag);
GMEEXP const struct message *tagmsg(char *tag);
GMEEXP long                firstnew(const char *userid, unsigned short forum);
GMEEXP void                inormrd(void *pWork, const char *userid, unsigned short forum, long msgid);
GMEEXP void                forctx(void *pWork, unsigned short forum, int sequence);
GMEEXP void                seqctx(void *pWork, int sequence);
GMEEXP void                msgctx(void *pWork, long msgid);
GMEEXP void                thrctx(void *pWork, long thrid);
GMEEXP void                inictx(void *pWork, const char *userid, int sequence, unsigned short forum, long msgid, long thrid);
GMEEXP int                 readpar(void *pWork, struct message *msg, char *text);
GMEEXP int                 thrinfo(void *pWork, int direct, unsigned short *nmsgs, struct message *msg, char *text);
GMEEXP int                 gmeGThreadInfo(void *pWork, int direct, unsigned short *nmsgs, struct message *msg, char *text);
GMEEXP int                 readmsg(void *pWork, struct message *msg, char *text);
GMEEXP int                 nearmsg(void *pWork, int nearop, struct message *msg, char *text);
GMEEXP int                 nextmsg(void *pWork, struct message *msg, char *text);
GMEEXP int                 prevmsg(void *pWork, struct message *msg, char *text);
GMEEXP int                 nextseq(void *pWork, int sequence, struct message *msg, char *text);
GMEEXP int                 prevseq(void *pWork, int sequence, struct message *msg, char *text);
GMEEXP int                 frdmsg(void *pWork, int direct, struct message *msg, char *text);
GMEEXP int                 frdseq(void *pWork, int direct, int sequence, struct message *msg, char *text);
GMEEXP int                 readparf(void *pWork, struct message *msg, char *text);
GMEEXP int                 gmeGReadGlob(void *pWork, const struct globid *globid, struct message *msg, char *text);
GMEEXP int                 grdmsg(void *pWork, int direct, struct message *msg, char *text);
GMEEXP int                 markread(void *pWork, struct message *msg, char *text);
GMEEXP int                 markreadf(void *pWork, struct message *msg, char *text);
GMEEXP int                 delmsg(void *pWork);
GMEEXP int                 gmeGDeleteMsg(void *pWork);
GMEEXP int                 modmsg(void *pWork, struct message *msg, const char *text);
GMEEXP int                 gmeGModifyMsg(void *pWork, struct message *msg, const char *text);
GMEEXP int                 aprvmsg(void *pWork, struct message *msg, const char *text, GBOOL approve);
GMEEXP int                 gmeGApprove(void *pWork, struct message *msg, GBOOL approve);
GMEEXP int                 exmtmsg(void *pWork, struct message *msg, const char *text, GBOOL exempt);
GMEEXP int                 gmeGExempt(void *pWork, struct message *msg, GBOOL exempt);
GMEEXP int                 setafwd(char *newfwde);
GMEEXP int                 wrtany(void);
GMEEXP int                 foracc(unsigned short fid);
GMEEXP int                 gforac(const char *uid, unsigned short fid);
GMEEXP int                 qforac(const struct qscfg *qsc, unsigned short fid);
GMEEXP const char         *accstr(int acclvl);
GMEEXP int                 addecho(char *echoes, const char *newadr, int necho);
GMEEXP int                 delecho(char *echoes, int echonum, int necho);
GMEEXP void                gmeForceEcho(void *pWork);
GMEEXP int                 impmsg(void *pWork, struct message *msg, const char *text, const char *filatt);
GMEEXP int                 gmeGExportMsg(const char *to, struct message *msg, const char *text, const char *filatt);
GMEEXP const char         *expasp(const char *to, const struct message *msg);
GMEEXP void                register_exp(struct exporter *exp);
GMEEXP GBOOL               valpfx(const char *prefix);
GMEEXP GBOOL               expavl(void);
GMEEXP GBOOL               isexpa(const char *adr);
GMEEXP char               *skppfx(const char *adr);
GMEEXP int                 numexp(void);
GMEEXP int                 expidx(const char *to);
GMEEXP const struct expinfo *expinf(int idx);
GMEEXP const char         *exphlp(int idx);

#ifdef __cplusplus
}
#endif

#endif /* GALME_H */
