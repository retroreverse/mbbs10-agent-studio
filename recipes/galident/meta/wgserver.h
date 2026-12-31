/* wgserver.h - MajorBBS v10 core host (WGSERVER.EXE) imported API declarations. */
#ifndef WGSERVER_H
#define WGSERVER_H

#define MNMSIZ 25
#define UIDSIZ 30

#define BBSPRV 2                   /* usrcls: BBS-private (internal) user  */
#define RING   1                   /* status: ringing / lost carrier       */
#define CYCLE  240
#define NOINJO 0x00000001L         /* flags: no injected messages          */
#define NOGLOB 0x00002000L         /* flags: no global commands            */

typedef short GBOOL;
typedef void *HMCVFILE;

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

struct usracc {
    char userid[UIDSIZ];
};

#define DLLIMP extern __declspec(dllimport)

DLLIMP struct user *usrptr;
DLLIMP unsigned int mxmssz;
DLLIMP char input[];
DLLIMP int status;
DLLIMP char *vdaptr;
DLLIMP char *vdatmp;
DLLIMP int outbsz;
DLLIMP char *prfbuf;
DLLIMP struct usracc *usaptr;
DLLIMP int kilipg;                 /* system shutdown in progress          */
DLLIMP int errcod;
DLLIMP int usrnum;

HMCVFILE opnmsg(const char *mcvfil);
void clsmsg(HMCVFILE mbptr);
void setmbk(HMCVFILE mb);
int numopt(int msgnum, int floor, int ceiling);
GBOOL ynopt(int msgnum);
char *spr(const char *fmt, ...);
char *stzcpy(char *dst, const char *src, unsigned int num);
char *getasc(int msgnum);
char *msgscan(const char *msgfil, const char *vblnam);
char *stpans(char *str);
void outprf(int unum);
void prfmsg(int msgnum, ...);
void clrprf(void);
char *gmdnam(const char *mdfnam);
char *skptwht(const char *string);
struct usracc *uacoff(int unum);
int register_module(struct module *mod);
void dclvda(int size);
void rstrin(void);
void byendl(int msgnum, ...);
void rstchn(void);
int numcdi(const char *chtype);
int numonl(int state);
void stansi(void);
char *xlttxv(char *buffer, int size);
void shocst(const char *brief, const char *detail, ...);
void shochl(const char *legend, char sing, int attr);

#endif
