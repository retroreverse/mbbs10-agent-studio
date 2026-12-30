/*
 * galme.h -- GALME.DLL imports for galpop3.dll.
 * Functions are in THUNKS (no dllimport); [DATA] globals use dllimport.
 */
#ifndef GALME_H
#define GALME_H

#include "wgserver.h"

#ifdef __cplusplus
extern "C" {
#endif

#define GMEWRKSZ   1536
#define MAXADR     256
#define TPCSIZ     51
#define HSTSIZ     57
#define PFXSIZ     4
#define EXPNSZ     16
#define EXPDSZ     51
#define EMLID      0U
#define FORIDC     '/'

#define PRIMSG     0x00000001L
#define EXEMPT     0x00000002L
#define RECREQ     0x00000010L
#define FILIND     0x00000020L
#define FILATT     0x00000040L
#define FILAPV     0x00000080L
#define NODEL      0x00000100L
#define NOMOD      0x00000200L
#define GMFERR     0x00000400L

#define EXPATT     0x0001
#define EXPRRR     0x0002
#define EXPPRI     0x0004
#define EXPFMT     0x0008

#define GMEAGAIN   0
#define GMEOK      1
#define GMEAFWD    2
#define GMERRG     3
#define GMEERR     (-1)
#define GMENFND    (-5)
#define GMECRD     (-9)
#define GMEMEM     (-10)
#define GMEIVA     (-11)
#define GMENOAT    (-12)
#define GMEACC     (-13)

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
#define TXTLEN _txtlen

void        init__galme(void);
void        inigmerq(void *pWork);
void        clsgmerq(void *pWork);
GBOOL       gmerqopn(void *pWork);
GBOOL       fmdir(const char *dirname);
const char *gmeGetAppInfo(void);
const char *dlname(const struct message *msg);
int         tagatt(void *pWork, const struct message *msg, char *tag);
GBOOL       gdlatt(const char *userid, char *tag);
void        inormrd(void *pWork, const char *userid, unsigned short forum, long msgid);
void        msgctx(void *pWork, long msgid);
int         readmsg(void *pWork, struct message *msg, char *text);
int         nextmsg(void *pWork, struct message *msg, char *text);
int         markread(void *pWork, struct message *msg, char *text);
int         delmsg(void *pWork);

#ifdef __cplusplus
}
#endif

#endif /* GALME_H */
