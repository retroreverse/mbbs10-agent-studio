/* wgserver.h - MajorBBS v10 core host (WGSERVER.EXE) imported API declarations. */
#ifndef WGSERVER_H
#define WGSERVER_H

#define MNMSIZ 25
#define UIDSIZ 30

#define CYCLE  240                 /* cycle pseudo-status (btuinj)         */
#define ABOIP  0x00008000L          /* flags: abort output in progress      */
#define WSGCSU 0x01000000L          /* flags: C/S client now in ASCII mode  */
#define ANSON  1                   /* usracc.ansifl: ANSI enabled          */

#define MPGHDR 533                 /* WGSMAJOR: module page header         */

typedef short GBOOL;
typedef void *HMCVFILE;
typedef void *DFAFILE;

struct module {
    char descrp[MNMSIZ];
    int (*lonrou)(void);
    int (*sttrou)(void);
    void (*stsrou)(void);
    int (*injrou)(void);
    short (*lofrou)(void);
    void (*huprou)(void);
    void (*mcurou)(void);
    void (*dlarou)(char *uid);
    void (*finrou)(void);
};

struct user {
    unsigned long flags;
    unsigned long tckrst;
    unsigned long tckonl;
    long baud;
    int usrcls;
    int *keys;
    int state;
    int substt;
};

/* Leading portion of the user account record (MAJORBBS.H struct usracc) */
struct usracc {
    char userid[UIDSIZ];
    char psword[10];
    char usrnam[30];
    char usrad1[30];
    char usrad2[30];
    char usrad3[30];
    char usrad4[30];
    char usrpho[16];
    char systyp;
    char usrprf;
    unsigned char ansifl;
    unsigned char scnwid;
};

/* File search block (fndfile) */
struct ffblk {
    long ff_reserved;
    long ff_fsize;
    unsigned long ff_attrib;
    unsigned short ff_ftime;
    unsigned short ff_fdate;
    char ff_name[260];
};

#define DLLIMP extern __declspec(dllimport)

DLLIMP char *prfbuf;
DLLIMP struct usracc *usaptr;
DLLIMP int usrnum;
DLLIMP struct user *usrptr;
DLLIMP HMCVFILE mjrmb;
DLLIMP int status;
DLLIMP char *vdaptr;
DLLIMP DFAFILE genbb;              /* generic user data file               */
DLLIMP int outbsz;                 /* output buffer size                   */

GBOOL fndfile(struct ffblk *fb, const char *fname, int attr);
HMCVFILE opnmsg(const char *mcvfil);
void clsmsg(HMCVFILE mbptr);
void setmbk(HMCVFILE mb);
void rstmbk(void);
GBOOL ynopt(int msgnum);
char *stgopt(int msgnum);
void dfaSetBlk(DFAFILE bbptr);
void dfaRstBlk(void);
GBOOL dfaAcqLock(void *recptr, const void *key, short keynum, unsigned short obtopt, unsigned short loktyp);
void dfaUpdateV(void *recptr, unsigned short length);
void dfaInsertV(void *recptr, unsigned short length);
void *alcmem(unsigned int size);
char *mdfgets(char *buf, int size, void *fp);
GBOOL sameas(const char *stg1, const char *stg2);
GBOOL samend(const char *longs, const char *ends);
char *stzcpy(char *dst, const char *src, unsigned int num);
void outprf(int unum);
void prf(const char *fmt, ...);
void prfmsg(int msgnum, ...);
void clrprf(void);
char *gmdnam(const char *mdfnam);
void xltctls(char *txtbuf);
int register_module(struct module *mod);
void dclvda(int size);
void injacr(void);
void rstrxf(void);
void dfsthn(void);

#define dfaAcqEQ(r, k, n) dfaAcqLock((r), (k), (n), 5, 0)

#endif
