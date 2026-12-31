/* wgserver.h - MajorBBS v10 core host (WGSERVER.EXE) imported API declarations. */
#ifndef WGSERVER_H
#define WGSERVER_H

#define LONOK   0
#define LONAPP  5

#define HASMST  1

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
};

struct usracc {
    char userid[30];         /* 0x00 */
    char psword[10];         /* 0x1E */
    char usrnam[30];         /* 0x28 */
    char usrad1[30];         /* 0x46 */
    char usrad2[30];         /* 0x64 */
    char usrad3[30];         /* 0x82 */
    char usrad4[30];         /* 0xA0 */
    char usrpho[16];         /* 0xBE */
    char systyp;             /* 0xCE */
    char usrprf;             /* 0xCF */
    char ansifl;             /* 0xD0 */
    char scnwid;             /* 0xD1 */
    char scnbrk;             /* 0xD2 */
    char scnfse;             /* 0xD3 */
    char age;                /* 0xD4 */
    char sex;                /* 0xD5 */
    unsigned short credat;   /* 0xD6 */
    unsigned short usedat;   /* 0xD8 */
    short csicnt;            /* 0xDA */
    short flags;             /* 0xDC */
};

struct module {
    char pad_00[0x30];
    void (*huprou)(void);    /* 0x30 */
};

extern __declspec(dllimport) void (*hdlrst)(void);
extern __declspec(dllimport) struct user *usrptr;
extern __declspec(dllimport) int usrnum;
extern __declspec(dllimport) int nterms;
extern __declspec(dllimport) struct module **module;
extern __declspec(dllimport) void (*decusr)(void);
extern __declspec(dllimport) long deccst;
extern __declspec(dllimport) struct user *decusp;
extern __declspec(dllimport) int decusn;
extern __declspec(dllimport) struct usracc *usaptr;
extern __declspec(dllimport) char *prfbuf;
extern __declspec(dllimport) void (*loncdi)(void);
extern __declspec(dllimport) void (*hdlrlg)(void);
extern __declspec(dllimport) int actdet;
extern __declspec(dllimport) int (*chkuid)(char *userid);
extern __declspec(dllimport) int vdasiz;
extern __declspec(dllimport) char *vdatmp;
extern __declspec(dllimport) unsigned int mxmssz;

void shocst(const char *brief, const char *detail, ...);
char *xlttxv(char *buffer, int size);
struct user *usroff(int unum);
void bbsdsc(int unum);
int bbscon(int unum);
void rstmbk(void);
long lngopt(int msgnum, long floor, long ceiling);
int numopt(int msgnum, int floor, int ceiling);
short ynopt(int msgnum);
char *stgopt(int msgnum);
void setmbk(void *mb);
void *alczer(unsigned int nbytes);
char *spr(const char *ctlstg, ...);
char *getasc(int msgnum);
char *stpans(char *str);
void clrprf(void);
int haskey(const char *key);
long tfcchg(long nbytes, long credpk);
int numcdi(const char *chtype);
void *opnmsg(const char *mcvfil);

#endif
