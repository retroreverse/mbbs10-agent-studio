/*
 * galme_int.h -- Internal structs, globals, and cross-module prototypes
 *               shared by the 5 reconstructed galme.dll C source modules.
 */
#ifndef GALME_INT_H
#define GALME_INT_H

#define BUILDING_GALME
#include "galme.h"
#include "galgsbl.h"
#include "galtext.h"

#include <ctype.h>
#include <direct.h>
#include <io.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Work-area alignment macro (aligns caller-supplied 1536-byte buffer to 4 bytes) */
#define WRK(p) ((struct gmework *)(((unsigned int)(p) + 3U) & ~3U))

/* Work area flags (gmework.flags at +0x0C) */
#define WF_RTRCP     0x00000001U
#define WF_ATT       0x00000002U
#define WF_RRR       0x00000004U
#define WF_PRI       0x00000008U
#define WF_QUICK     0x00000010U
#define WF_MASS      0x00000020U
#define WF_SLST      0x00000040U
#define WF_RRCV      0x00000080U
#define WF_AFWD      0x00000100U
#define WF_NOAFW     0x00000200U
#define WF_CC        0x00000400U
#define WF_DONE      0x00008000U

struct gmework {
    int            state1;          /* +0x000: level-1 state                  */
    int            state2;          /* +0x004: level-2 state                  */
    int            state3;          /* +0x008: level-3 state                  */
    unsigned int   flags;           /* +0x00C: request flags                  */
    void         (*gmecb)(int, int);/* +0x010: progress callback              */
    char          *appinfo;         /* +0x014: per-request appinfo pointer    */
    FILE          *fp1;             /* +0x018: source attachment/list file    */
    FILE          *fp2;             /* +0x01C: dest attachment file           */
    long           l20;             /* +0x020: dist header pos / min count    */
    long           abslock;         /* +0x024: current locked DFA position    */
    long           base_chg;        /* +0x028: base send/op credit charge     */
    long           fwd_chg;         /* +0x02C: auto-forward surcharge         */
    long           att_size;        /* +0x030: attachment byte size           */
    long           l34;             /* +0x034: reply/misc msgid               */
    long           orig_msgid;      /* +0x038: original msgid during fwd/dst  */
    short          eatchg;          /* +0x03C: attachment charge              */
    short          epkchg;          /* +0x03E: attachment per-KB charge       */
    short          rrrchg;          /* +0x040: return-receipt charge          */
    short          prichg;          /* +0x042: priority charge                */
    long           def_msgflags;    /* +0x044: saved/default msg->flags       */
    long           orig_flags;      /* +0x048: original msg->flags            */
    int            i4C;             /* +0x04C: forum/msg index                */
    int            i50;             /* +0x050: forum/msg count                */
    int            i54;             /* +0x054: generic int                    */
    int            i58;             /* +0x058: substate / mode                */
    int            cc_pos;          /* +0x05C: cc list parse cursor           */
    int            hook_idx;        /* +0x060: hook iteration index           */
    int            handle;          /* +0x064: GME request handle             */
    int            inv_handle;      /* +0x068: ~handle integrity check        */
    short          s6C;             /* +0x06C: misc short                     */
    unsigned short fdate;           /* +0x06E: copied file DOS date           */
    unsigned short ftime;           /* +0x070: copied file DOS time           */
    char           b72;             /* +0x072: status byte                    */
    struct otscan *scan;            /* +0x074: one-time scan setup ptr        */
    char           rcpt_name[DLNMSZ]; /* +0x078: recipient dist/list name     */
    char           fwdto[UIDSIZ];   /* +0x082: auto-forward target UID        */
    char           fwdhist[HSTSIZ]; /* +0x0A0: forward history string         */
    char           att_path[GCMAXPTH];/* +0x0D9: source/saved att path        */
    char           src_att[GCMAXPTH]; /* +0x1DE: active copy src path         */
    char           tmp_att[GCMAXPTH]; /* +0x2E3: temp dest att path           */
    int            ctx_type;        /* +0x3E8: reading sequence code          */
    unsigned short ctx_forum;       /* +0x3EC: context forum ID               */
    long           ctx_msgid;       /* +0x3F0: context message ID             */
    long           ctx_thrid;       /* +0x3F4: context thread ID              */
    char           ctx_userid[UIDSIZ];/* +0x3F8: context user ID              */
    union {
        int   qik_idx;
        FILE *dist_fp;
        long  abs_rec;
    } u418;                         /* +0x418 */
    union {
        char *qik_rec;
        long  ftell_pos;
        GBOOL found;
    } u41C;                         /* +0x41C */
};

