/* wgserver.h - MajorBBS v10 core host (WGSERVER.EXE) imported API declarations. */
#ifndef WGSERVER_H
#define WGSERVER_H

#ifdef __cplusplus
extern "C" {
#endif

#ifndef MNMSIZ
#define MNMSIZ 25
#endif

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
    char descrp[MNMSIZ];     /* 0x00 */
    int (*lonrou)(void);     /* 0x1C */
    short (*sttrou)(void);   /* 0x20 */
    void (*stsrou)(void);    /* 0x24 */
    int (*injrou)(void);     /* 0x28 */
    short (*lofrou)(void);   /* 0x2C */
    void (*huprou)(void);    /* 0x30 */
    void (*mcurou)(void);    /* 0x34 */
    void (*dlarou)(char *);  /* 0x38 */
    void (*finrou)(void);    /* 0x3C */
};

/* WGSERVER.EXE [DATA] imports */
extern __declspec(dllimport) int usrnum;
extern __declspec(dllimport) struct user *usrptr;
extern __declspec(dllimport) unsigned long lngtck;
extern __declspec(dllimport) char *margv[];
extern __declspec(dllimport) int margc;
extern __declspec(dllimport) int status;
extern __declspec(dllimport) int vdasiz;
extern __declspec(dllimport) struct usracc *usaptr;
extern __declspec(dllimport) void *vdaptr;
extern __declspec(dllimport) char *vdatmp;
extern __declspec(dllimport) int outbsz;
extern __declspec(dllimport) int actdet;
extern __declspec(dllimport) char input[];
extern __declspec(dllimport) int nterms;
extern __declspec(dllimport) void (*decusr)(void);
extern __declspec(dllimport) long deccst;
extern __declspec(dllimport) struct user *decusp;

/* WGSERVER.EXE thunked function imports */
void *opnmsg(const char *mcvfil);
void setmbk(void *mb);
void rstmbk(void);
long lngopt(int msgnum, long floor, long ceiling);
int numopt(int msgnum, int floor, int ceiling);
short ynopt(int msgnum);
char *stgopt(int msgnum);
char *alcdup(const char *str);
void *alczer(unsigned int nbytes);
char *ul2as(unsigned long val);
short sameas(const char *stg1, const char *stg2);
char *spr(const char *ctlstg, ...);
void stzcpy(char *dst, const char *src, int maxsiz);
void prfasc(int msgnum, ...);
void galfree(void *block);
void outprf(int unum);
void prf(const char *fmt, ...);
void prfmsg(int msgnum, ...);
void clrprf(void);
char *gmdnam(const char *mdffil);
int haskey(const char *key);
long tfcchg(long nbytes, long credpk);
void globalcmd(int (*cmdrou)(void));
int register_module(struct module *mod);
void dclvda(int size);
void parsin(void);
void rstrin(void);
int numonl(int modnum);
void echon(void);
void dfsthn(void);
char *getMsgBlk(int msgnum);
int globalgo(void);
void bgncnc(void);
int endcnc(void);
void cncchr(void);
void cncall(void);
void shocst(const char *brief, const char *detail, ...);

#ifdef __cplusplus
}
#endif

#endif /* WGSERVER_H */
