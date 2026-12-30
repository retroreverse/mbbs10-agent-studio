/*
 * galme.h -- GALME.DLL imports, constants, and structs for GALQWK.DLL.
 *
 * All exported functions appear in THUNKS (declared without __declspec(dllimport)).
 * Exported [DATA] variables use extern __declspec(dllimport).
 */
#ifndef GALME_H
#define GALME_H

#include "wgserver.h"

#ifdef __cplusplus
extern "C" {
#endif

#define GMEWRKSZ   1536
#define FORNSZ     16
#define MAXADR     256
#define TPCSIZ     51
#define HSTSIZ     57
#define MAXSKWD    80

/* qscfg->flags bit definitions */
#define QWKATT     0x0080

/* Message reading sequence codes */
#define ESQTOU     1
#define ESQFRU     2
#define ESQTHR     3
#define FSQFOR     4
#define FSQTHR     5
#define FSQSCN     6

/* message->flags bit definitions */
#define PRIMSG     0x00000001L
#define EXEMPT     0x00000002L
#define RECREQ     0x00000010L
#define FILIND     0x00000020L
#define FILATT     0x00000040L
#define FILAPV     0x00000080L
#define FRCLR      0x00040000L
#define TOCLR      0x00080000L

/* Forum access codes */
#define NOAXES     0
#define RDAXES     2
#define DLAXES     4
#define WRAXES     6
#define ULAXES     8

/* GME request status codes */
#define GMEAGAIN   0
#define GMEOK      1
#define GMEAFWD    2
#define GMENFND    (-5)
#define GMECRD     (-9)

/* setgmecb() callback event codes */
#define EVTNEWF    7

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

struct otscan {
    char           keywds[MAXSKWD];
    long           stmsgid;
    char           flags;
    short          nforums;
    unsigned short forlst[1];
};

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
    unsigned char  pfnlvl;
    unsigned short crdate;
    unsigned short crtime;
    unsigned short seqid;
    short          necho;
    char          *echoes;
};

typedef GBOOL (*cflfunc)(void *pWork, unsigned short forum, long msgid);

extern __declspec(dllimport) unsigned int _txtlen;
#define TXTLEN _txtlen

unsigned int        txtlen(void);
int                 inigmeu(void);
void                clsgmeu(void);
void                inigmerq(void *pWork);
void                clsgmerq(void *pWork);
void                setgmecb(void *pWork, void (*callback)(int, int));
const char         *gmexinf(void);
GBOOL               setcfl(cflfunc cflchk);
GBOOL               chkmycfl(void *pWork, unsigned short forum, long msgid);
void                setscan(void *pWork, struct otscan *newscn);
unsigned short      fstscnf(const char *userid, const struct otscan *ots);
long                fstscnm(const char *userid, const struct otscan *ots, unsigned short forum);
int                 fididx(unsigned short fid);
unsigned short      getfid(const char *name);
const char         *getfnm(unsigned short fid);
const char         *getftpc(unsigned short fid);
GBOOL               faccok(unsigned short forum);
struct qscfg       *myqsptr(void);
struct otscan      *qsc2ots(const struct qscfg *qsc, struct otscan *ots);
GBOOL               sethi(struct qscfg *qsc, unsigned short forum, long msgid);
void                isethi(struct qscfg *qsc, int idx, long msgid);
unsigned short      igetfid(const struct qscfg *qsc, int idx);
long                igethi(const struct qscfg *qsc, int idx);
long                himsgid(void);
int                 numforums(void);
const struct fordef *getdefp(unsigned short forum);
const struct fordef *fiddefp(int idx);
int                 valadr(void *pWork, const char *from, char *to, unsigned short forum);
int                 valrrr(void *pWork, const char *from, const char *to, unsigned short forum);
const char         *ulname(const struct message *msg);
const char         *dlname(const struct message *msg);
int                 gsndmsg(void *pWork, struct message *msg, const char *text,
                            const char *filatt);
int                 gmeSendMsg(void *pWork, struct message *msg, const char *text,
                               const char *filatt, const char *cclist);
int                 reply(void *pWork, struct message *msg, const char *text,
                          const char *filatt, const char *cclist);
int                 tagatt(void *pWork, const struct message *msg, char *tag);
long                msgintg(const char *tag);
unsigned short      forintg(const char *tag);
GBOOL               gdlatt(const char *userid, char *tag);
const struct message *tagmsg(char *tag);
long                firstnew(const char *userid, unsigned short forum);
void                inormrd(void *pWork, const char *userid, unsigned short forum, long msgid);
void                msgctx(void *pWork, long msgid);
void                inictx(void *pWork, const char *userid, int sequence,
                           unsigned short forum, long msgid, long thrid);
int                 readpar(void *pWork, struct message *msg, char *text);
int                 readmsg(void *pWork, struct message *msg, char *text);
int                 nextmsg(void *pWork, struct message *msg, char *text);
int                 markread(void *pWork, struct message *msg, char *text);
int                 delmsg(void *pWork);
int                 gforac(const char *uid, unsigned short fid);

#ifdef __cplusplus
}
#endif

#endif /* GALME_H */
