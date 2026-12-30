/*
 * wgserver.h -- WGSERVER.EXE imports, constants, and structs for galtlc.dll.
 *
 * All imported functions listed in cmp\analysis.txt THUNKS are declared WITHOUT
 * __declspec(dllimport) so the linker generates jmp [IAT] thunks.
 * All imported [DATA] variables use extern __declspec(dllimport).
 */
#ifndef WGSERVER_H
#define WGSERVER_H

#ifdef __cplusplus
extern "C" {
#endif

#define INPSIZ   256
#define MNMSIZ   25
#define UIDSIZ   30
#define PSWSIZ   10
#define NADSIZ   30
#define PHOSIZ   16
#define KEYSIZ   16
#define DATSIZ   9
#define AXSSIZ   7

#define SIDSIZ   5
#define AIDSIZ   9
#define SFXSIZ   40

#define INJOIP   0x00000002L
#define X2MAIN   0x00000400L
#define CONCEX   0x00000800L
#define NOGLOB   0x00002000L
#define INVISB   0x00004000L
#define ISGCSU   0x00800000L

#define MASTER   0x40
#define ANSON    1

#define CVTFLD_END      0x0
#define CVTFLD_CHAR     0x1
#define CVTFLD_SHORT    0x2
#define CVTFLD_LONG     0x3
#define CVTFLD_DOUBLE   0x5
#define CVTSUBFLD_RTEXT 0x00010000L
#define CVTFLD_RTEXT    (CVTFLD_CHAR | CVTSUBFLD_RTEXT)

typedef short GBOOL;
typedef void *HMCVFILE;

struct flddef {
    unsigned long type;         /* 0x00 */
    int nelem;                  /* 0x04 */
    int offset;                 /* 0x08 */
    struct flddef *substruct;   /* 0x0C */
};

struct clstab {
    char clname[KEYSIZ];
};

struct user {
    unsigned long flags;        /* 0x00 */
    unsigned long tckrst;       /* 0x04 */
    unsigned long tckonl;       /* 0x08 */
    long baud;                  /* 0x0C */
    int usrcls;                 /* 0x10 */
    int *keys;                  /* 0x14 */
    int state;                  /* 0x18 */
    int substt;                 /* 0x1C */
    int lofstt;                 /* 0x20 */
    int usetmr;                 /* 0x24 */
    int minut4;                 /* 0x28 */
    int countr;                 /* 0x2C */
    int pfnacc;                 /* 0x30 */
    int nazapc;                 /* 0x34 */
    int linlim;                 /* 0x38 */
    int lingo;                  /* 0x3C */
    int entstt;                 /* 0x40 */
    struct clstab *cltptr;      /* 0x44 */
    void (*polrou)(void);       /* 0x48 */
    short crdrat;               /* 0x4C */
};

struct usracc {
    char userid[UIDSIZ];        /* 0x00 */
    char psword[PSWSIZ];        /* 0x1E */
    char usrnam[NADSIZ];        /* 0x28 */
    char usrad1[NADSIZ];        /* 0x46 */
    char usrad2[NADSIZ];        /* 0x64 */
    char usrad3[NADSIZ];        /* 0x82 */
    char usrad4[NADSIZ];        /* 0xA0 */
    char usrpho[PHOSIZ];        /* 0xBE */
    char systyp;                /* 0xCE */
    char usrprf;                /* 0xCF */
    unsigned char ansifl;       /* 0xD0 */
    unsigned char scnwid;       /* 0xD1 */
    unsigned char scnbrk;       /* 0xD2 */
    unsigned char scnfse;       /* 0xD3 */
    unsigned char age;          /* 0xD4 */
    char sex;                   /* 0xD5 */
    unsigned short credat;      /* 0xD6 */
    unsigned short usedat;      /* 0xD8 */
    short csicnt;               /* 0xDA */
    short flags;                /* 0xDC */
    short access[AXSSIZ];       /* 0xDE */
    long emllim;                /* 0xEC */
    char prmcls[KEYSIZ];        /* 0xF0 */
    char curcls[KEYSIZ];        /* 0x100 */
    long timtdy;                /* 0x110 */
    unsigned short daystt;      /* 0x114 */
    unsigned short fgvdys;      /* 0x116 */
    long creds;                 /* 0x118 */
    long totcreds;              /* 0x11C */
    long totpaid;               /* 0x120 */
    char birthd[DATSIZ];        /* 0x124 */
};

struct module {
    char descrp[MNMSIZ];        /* 0x00 */
    short (*lonrou)(void);      /* 0x1C */
    short (*sttrou)(void);      /* 0x20 */
    void (*stsrou)(void);       /* 0x24 */
    short (*injrou)(void);      /* 0x28 */
    short (*lofrou)(void);      /* 0x2C */
    void (*huprou)(void);       /* 0x30 */
    void (*mcurou)(void);       /* 0x34 */
    void (*dlarou)(char *uid);  /* 0x38 */
    void (*finrou)(void);       /* 0x3C */
};

struct saunam {
    char sysid[SIDSIZ];         /* 0x00 */
    char appid[AIDSIZ];         /* 0x05 */
    char usrid[UIDSIZ];         /* 0x0E */
    char flags;                 /* 0x2C */
    char suffix[SFXSIZ];        /* 0x2D */
};

struct agent {
    char appid[AIDSIZ];                                                      /* 0x00 */
    void (*read)(int direction, struct saunam *dpknam);                      /* 0x0C */
    void (*write)(struct saunam *dpknam, unsigned short length, void *value);/* 0x10 */
    void (*xferdone)(void);                                                  /* 0x14 */
    void (*abort)(void);                                                     /* 0x18 */
};

/* Imported [DATA] variables */
extern __declspec(dllimport) struct flddef longFDA[];
extern __declspec(dllimport) struct flddef rtextFDA[];
extern __declspec(dllimport) char *prfbuf;
extern __declspec(dllimport) int (*parsePageCmdRou)(char *pageCmdBuf, void *pageCmdInfo);
extern __declspec(dllimport) void (*hdlPageCmdRou)(int pageCode, void *pageCmdInfo);
extern __declspec(dllimport) void (*spageset)(GBOOL on, GBOOL ok);
extern __declspec(dllimport) void (*tjoinrou)(unsigned short forum);
extern __declspec(dllimport) unsigned char eurmsk;
extern __declspec(dllimport) char *margv[];
extern __declspec(dllimport) char *margn[];
extern __declspec(dllimport) int margc;
extern __declspec(dllimport) int (*pageset)(void);
extern __declspec(dllimport) int pfnlvl;
extern __declspec(dllimport) char msysid[];
extern __declspec(dllimport) char input[];
extern __declspec(dllimport) struct saunam *namtmp;
extern __declspec(dllimport) char *rsptmp;
extern __declspec(dllimport) void (*setpfn)(char *inp);
extern __declspec(dllimport) struct user *othusp;
extern __declspec(dllimport) struct user *usrptr;
extern __declspec(dllimport) int othusn;
extern __declspec(dllimport) int usrnum;
extern __declspec(dllimport) int nterms;
extern __declspec(dllimport) struct usracc *othuap;
extern __declspec(dllimport) struct usracc *usaptr;

/* Imported functions (all via thunks -- no __declspec(dllimport)) */
GBOOL qroom(int unum, int reqs);
void cycleme(void (*cycaddr)(void));
void rsp2read(struct saunam *name, unsigned short length, void *value, struct flddef *fda);
void rsp2write(GBOOL ok, unsigned short length, void *data, struct flddef *fda);
void senddpk(int chan, char *dstapp, int priority, struct saunam *dpknam, unsigned short length, void *value, struct flddef *fda);
GBOOL stdchk(char *key);
void rejectreq(void);
void r2wprf(GBOOL ok);
char *cnvs2d(struct saunam *saunam);
void cnvd2s(char *dsau, struct saunam *saunam);
void dfsthn(void);
HMCVFILE opnmsg(const char *mcvfil);
void clsmsg(HMCVFILE mbptr);
long lngopt(int msgnum, long floor, long ceiling);
int numopt(int msgnum, int floor, int ceiling);
void rtkick(int delay, void (*dstrou)(void));
void *alczer(unsigned int nbytes);
char *stzcpy(char *dst, const char *src, unsigned int num);
void outprf(int unum);
char *gmdnam(const char *mdfnam);
int register_module(struct module *mod);
void condex(void);
struct usracc *uacoff(int unum);
void rstrin(void);
void rstrxf(void);
void register_agent(struct agent *agdptr);
void catastro(const char *fmt, ...);
void clrprf(void);
void clrmlt(void);
void outmlt(int unum);
void prfmlt(int msgnum, ...);
void byenow();
GBOOL injoth(void);
void curusr(int uno);
int haskey(const char *lock);
int hasmkey(int mnum);
void prfmsg(int msgnum, ...);
void prf(const char *fmt, ...);
char *skpwrd(char *cp);
char *skpwht(const char *cp);
void c2bcpy(char *dst, const char *src, unsigned int len);
void b2ccpy(char *dst, const char *src, unsigned int len);
char *stlcpy(char *dst, const char *src, unsigned int num);
char *spr(const char *ctlstg, ...);
GBOOL sameto(const char *shorts, const char *longs);
GBOOL sameas(const char *stg1, const char *stg2);
char *stgopt(int msgnum);
GBOOL ynopt(int msgnum);
void register_dpkfda(char *appid, char *key, struct flddef *fda);
struct user *usroff(int unum);
int onsys(const char *uid);
void hook_shutdown(void (*finrou)(void));
void hook_disconnect(void (*huprou)(void));
void howbuy(void);
void setmbk(HMCVFILE mb);
long lngval(const void *p);
void injacr(void);

#ifdef __cplusplus
}
#endif

#endif /* WGSERVER_H */
