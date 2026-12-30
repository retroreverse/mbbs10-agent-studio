/*
 * wgserver.h -- WGSERVER.EXE imports and structs used by GALWEBD.DLL.
 *
 * All imported functions appear in GALWEBD.DLL's THUNKS table, so they are
 * declared WITHOUT __declspec(dllimport).  All [DATA] imports use
 * extern __declspec(dllimport).
 */
#ifndef WGSERVER_H
#define WGSERVER_H

#include <stdlib.h>

#ifdef __cplusplus
extern "C" {
#endif

#ifndef MNMSIZ
#define MNMSIZ 25
#endif

#ifndef INPSIZ
#define INPSIZ 256
#endif

#ifndef GCMAXPTH
#define GCMAXPTH 261
#endif

#ifndef MAXPATH
#define MAXPATH 260
#endif

/* User runtime flags */
#ifndef NOINJO
#define NOINJO 0x00000001L
#endif
#ifndef BYEBYE
#define BYEBYE 0x00000004L
#endif
#ifndef NOGLOB
#define NOGLOB 0x00002000L
#endif

/* User classes */
#ifndef BBSPRV
#define BBSPRV 2
#endif

/* GSBL status codes */
#ifndef STSCRSTG
#define STSCRSTG 3
#endif
#ifndef CYCLE
#define CYCLE 240
#endif

/* File attributes / fileparts */
#ifndef FAMDIR
#define FAMDIR 0x10
#endif
#ifndef GCPART_EXTN
#define GCPART_EXTN 3
#endif

/* FTSCOPE event types */
#ifndef FTSINS
#define FTSINS 1
#endif
#ifndef FTSOUS
#define FTSOUS 2
#endif
#ifndef FTSCMT
#define FTSCMT 5
#endif

/* DOS packed date/time helpers */
#define ddyear(date) ((((date) >> 9) & 0x007F) + 1980)
#define ddmon(date)  (((date) >> 5) & 0x000F)
#define ddday(date)  ((date) & 0x001F)
#define dttime(hour, min, sec) (((hour) << 11) + ((min) << 5) + ((sec) >> 1))

#ifndef __DATSTM_DEFINED
#define __DATSTM_DEFINED
struct datstm {                                                       /* 0x18 bytes */
    unsigned short (*snkwin)(struct datstm *dsp);                     /* 00 */
    void (*hrsone)(struct datstm *dsp, char byte);                    /* 04 */
    unsigned short (*moveit)(struct datstm *dsp, char *srcloc,        /* 08 */
                             unsigned short nwant);
    void (*didmov)(struct datstm *dsp, unsigned short nactual);       /* 0C */
    char *snkloc;                                                     /* 10 */
    unsigned short snkmax;                                            /* 14 */
    unsigned short flags;                                             /* 16 */
};

struct bufstm {                                                       /* 0x24 bytes */
    struct datstm datstm;                                             /* 00 */
    char *buffer;                                                     /* 18 */
    unsigned int bufsiz;                                              /* 1C */
    unsigned int bufcnt;                                              /* 20 */
};
#endif /* __DATSTM_DEFINED */

struct ffblk {
    long ff_reserved;
    long ff_fsize;
    unsigned long ff_attrib;
    unsigned short ff_ftime;
    unsigned short ff_fdate;
    char ff_name[256];
};

struct user {
    unsigned long flags;     /* 0x00 */
    unsigned long tckrst;    /* 0x04 */
    unsigned long tckonl;    /* 0x08 */
    long baud;               /* 0x0C */
    int usrcls;              /* 0x10 */
    int *keys;               /* 0x14 */
    int state;               /* 0x18 */
    int substt;              /* 0x1C */
    int lofstt;              /* 0x20 */
    int usetmr;              /* 0x24 */
    int minut4;              /* 0x28 */
    int countr;              /* 0x2C */
    int pfnacc;              /* 0x30 */
    int nazapc;              /* 0x34 */
};

struct usracc {
    char userid[30];
    char rest[0x130 - 30];         /* 0x00 */
};

struct module {
    char descrp[MNMSIZ];     /* 0x00 */
    int (*lonrou)(void);     /* 0x1C */
    short (*sttrou)(void);     /* 0x20 */
    void (*stsrou)(void);    /* 0x24 */
    int (*injrou)(void);     /* 0x28 */
    short (*lofrou)(void);   /* 0x2C */
    void (*huprou)(void);    /* 0x30 */
    void (*mcurou)(void);    /* 0x34 */
    void (*dlarou)(char *);  /* 0x38 */
    void (*finrou)(void);    /* 0x3C */
};

/*--- WGSERVER.EXE [DATA] imports ----------------------------------------*/

#ifndef WGSERVER_DATA
#define WGSERVER_DATA extern __declspec(dllimport)
#endif

WGSERVER_DATA char *prfbuf;
WGSERVER_DATA struct usracc *usaptr;
WGSERVER_DATA void (*hdlrst)(void);
WGSERVER_DATA int kilipg;
WGSERVER_DATA int errcod;
WGSERVER_DATA struct user *usrptr;
WGSERVER_DATA unsigned int mxmssz;
WGSERVER_DATA unsigned long lngtck;
WGSERVER_DATA char input[INPSIZ];
WGSERVER_DATA int status;
WGSERVER_DATA int usrnum;
WGSERVER_DATA void (*shomal_hook)(void);
WGSERVER_DATA char moname[16][4];
WGSERVER_DATA int vdasiz;
WGSERVER_DATA char *vdaptr;
WGSERVER_DATA char *vdatmp;
WGSERVER_DATA int outbsz;
WGSERVER_DATA int actdet;
WGSERVER_DATA int whomon;
WGSERVER_DATA void (*ftscope)(int type, ...);
WGSERVER_DATA int nterms;
WGSERVER_DATA int othusn;
WGSERVER_DATA void *accbb;

/*--- WGSERVER.EXE thunked function imports ------------------------------*/

char *fileparts(short filpart, const char *fullname, char *dstbuf, short dstsiz);
short fndfile(struct ffblk *fb, const char *fname, int attr);
short rsvnam(const char *name);
unsigned short today(void);
unsigned short daytoday(void);
unsigned short now(void);
const char *nctime(unsigned short time);
unsigned short cofdat(unsigned short date);
unsigned short datofc(unsigned short count);
void *opnmsg(const char *mcvfil);
char *rawmsg(int msgnum);
void clsmsg(void *mbptr);
void setmbk(void *mb);
void rstmbk(void);
long lngopt(int msgnum, long floor, long ceiling);
int numopt(int msgnum, int floor, int ceiling);
short ynopt(int msgnum);
char *stgopt(int msgnum);
void *alczer(unsigned int nbytes);
void catastro(const char *string, ...);
char *ul2as(unsigned long ulongin);
short sameas(const char *stg1, const char *stg2);
short sameto(const char *shorts, const char *longs);
short samend(const char *longs, const char *ends);
char *spr(const char *ctlstg, ...);
char *stzcpy(char *dst, const char *src, unsigned int num);
char *stlcpy(char *dst, const char *src, unsigned int num);
char *stlcat(char *dst, const char *src, unsigned int num);
short alldgs(const char *string);
char *getasc(int msgnum);
char *stpans(char *str);
void galfree(void *block);
void outprf(int usrnum);
void prf(const char *fmt, ...);
void clrprf(void);
char *commas(char *intstg);
char *gmdnam(const char *mdfnam);
char *strmove(char *dst, const char *src);
int register_textvar(const char *name, char *(*varrou)(void));
int register_module(struct module *mod);
void dclvda(int size);
char *vdaoff(int unum);
void powprf(void);
void rstchn(void);
int numcdi(const char *chtype);
void bbsdsc(int unum);
char *getMsgBlk(int msgnum);
struct user *usroff(int unum);
char *xlttxv(char *buffer, int size);
void shocst(const char *brief, const char *detail, ...);
void shochl(char *legend, char sing, int attr);
int tokopt(int msgnum, ...);
char *skptwht(char *str);
char *unpad(char *str);
short validig(int c);
struct usracc *uacoff(int unum);
int onsysn(const char *userid, int *unum);
void memcata(void);
char *l2as(long val);
void dfaSetBlk(void *bb);
void dfaRstBlk(void);
short dfaAcqLock(void *rec, const void *key, int keynum, int op, int wait);
int curusr(int unum);
void byendl(int unum);

#ifdef __cplusplus
}
#endif

#endif /* WGSERVER_H */
