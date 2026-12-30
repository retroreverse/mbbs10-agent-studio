/*
 * galme.h -- GALME.DLL imports for galsmtp.dll.
 * Functions are in THUNKS (no dllimport); [DATA] globals use dllimport.
 */
#ifndef GALME_H
#define GALME_H

#include "wgserver.h"

#ifdef __cplusplus
extern "C" {
#endif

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

void init__galme(void);
GBOOL alcarr(void **ppar, unsigned int itmsiz, unsigned int nitems, unsigned int blksiz);
unsigned int txtlen(void);
void inigmerq(void *pWork);
GBOOL islocal(const char *adr);
GBOOL fmdir(const char *dirname);
void gmeSetAppInfo(void *pWork, const char *appinf);
const char *ulname(const struct message *msg);
int simpsnd(const struct message *msg, const char *text, const char *filatt);
int impmsg(void *pWork, const struct message *msg, const char *text, const char *filatt);
const char *gmexinf(void);
char *tmpanam(char *dest);
GBOOL register_exp(struct exporter *expdef);

#ifdef __cplusplus
}
#endif

#endif /* GALME_H */