/* Queued background send record layout in galssc2.dat (0x9A5 + TXTLEN bytes) */
struct gme_sscrec {
    struct gmework wrk;             /* +0x000..0x41F */
    char           pad[0x1E0];      /* +0x420..0x5FF */
    struct message msg;             /* +0x600..0x89F */
    char           att[GCMAXPTH];   /* +0x8A0..0x9A4 */
    char           text[1];         /* +0x9A5..      */
};

/* Thread count cache entry (12 bytes) */
struct thrcache {
    unsigned short forum;
    long           thrid;
    unsigned short count;
};

/* Sysop distribution list directory entry (28 bytes) */
struct slst_entry {
    char  name[DLNMSZ];
    char  key[KEYSIZ];
    short chg;
};

/* Conflict lock list entry (12 bytes) */
struct cfl_entry {
    int            handle;
    unsigned short forum;
    long           msgid;
};

/* Hook entries (8 bytes each) */
struct hook_entry {
    int      type;
    voidfunc fn;
};

struct phook_entry {
    voidfunc fn;
    short    type;
    short    pri;
};

/* Active user table entry (8 bytes) */
struct gme_uslot {
    int chan_or_idx;
    int refcnt;
};

/* Exported globals defined in C files */
extern short          forccr;
extern short          forlif;
extern short          fmschg;
extern short          fmrchg;
extern short          fulchg;
extern short          fkuchg;
extern short          fdlchg;
extern short          fkdchg;
extern GBOOL          fopmfd;
extern GBOOL          fdnaud;
extern GBOOL          fupaud;
extern char          *forsys;
extern char          *forprv;
extern unsigned short dftfor;

extern GBOOL          e2urrr;
extern short          emllif;
extern short          emschg;
extern short          eatchg;
extern short          epkchg;
extern short          rrrchg;
extern short          prichg;
extern short          lstchg;
extern short          emrchg;
extern short          edachg;
extern short          edkchg;
extern short          dfpref;
extern GBOOL          alweat;
extern GBOOL          alwrrr;
extern GBOOL          alwpri;
extern GBOOL          chgfwd;
extern GBOOL          ednaud;
extern GBOOL          eupaud;
extern char          *emlkey;
extern char          *eatkey;
extern char          *rrrkey;
extern char          *prikey;
extern char          *qikkey;
extern char          *massky;
extern char          *edstky;

extern int            _maxqsf;
extern int            qssiz;
extern unsigned int   _txtlen;

extern GBOOL (*hdlimphook)(struct message *msg, const char *text, const char *filatt);
extern void  (*newmsghook)(const char *msgtyp, const struct message *msg, const char *fwdee);

/* Internal shared globals */
extern char         *acclvl_tbl[16];
extern unsigned char trntbl[256];
extern long          ssc_key1;
extern struct dfaSegSpec ssc_segs[1];
extern struct dfaKeySpec ssc_keys[1];

extern struct exporter **exp_tbl;
extern const char   *cur_appinfo;
extern HMCVFILE      galme_mbk;
extern short         cup_task_started;
extern DFAFILE      *qs_dfa;
extern DFAFILE      *qik_dfa;
extern char         *tmpstr;
extern void         *uqs_blk;
extern struct gme_uslot *uslot_arr;
extern unsigned int  n_xtra_qsc;
extern struct qscfg **xtra_qsc;
extern int           max_uslots;
extern long          cur_hi_msgid;
extern char         *gmexinf_buf;
extern struct fordef *gme_tmp_def;
extern struct ffblk  gme_ffblk;
extern struct gmework *gme_sys_wrk;
extern struct message *gme_sys_msg;
extern char         *gme_sys_txt;
extern char         *gme_dft_appinfo;
extern struct qscfg *oth_qs_buf;
extern int           raw_msg_recsz;
extern struct forgrp *cur_grp_buf;

