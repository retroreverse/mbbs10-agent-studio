/*
 * wgserver.h -- WGSERVER.EXE ordinal imports used by GALTCPIP.DLL.
 *
 * All imported functions appear in GALTCPIP.DLL's THUNKS table, so they are
 * declared WITHOUT __declspec(dllimport).  All [DATA] imports use
 * extern __declspec(dllimport).
 */
#ifndef WGSERVER_H
#define WGSERVER_H

#ifdef __cplusplus
extern "C" {
#endif

#ifndef MNMSIZ
#define MNMSIZ 25
#endif

#ifndef ACTIVE
#define ACTIVE 0x00000020L
#endif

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

struct module {
    char descrp[MNMSIZ];     /* 0x00 */
    int (*lonrou)(void);     /* 0x1C */
    int (*sttrou)(void);     /* 0x20 */
    void (*stsrou)(void);    /* 0x24 */
    int (*injrou)(void);     /* 0x28 */
    short (*lofrou)(void);   /* 0x2C */
    void (*huprou)(void);    /* 0x30 */
    void (*mcurou)(void);    /* 0x34 */
    void (*dlarou)(char *);  /* 0x38 */
    void (*finrou)(void);    /* 0x3C */
};

/*--- WGSERVER.EXE [DATA] imports ----------------------------------------*/

extern __declspec(dllimport) int nterms;
extern __declspec(dllimport) int usrnum;
extern __declspec(dllimport) void (*hdlrst)(void);
extern __declspec(dllimport) int vdasiz;
extern __declspec(dllimport) char *vdatmp;
extern __declspec(dllimport) int outbsz;
extern __declspec(dllimport) struct module **module;
extern __declspec(dllimport) struct user *usrptr;
extern __declspec(dllimport) int *channel;
extern __declspec(dllimport) unsigned long lngtck;
extern __declspec(dllimport) int kilipg;
extern __declspec(dllimport) void (*syscyc)(void);
extern __declspec(dllimport) int actdet;
extern __declspec(dllimport) int errcod;

/*--- WGSERVER.EXE thunked function imports ------------------------------*/

void *alczer(unsigned int nbytes);
void *alcrsz(void *mptr, unsigned int oldsize, unsigned int newsize);
void galfree(void *block);
unsigned short swbufs(struct datstm *dsp);
void hobufs(struct datstm *dsp, char byte);
unsigned long ulngval(const void *p);
void *opnmsg(const char *mcvfil);
int numopt(int msgnum, int floor, int ceiling);
short ynopt(int msgnum);
char *stgopt(int msgnum);
void *alcmem(unsigned int size);
void catastro(const char *string, ...);
char *l2as(long longin);
short sameas(const char *stg1, const char *stg2);
char *spr(const char *ctlstg, ...);
void clrprf(void);
void dmbufs(struct datstm *dsp, unsigned short nactual);
int register_textvar(const char *name, char *(*varrou)(void));
void byendl(int msgnum, ...);
int bbsfvc(const char *chtype);
int numcdi(const char *chtype);
int numliccdi(const char *chtype);
void bbsdsc(int unum);
void curusr(int uno);
char *getMsgBlk(int msgnum);
struct user *usroff(int unum);
void shocst(const char *brief, const char *detail, ...);

#ifdef __cplusplus
}
#endif

#endif /* WGSERVER_H */
