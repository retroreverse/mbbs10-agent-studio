/* wgserver.h - MajorBBS v10 core host (WGSERVER.EXE) imported API declarations. */
#ifndef WGSERVER_H
#define WGSERVER_H

#define UIDSIZ 30
#define PSWSIZ 10
#define NADSIZ 30
#define PHOSIZ 16
#define AXSSIZ 7
#define KEYSIZ 16
#define DATSIZ 9
#define PNMSIZ 16
#define MAXSEL 25
#define TITLSZ 43
#define MTXSIZ 400
#define NCOMTY 8
#define NAGEBK 5
#define VERSIZ 9

#define CTNUOS 2
#define DAYEXP 32

struct clstab {
    char clname[KEYSIZ];
    char nxtcls[4][KEYSIZ];
    short limcal;
    short limday;
    short dftday;
    long dbtlmt;
    unsigned short fgvday;
    short idlday;
    short flags;
    long seconds;
    unsigned short users;
    struct clstab *next;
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
    int lofstt;
    int usetmr;
    int minut4;
    int countr;
    int pfnacc;
    int nazapc;
    int linlim;
    int lingo;
    int entstt;
    struct clstab *cltptr;
    void (*polrou)(void);
    short crdrat;
};

struct usracc {
    char userid[UIDSIZ];
    char psword[PSWSIZ];
    char usrnam[NADSIZ];
    char usrad1[NADSIZ];
    char usrad2[NADSIZ];
    char usrad3[NADSIZ];
    char usrad4[NADSIZ];
    char usrpho[PHOSIZ];
    unsigned char systyp;
    unsigned char usrprf;
    unsigned char ansifl;
    unsigned char scnwid;
    unsigned char scnbrk;
    unsigned char scnfse;
    unsigned char age;
    char sex;
    unsigned short credat;
    unsigned short usedat;
    short csicnt;
    short flags;
    short access[AXSSIZ];
    long emllim;
    char prmcls[KEYSIZ];
    char curcls[KEYSIZ];
    long timtdy;
    unsigned short daystt;
    unsigned short fgvdys;
    long creds;
    long totcreds;
    long totpaid;
    char birthd[DATSIZ];
};

struct usrmnu {
    char curpag[PNMSIZ];
    char parpag[PNMSIZ];
    char selchrs[MAXSEL];
    char pages[MAXSEL][PNMSIZ];
    char optdsp[MAXSEL];
    int keyreq[MAXSEL];
    void *fp;
    char mnuttl[TITLSZ];
};

struct sysvbl {
    char key[4];
    char dspopt[6];
    long calls[8];
    char lonmsg[MTXSIZ];
    long dwnlds;
    long uplds;
    long msgtot;
    unsigned short emlopn;
    unsigned short sigopn;
    short hisign;
    char monmal;
    char savmin;
};

struct sysvb2 {
    char ky2[4];
    unsigned short matrix[NCOMTY][NAGEBK];
    short nliniu[48];
    short lstzer;
    long x25kps;
    unsigned short x25ps;
    long x25mbs;
    long x25bs;
    unsigned long numact;
    unsigned long numfem;
    unsigned long numcor;
    unsigned long numans;
    unsigned long paidpst;
    unsigned long freepst;
    long totcalls;
    short lastmcu;
};

#ifndef WGSERVER_INTERNAL
#define DLLIMP extern __declspec(dllimport)
#else
#define DLLIMP extern
#endif

DLLIMP struct usracc *usaptr;
DLLIMP struct sysvbl sv;
DLLIMP struct sysvb2 sv2;
DLLIMP int nterms;
DLLIMP int usrnum;
DLLIMP struct user *usrptr;
DLLIMP int *channel;
DLLIMP char version[];
DLLIMP char *sysstg[];
DLLIMP char *ansstg[];
DLLIMP char *bbsttl;
DLLIMP char *company;
DLLIMP char *addres1;
DLLIMP char *addres2;
DLLIMP char *dataph;
DLLIMP char *liveph;
DLLIMP char *chghour;
DLLIMP char *chgmin;

unsigned short today(void);
unsigned short now(void);
char *ncdate(unsigned short date);
char *ncdatel(unsigned short date);
char *nctime(unsigned short time);
char *ncedat(unsigned short date);
char *ncedatl(unsigned short date);
char *l2as(long longin);
char *spr(const char *fmt, ...);
char *stlcpy(char *dst, const char *src, unsigned int num);
int register_textvar(const char *name, char *(*varrou)(void));
int incusr(int unum, short iginv, short inccur);
struct usrmnu *mnuoff(int unum);

#endif
