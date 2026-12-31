/* wgserver.h - MajorBBS v10 core host (WGSERVER.EXE) imported API declarations. */
#ifndef WGSERVER_H
#define WGSERVER_H

#ifndef DLLIMP
#define DLLIMP __declspec(dllimport)
#endif

#define MNMSIZ  25
#define UIDSIZ  30
#define XRFSIZ  15
#define INPSIZ  256

#define VACANT  0
#define ONLINE  1
#define BBSPRV  2
#define SUPIPG  3

#define CYCLE   240

#define NOINJO  0x00000001L
#define NOGLOB  0x00002000L
#define INVISB  0x00004000L

#define UIDFND  0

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

struct uidxrf {
    char xrfstg[XRFSIZ + 1];
    char userid[UIDSIZ];
};

struct module {
    char descrp[MNMSIZ];
    short (*lonrou)(void);
    short (*sttrou)(void);
    void (*stsrou)(void);
    short (*injrou)(void);
    short (*lofrou)(void);
    void (*huprou)(void);
    void (*mcurou)(void);
    void (*dlarou)(char *uid);
    void (*finrou)(void);
};

struct datstm {
    unsigned short (*snkwin)(struct datstm *dsp);
    void (*hrsone)(struct datstm *dsp, char byte);
    unsigned short (*moveit)(struct datstm *dsp, char *srcloc, unsigned short nwant);
    void (*didmov)(struct datstm *dsp, unsigned short nactual);
    char *snkloc;
    unsigned short snkmax;
    unsigned short flags;
};

struct bufstm {
    struct datstm datstm;
    char *buffer;
    unsigned int bufsiz;
    unsigned int bufcnt;
};

DLLIMP extern unsigned int mxmssz;
DLLIMP extern char *prfbuf;
DLLIMP extern int kilipg;
DLLIMP extern int errcod;
DLLIMP extern struct uidxrf uidxrf;
DLLIMP extern int nterms;
DLLIMP extern struct usracc *usaptr;
DLLIMP extern int usrnum;
DLLIMP extern int othusn;
DLLIMP extern struct user *usrptr;
DLLIMP extern char input[];
DLLIMP extern char *margv[];
DLLIMP extern int margc;
DLLIMP extern int status;
DLLIMP extern char *vdaptr;
DLLIMP extern int outbsz;

void *opnmsg(const char *mcvfil);
void clsmsg(void *mbptr);
void setmbk(void *mb);
int numopt(int msgnum, int floor, int ceiling);
short ynopt(int msgnum);
char *stgopt(int msgnum);
short isuidc(int c);
short sameas(const char *stg1, const char *stg2);
char *spr(const char *ctlstg, ...);
char *stzcpy(char *dst, const char *src, unsigned int num);
char *getasc(int msgnum);
char *stpans(char *str);
char *strrpl(char *str, char och, char nch);
void outprf(int unum);
void prfmsg(int msgnum, ...);
void clrprf(void);
char *gmdnam(const char *filnam);
int uhskey(const char *uid, const char *key);
int haskey(const char *key);
int register_module(struct module *mod);
void dclvda(int size);
void hdlinp(void);
void clrxrf(void);
int hdluid(char *stg);
int onsys(const char *uid);
void parsin(void);
void rstrin(void);
void byenow(int msgnum, ...);
void rstchn(void);
int numcdi(const char *chtype);
int numonl(int state);
void stansi(void);
void curusr(int uno);
char *xlttxv(char *buffer, int size);
void shocst(const char *brief, const char *detail, ...);
void shochl(const char *legend, unsigned char sing, int attr);

#endif
