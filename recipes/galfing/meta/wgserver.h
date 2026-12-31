/* wgserver.h - MajorBBS v10 core host (WGSERVER.EXE) imported API declarations. */
#ifndef WGSERVER_H
#define WGSERVER_H

#define MNMSIZ 25
#define INPSIZ 256

#define INJOIP 0x00000002L
#define MASTER 0x00000040L
#define ABOIP  0x00008000L

#define CYCLE  240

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

extern __declspec(dllimport) unsigned long lngtck;
extern __declspec(dllimport) char *margv[];
extern __declspec(dllimport) int margc;
extern __declspec(dllimport) int status;
extern __declspec(dllimport) char *vdaptr;
extern __declspec(dllimport) struct user *usrptr;
extern __declspec(dllimport) char input[];
extern __declspec(dllimport) char *vdatmp;
extern __declspec(dllimport) int outbsz;
extern __declspec(dllimport) int actdet;
extern __declspec(dllimport) int usrnum;

void *opnmsg(const char *mcvfil);
void setmbk(void *mb);
void rstmbk(void);
int numopt(int msgnum, int floor, int ceiling);
short ynopt(int msgnum);
char *ul2as(unsigned long ulongin);
short sameas(const char *stg1, const char *stg2);
char *stzcpy(char *dst, const char *src, unsigned int num);
char *strstp(char *str, char ch);
char *strrpl(char *str, char och, char nch);
int memstp(char *block, int nbytes, char byt);
void outprf(int unum);
void prf(const char *fmt, ...);
void prfmsg(int msgnum, ...);
void clrprf(void);
char *gmdnam(const char *mdfnam);
int dedcrd(long amt, short asmuch);
int tstcrd(long amt);
void howbuy(void);
void globalcmd(int (*rouptr)(void));
int register_module(struct module *mod);
void dclvda(int size);
void parsin(void);
void rstrin(void);
int numonl(int state);
void dfsthn(void);
int globalgo(void);
void bgncnc(void);
int endcnc(void);
char cncchr(void);
char *cncall(void);
void shocst(const char *brief, const char *detail, ...);

#endif
