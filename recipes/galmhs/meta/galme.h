/*
 * galme.h -- GALME.DLL imports, constants, and structs for galmhs.dll.
 * Functions listed in THUNKS are declared without __declspec(dllimport).
 * [DATA] imports use extern __declspec(dllimport).
 */
#ifndef GALME_H
#define GALME_H

#include "wgserver.h"

#ifdef __cplusplus
extern "C" {
#endif

#define GMEWRKSZ 1536
#define MAXADR   256
#define TPCSIZ   51
#define HSTSIZ   57
#define GCMAXFNM 13
#define PFXSIZ   4
#define EXPNSZ   16
#define EXPDSZ   51
#define KEYSIZ   16

#define RECREQ   0x00000010L
#define FILATT   0x00000040L
#define FILAPV   0x00000080L

#define EXPATT   0x0001
#define EXPRRR   0x0002

#define GMEAGAIN 0
#define GMEOK    1
#define GMEAFWD  2
#define GMEERR   (-1)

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
    const char *(*helpmsg)(void);
    GBOOL (*valadr)(const char *addr);
    const char *(*attspc)(const char *to, const struct message *msg);
    int (*sndmsg)(const char *to, const struct message *msg, const char *text,
                  const char *filatt);
};

struct mhsalias {
    struct exporter exp;
    char *outmsg;
    char *outfil;
    char *inmsg;
    char *infil;
    char *outpfx;
    char *outsfx;
};

#ifndef GALME_DATA
#define GALME_DATA extern __declspec(dllimport)
#endif

/* Imported [DATA] */
GALME_DATA unsigned int _txtlen;
#define TXTLEN _txtlen

/* Imported functions (all via thunks) */
unsigned int txtlen(void);
void inigmerq(void *pWork);
GBOOL setcfl(GBOOL (*cflchk)(void *pWork, unsigned short forum, long msgid));
unsigned short getfid(const char *name);
const char *getfnm(unsigned short fid);
const char *tpcfnm(const char *tpc);
GBOOL alcarr(void **ppar, unsigned int itmsiz, unsigned int nitems, unsigned int blksiz);
GBOOL fmdir(const char *dirname);
int gsndmsg(void *pWork, struct message *msg, const char *text, const char *filatt);
int impmsg(void *pWork, struct message *msg, const char *text, const char *filatt);
void register_exp(struct exporter *exp);

/* GALMHS exports */
GBOOL register_mhsalias(struct mhsalias *alias);
GBOOL valmhs(const char *adr);
char *aliasasp(struct mhsalias *alias, const char *to, const struct message *msg);
int sndalias(struct mhsalias *alias, const char *to, const struct message *msg,
             const char *text, const char *filatt);
const char *mhsGatewayName(void);
void init__galmhs(void);

#ifdef __cplusplus
}
#endif

#endif /* GALME_H */