/* Config globals populated from galme.mcv (inicore) */
extern short          strxck;
extern int            dstdly;
extern char          *rrtpc;
extern char          *e2uanm;
extern char          *e2uatt;
extern char          *e2utpc;
extern char          *e2ufrm;
extern char          *nuemtp;
extern char          *nuemto;
extern char          *esysuid;
extern short          autqsc;
extern GBOOL          gdelaud;
extern GBOOL          gmodaud;
extern GBOOL          gcrtaud;
extern GBOOL          fdelaud;
extern GBOOL          fmodaud;
extern GBOOL          fcrtaud;
extern GBOOL          fdaaud;
extern GBOOL          frdaud;
extern GBOOL          fwraud;
extern GBOOL          edaaud;
extern GBOOL          erdaud;
extern GBOOL          ewraud;
extern GBOOL          supe2u;
extern GBOOL          supu2s;
extern char           dlstpth[GCMAXPTH];

/* Module 1: galme_hi.c */
void            inicore(void);
GBOOL           massage(const char *from, const char *to, unsigned short forum);
GBOOL           acqmsg(void *currec, void *key, int keynum, int dir, void *wrk, GBOOL (*pred)(void *wrk, void *currec));

/* Module 2: galme_db.c */
void            cleandla(const char *uid);
char           *attnam(long msgid);
char           *attpfn(unsigned short forum, long msgid);
char           *attpth(unsigned short forum);
void            clsloc(int flag);
void            clsqik(void *pWork);
struct fordef  *fiddef(int idx);
struct fordef  *getdef(unsigned short forum);
struct forgrp  *getgrp(unsigned short grpid);
struct forgrp  *getgrpd(int mode, unsigned short pargrp, const char *name);
GBOOL           gidxst(unsigned short forum, const void *key);
int             gme1adgf(void *pWork, unsigned short grpid, unsigned short forum);
void            gme1afi(unsigned short forum, struct fordsk *dsk, char *desc, char *echoes);
int             gme1crf(void *pWork, struct fordsk *dsk, char *desc, char *echoes);
int             gme1crg(void *pWork, struct forgrp *crtbuf);
int             gme1delg(void *pWork, unsigned short grpid);
int             gme1dlf(void *pWork, unsigned short forum);
int             gme1dlgf(void *pWork, unsigned short grpid, unsigned short forum);
GBOOL           gme1dlm(void *pWork);
const char     *gme1fdsc(unsigned short forum);
int             gme1mgf(void *pWork, unsigned short grpid, int nforums, const unsigned short *forlst);
int             gme1modf(void *pWork, struct fordef *def, char *desc, char *echoes);
int             gme1modg(void *pWork, GBOOL modforlst, const struct forgrp *grpbuf);
int             gme1rdg(void *pWork, const struct globid *key, struct message *msg, char *txt);
int             gme1rdm(void *pWork, int dir, struct message *msg, char *txt);
int             gme1rti(void *pWork, int dir, unsigned short *nmsgs, struct message *msg, char *txt);
int             gme1wap(void *pWork, unsigned short forum, long msgid, GBOOL alias, struct message *msg, const char *att);
int             gme1wnm(void *pWork, struct message *msg, char *txt, const char *att);
void            gmeclean(unsigned short day);
GBOOL           grabmsg(void *pWork, struct message *msg, char *txt);
struct fordef  *idxdef(int idx);
void            iniloc(void);
GBOOL           loadqik(void *pWork, const char *uid);
GBOOL           needbgc(void);
int             nxtfnmi(const char *name);
int             nxtqik(void *pWork, char *prefix);
int             prvfnmi(const char *name);
GBOOL           pumpcup(void);
int             recfdf(void *pWork, char *datfil);
struct fordef  *seqdef(unsigned short seqid);
void            setfop(unsigned short forum, const char *uid);
GBOOL           updmsg(void *pWork, const struct message *msg, const char *txt, const char *appinf);
int             newxqs(void);
int             newuslot(int chan);
int             findusr(const char *uid, int *idx);
struct qscfg   *uidqsp(const char *uid);
int             loadacqs(struct usracc *uap, struct qscfg *qsc);

