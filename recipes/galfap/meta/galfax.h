/*
 * galfax.h -- Public API, constants, data exports, and recovered structs
 *             for GALFAX.DLL (Worldgroup Class 2/2.0 FAX API suite).
 */
#ifndef __GALFAX_H
#define __GALFAX_H

#include <stdio.h>
#include "wgserver.h"

#ifdef __cplusplus
extern "C" {
#endif

#ifdef BUILDING_GALFAX
#define FAXEXP
#else
#define FAXEXP __declspec(dllimport)
#endif

#define FAXDIR    "fax"
#define FAXPSZ    25
#define WNMSIZ    50
#define FTPSIZ    50
#define TONSIZ    30
#define LPERPG    60
#define CPERLN    80
#define TABLEN    5
#define MXQSIZ    8096
#define BARSIZ    4096
#define RBFSIZ    4
#define LBFSIZ    4096
#define BFNSIZ    (256*16)
#define SFNSIZ    (256*8)
#define INDENT    110
#define HDRSIZ    64
#define RETINC    20
#define WTSECS    600
#define CHKSIZ    512
#define CYCDLY    2
#define LNPCYC    1
#define PRCHNK    512
#define PCYDLY    2
#define FXCSIZ    2048
#define VRTRES    2
#define HORRES    2
#define FORMFD    12
#define FAXDLE    0x10
#define REVDLE    0x08
#define FAXSUB    0x1A
#define EOPMRK    0xFF
#define XONCHR    0x11
#define XOFCHR    0x13
#define NOTALW    "<not allowed>"
#define EOPSTG    "\x10\xFF"
#define DLEETX    "\x10\x03"
#define ETXCHR    '\x03'
#define DC2STG    "\x12"
#define DLEMPS    "\x10,"
#define DLEEOP    "\x10."
#define FXCMSZ    10
#define CLASS2    "2"
#define CLSS20    "2.0"
#define RTCSTR    "\x00\x08\x80"

struct faxque {
    short bldsnd;
    long  faxnum;
    char  phonum[FAXPSZ];
    char  userid[UIDSIZ];
    char  toname[TONSIZ];
    char  topic[FTPSIZ];
    long  crdchg;
    char  whndun[WNMSIZ];
    char  fillst[1];
};

extern struct faxque * FAXEXP bldtmp;
extern struct faxque * FAXEXP sndtmp;

#define TXTFIL    0x01
#define FAXFIL    0x02
#define DELFIL    0x04
#define EMLNOT    0x08

struct retque {
    long faxnum;
    int  timout;
    int  tsofar;
};

extern struct retque * FAXEXP retlst;

struct sfaxcmds {
    char ft[FXCMSZ];
    char fcl[FXCMSZ];
    char fdt[FXCMSZ];
    char fdr[FXCMSZ];
    char fet[FXCMSZ];
    char fcon[FXCMSZ];
    char fdcs[FXCMSZ];
    char fhng[FXCMSZ];
    char flid[FXCMSZ];
    char fdcc[FXCMSZ];
    char fcr[FXCMSZ];
};

struct faxchn {
    long             faxnum;
    FILE            *infp;
    FILE            *outfp;
    int              numpps;
    int              filnum;
    int              numlin;
    int              cyccnt;
    GBOOL            stdmod;
    struct sfaxcmds *fc;
    char             input[INPSIZ];
    char             fillst[1];
};

#define faxusr    ((struct faxchn *)vdaptr)
#define othfax(x) ((struct faxchn *)vdaoff(x))

struct recblk {
    FILE            *outfp;
    FILE            *infp;
    char             tmpnam[GCMAXPTH];
    char             filnam[GCMAXPTH];
    int              numpps;
    GBOOL            stdmod;
    GBOOL            gotdle;
    int              nbits;
    char             prcbuf[RBFSIZ];
    int              nbyts;
    char             linbuf[LBFSIZ];
    unsigned int     nlines;
    int              cyccnt;
    char             input[INPSIZ];
    void           (*recdun)(GBOOL ok);
    struct sfaxcmds *fc;
};

#define recusr    ((struct recblk *)vdaptr)
#define othrec(x) ((struct recblk *)vdaoff(x))

struct ttofax {
    char           line[CPERLN + 1];
    unsigned int   bsofar;
    unsigned short bitary[BARSIZ];
};

#define txtfax    ((struct ttofax *)vdatmp)

struct faxpfx {
    char prefix[FAXPSZ];
    char rplcwt[FAXPSZ];
    char keyreq[KEYSIZ];
    long baschg;
    long addchg;
};

extern struct faxpfx * FAXEXP pfxlst;

extern DFAFILE * FAXEXP quebb;
extern HMCVFILE FAXEXP quemb;

extern long FAXEXP dftbas;
extern long FAXEXP dftadd;
extern long FAXEXP intbas;
extern long FAXEXP intadd;

extern int FAXEXP faxstt;
extern int FAXEXP faxspd[NUMGRPS];
extern int FAXEXP maxfax;
extern int FAXEXP faxmod;
extern int FAXEXP faxsec;
extern int FAXEXP bghour;
extern int FAXEXP sthour;
extern int FAXEXP vrtres;
extern int FAXEXP usedch;
extern int FAXEXP faxret;
extern int FAXEXP rettim;
extern int * FAXEXP timout;

extern GBOOL FAXEXP faxcap[NUMGRPS];
extern GBOOL FAXEXP fixpup;
extern GBOOL FAXEXP tndial;
extern GBOOL FAXEXP audsuc;
extern GBOOL FAXEXP audabt;

extern char FAXEXP intlid;
extern char * FAXEXP faxkey;
extern char * FAXEXP faxfid;
extern char * FAXEXP bigfnt;
extern char * FAXEXP smlfnt;

extern char FAXEXP revtbl[];
extern unsigned short FAXEXP whtmak[];
extern unsigned short FAXEXP blkmak[];
extern unsigned short FAXEXP whttrm[];
extern unsigned short FAXEXP blktrm[];

void init__galfax(void);
GBOOL faxavl(void);
GBOOL valpho(char *phonum);
GBOOL accpho(char *phonum, char *userid);
void stppho(char *phonum);
GBOOL fixpho(char *phonum);
long baschg(char *phonum);
long addchg(char *phonum);
long totchg(long fstchg, long nxtchg, int totpps);
int txtpps(char *filnam);
int faxpps(char *filnam);
int puttxt(char *txtbuf, char *pthpre, char *filnam);
void begin_submit(char *userid, long crdchg);
void submit_cover(int totpps, char *toname, char *frname, char *ftopic);
void submit_text(char *filnam, int flags);
void submit_fax(char *filnam, int flags);
long end_submit(char *phonum, char *whndun);
long send_fax(char *filnam, char *phonum, char *userid, long totchg,
              char *toname, char *topic, char *whndun, int flags);
GBOOL receive_fax(int chan, char *filnam, void (*whndun)(GBOOL ok));
void abort_receive(int chan);
GBOOL fileiu(char *filnam);
struct faxpfx *fndpfx(char *phonum);
int frefch(void);
int frebch(void);
GBOOL addfil(char *lststg, char *newfil, int fstchr, unsigned int maxsiz);
char *getfil(char *lststg, int filnum);
int getflg(char *lststg, int filnum);
void modflg(char *lststg, int filnum, int fstchr);
unsigned int lstlen(char *lststg);
GBOOL calwdn(char *wdnstg, char *param1, long param2, GBOOL ok);
void faxnot(long faxnum, char *fidfrom, char *toname, char *topic, GBOOL ok);
char *xltnln(char *buf);

#ifdef __cplusplus
}
#endif

#endif /* __GALFAX_H */
