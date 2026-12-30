/*
 * galme.h -- GALME.DLL imports for galnntp.dll.
 * Functions are in THUNKS (no dllimport); [DATA] globals use dllimport.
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
#define PFXSIZ     4
#define EXPNSZ     16
#define EXPDSZ     51
#define EMLID      0U
#define FORIDC     '/'
#define NOIDX      (-1)
#define ALLINF     "** ALL **"

/* Forum access codes */
#define NOAXES     0
#define RDAXES     2
#define DLAXES     4
#define WRAXES     6
#define ULAXES     8
#define COAXES     10
#define OPAXES     12
#define SYAXES     14

#define FILATT     0x00000040L
#define FILAPV     0x00000080L

#define EXPATT     0x0001

#define GMEAGAIN   0
#define GMEOK      1
#define GMENFND    (-5)

/* hook_gme() hook type codes */
#define GMEHOOK_NOT_NEWMSG  1
#define GMEHOOK_NOT_NEWMSGL 2
#define GMEHOOK_NOT_NEWFOR  3
#define GMEHOOK_NOT_UPDMSG  4
#define GMEHOOK_NOT_UPDFOR  5
#define GMEHOOK_NOT_DELMSG  6
#define GMEHOOK_NOT_DELMSGL 7
#define GMEHOOK_NOT_DELFOR  8
#define GMEHOOK_NOT_DELFORL 9

typedef void (*voidfunc)(void);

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

#ifndef GALME_DATA
#define GALME_DATA extern __declspec(dllimport)
#endif

GALME_DATA unsigned int _txtlen;

GBOOL              hook_gme(int hooktype, voidfunc hookfunc);
void               inigmerq(void *pWork);
void               clsgmerq(void *pWork);
GBOOL              gmerqopn(void *pWork);
int                fididx(unsigned short fid);
GBOOL              fmdir(const char *dirname);
void               gmePlainText(char *text);
void               gmeSetAppInfo(void *pWork, const char *appinf);
const char        *gmeGetAppInfo(void);
int                numforums(void);
const struct fordef *getdefp(unsigned short forum);
const struct fordef *fiddefp(int idx);
const struct fordef *nxtdefp(const char *name);
const char        *dlname(const struct message *msg);
void               inormrd(void *pWork, const char *userid, unsigned short forum, long msgid);
int                gmeGReadGlob(void *pWork, const struct globid *globid, struct message *msg, char *text);
int                grdmsg(void *pWork, int direct, struct message *msg, char *text);
int                gmeGDeleteMsg(void *pWork);
void               register_exp(struct exporter *expdef);
void               init__galme(void);
int                impmsg(void *pWork, struct message *msg, const char *text, const char *filatt);
void               gmeForceEcho(void *pWork);
const char        *getfnm(unsigned short fid);

#ifdef __cplusplus
}
#endif

#endif /* GALME_H */