/* Module 3: galme_req.c */
void            addchg(void *pWork, struct message *msg);
void            callback(void *pWork, int evt, int code, const char *xinf);
void            chkafwd(void *pWork, struct qscfg *qsc, struct message *msg);
int             chkcf(void *pWork, struct message *msg, const char *att);
int             chkdel(void *pWork, struct message *msg);
void            chkfor(struct message *msg);
int             chkread(void *pWork);
void            chkrqs(void *pWork, struct message *msg);
int             chksnd(void *pWork, struct message *msg, const char *att);
void            clsdist(void *pWork);
int             copychunk(void *pWork);
void            cpy2cache(struct gme_sscrec *rec, void *pWork, struct message *msg, const char *txt, const char *att);
const char     *curuid(void);
int             cyccnt(void);
GBOOL           gmecfl(void *pWork, unsigned short forum, long msgid);
GBOOL           gmelok(void *pWork, unsigned short forum, long msgid);
GBOOL           gmeoffl(void);
void            gmeulk(void *pWork, unsigned short forum, long msgid);
void            gmeulkr(void *pWork);
void            iniamsg(struct message *msg);
void            inicfmsg(struct message *msg);
int             inidist(void *pWork, struct message *msg);
void            ininew(struct message *msg);
GBOOL           nextcc(void *pWork, struct message *msg, const char *cclist);
int             nexthook(int hooktype, int last_idx);
void            notdlf(const struct fordsk *def, const char *desc, const char *echoes);
int             notdlfl(int idx, unsigned short forum);
void            notdlg(const struct forgrp *grpbuf);
int             notdlgl(int idx, unsigned short grpid);
void            notdlm(int deltype, void *pWork, const struct message *msg, const char *text);
void            notdlml(unsigned short forum, long msgid);
void            noticu(int hooktype, const char *uid);
int             notmdf(int idx, const struct fordef *def, const char *desc, const char *echoes);
int             notmodg(int idx, const struct forgrp *grpbuf);
int             notnwf(int idx, const struct fordsk *def, const char *desc, const char *echoes);
int             notnwg(int idx, const struct forgrp *grpbuf);
void            notnwm(int newtype, void *pWork, struct message *msg, const char *text);
int             notnwml(int idx, const struct message *msg, const char *text, const char *appinf);
void            notudm(int updtype, void *pWork, const struct message *msg, const char *text);
GBOOL           nxtdist(void *pWork, struct message *msg);
GBOOL           opn4cpy(void *pWork, const char *src);
char           *prf2str(char *dst, int maxlen);
void            rstafwd(void *pWork, struct message *msg);
void            setflgs(struct message *msg, const char *from);
void            setggid(struct message *msg);
GBOOL           stripit(void *pWork, struct message *msg);
void            wrtaud(void *pWork, const struct message *msg);

/* Module 4: galme_util.c */
int             acclvl(const unsigned char *p, int idx);
GBOOL           addgrpf(struct forgrp *grpbuf, unsigned short fid);
void            addhist(char *hist, const char *entry);
void            clrfrom(struct message *msg);
void            clrto(struct message *msg);
void            clrwrt(void *pWork);
void            clsutl(void);
unsigned long   cmptid(const struct message *msg);
GBOOL           delgrpf(struct forgrp *grpbuf, unsigned short fid);
int             dlstyp(const char *s);
unsigned long   emltid(const struct message *msg);
struct expinfo *exp2inf(const struct exporter *src, struct expinfo *dst);
void            inidft(void);
void            inittxtlen(void);
unsigned char   lwclch(unsigned char c);
int             neargrpi(int *cmpout, const char *target, const struct forgrp *grpbuf);
void            new2ret(char *s);
int             newmid(void);
int             nxtccidx(char *addr, const char *list, int pos);
char           *remsect(char *buf, const char *sect);
GBOOL           samepath(const char *f1, const char *f2);
GBOOL           thisexp(const char *pfx, const char *adr);
void            uclfrom(struct message *msg);
void            uclto(struct message *msg);

/* Module 5: galme_thrs.c */
void             cfthrs(unsigned short forum);
void             clsthu(void);
GBOOL            decthr(unsigned short forum, long thrid);
GBOOL            incthr(unsigned short forum, long thrid);
void             inithu(int maxcache);
unsigned short   ninthr(unsigned short forum, long thrid);
void             setthrc(unsigned short forum, long thrid, unsigned short count);
struct thrcache *sinthr(unsigned short forum, long thrid);
int              southr(struct thrcache *e);

#endif /* GALME_INT_H */
