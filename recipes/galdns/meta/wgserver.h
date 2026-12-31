/* wgserver.h - MajorBBS v10 core host (WGSERVER.EXE) imported API declarations. */
#ifndef WGSERVER_H
#define WGSERVER_H

#define MNMSIZ 25
#define INPSIZ 256

#define INJOIP 0x00000002L
#define MASTER 0x00000040L
#define ABOIP  0x00008000L

#define FTSINS 1
#define FTSOUS 2
#define FTSCMT 5

typedef short GBOOL;
typedef void *HMCVFILE;

struct user {
    unsigned long flags;     /* 0x00 */
    unsigned long tckrst;    /* 0x04 */
    unsigned long tckonl;    /* 0x08 */
    long baud;               /* 0x0C */
    int usrcls;              /* 0x10 */
    int *keys;               /* 0x14 */
    int state;               /* 0x18 */
    int substt;              /* 0x1C */
};

struct module {
    char descrp[MNMSIZ];     /* 0x00 */
    short (*lonrou)(void);   /* 0x1C */
    short (*sttrou)(void);   /* 0x20 */
    void (*stsrou)(void);    /* 0x24 */
    short (*injrou)(void);   /* 0x28 */
    short (*lofrou)(void);   /* 0x2C */
    void (*huprou)(void);    /* 0x30 */
    void (*mcurou)(void);    /* 0x34 */
    void (*dlarou)(char *);  /* 0x38 */
    void (*finrou)(void);    /* 0x3C */
};

#ifndef WGSERVER_INTERNAL
#define WGS_DATA extern __declspec(dllimport)
#else
#define WGS_DATA extern
#endif

WGS_DATA char *prfbuf;
WGS_DATA int nterms;
WGS_DATA char input[];
WGS_DATA int vdasiz;
WGS_DATA char *vdatmp;
WGS_DATA int whomon;
WGS_DATA void (*ftscope)(int, ...);
WGS_DATA struct user *usrptr;
WGS_DATA char *margv[];
WGS_DATA int margc;
WGS_DATA char *vdaptr;
WGS_DATA int usrnum;

void dfsthn(void);
short shtval(const void *ptr);
void shtset(void *ptr, short value);
HMCVFILE opnmsg(const char *mcvfil);
void setmbk(HMCVFILE mb);
void rstmbk(void);
GBOOL ynopt(int msgnum);
char *stgopt(int msgnum);
void rtkick(int delay, void (*dstrou)(void));
char *firstwd(char *string);
char *nextwd(void);
char *alcdup(const char *stg);
void *alczer(unsigned int nbytes);
void catastro(const char *string, ...);
GBOOL sameas(const char *stg1, const char *stg2);
char *spr(const char *ctlstg, ...);
char *stzcpy(char *dst, const char *src, unsigned int num);
char *skpwht(const char *cp);
GBOOL alldgs(const char *string);
char *unpad(char *cp);
void outprf(int unum);
void prfmsg(int msgnum, ...);
void clrprf(void);
char *gmdnam(const char *mdfnam);
void globalcmd(int (*rouptr)(void));
int register_textvar(const char *name, char *(*varrou)(void));
int register_module(struct module *mod);
void dclvda(int size);
void parsin(void);
void rstrin(void);
void curusr(int uno);
char *getMsgBlk(int msgnum);
int globalgo(void);
void bgncnc(void);
int endcnc(void);
char cncchr(void);
char *cncall(void);

#endif /* WGSERVER_H */
