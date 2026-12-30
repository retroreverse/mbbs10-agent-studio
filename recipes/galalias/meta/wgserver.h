/*
 * wgserver.h -- WGSERVER.EXE imports, constants, and structs for galalias.dll.
 * Functions listed in THUNKS are declared without __declspec(dllimport).
 * [DATA] imports use extern __declspec(dllimport).
 */
#ifndef WGSERVER_H
#define WGSERVER_H

#ifdef __cplusplus
extern "C" {
#endif

#define MNMSIZ   25
#define INPSIZ   256
#define UIDSIZ   30
#define PSWSIZ   10
#define NADSIZ   30
#define PHOSIZ   16
#define XRFSIZ   15
#define KEYSIZ   16
#define DATSIZ   9

#define SIDSIZ   5
#define AIDSIZ   9
#define SFXSIZ   40

#define LNGSIZ   16
#define LNGDSC   51
#define LNGEDT   41
#define LNGEXT   5
#define LNGYN    13

#define STGLEN   ((unsigned short)0xFFFF)

#define INJOIP   0x00000002L
#define X2MAIN   0x00000400L

#define UIDFND   0
#define UIDPMT   -1
#define UIDCAL   -2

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

struct usracc {
    char userid[UIDSIZ];     /* 0x00 */
    char psword[PSWSIZ];     /* 0x1E */
    char usrnam[NADSIZ];     /* 0x28 */
    char usrad1[NADSIZ];     /* 0x46 */
    char usrad2[NADSIZ];     /* 0x64 */
    char usrad3[NADSIZ];     /* 0x82 */
    char usrad4[NADSIZ];     /* 0xA0 */
    char usrpho[PHOSIZ];     /* 0xBE */
    char systyp;             /* 0xCE */
    char usrprf;             /* 0xCF */
    unsigned char ansifl;    /* 0xD0 */
    unsigned char scnwid;    /* 0xD1 */
    unsigned char scnbrk;    /* 0xD2 */
    unsigned char scnfse;    /* 0xD3 */
    unsigned char age;       /* 0xD4 */
    char sex;                /* 0xD5 */
    unsigned short credat;   /* 0xD6 */
    unsigned short usedat;   /* 0xD8 */
    short csicnt;            /* 0xDA */
    short flags;             /* 0xDC */
    short access[7];         /* 0xDE */
    long emllim;             /* 0xEC */
    char prmcls[KEYSIZ];     /* 0xF0 */
    char curcls[KEYSIZ];     /* 0x100 */
    long timtdy;             /* 0x110 */
    unsigned short daystt;   /* 0x114 */
    unsigned short fgvdys;   /* 0x116 */
    long creds;              /* 0x118 */
    long totcreds;           /* 0x11C */
    long totpaid;            /* 0x120 */
    char birthd[DATSIZ];     /* 0x124 */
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

struct lingo {
    char name[LNGSIZ];       /* 0x00 */
    char desc[LNGDSC];       /* 0x10 */
    char extans[LNGEXT];     /* 0x43 */
    char extasc[LNGEXT];     /* 0x48 */
    char extibm[LNGEXT];     /* 0x4D */
    char editor[LNGEDT];     /* 0x52 */
    char yes[LNGYN];         /* 0x7B */
    char no[LNGYN];          /* 0x88 */
};

struct uidxrf {
    char xrfstg[XRFSIZ + 1]; /* 0x00 */
    char userid[UIDSIZ];     /* 0x10 */
};

struct flddef {
    unsigned long type;      /* 0x00 */
    int nelem;               /* 0x04 */
    int offset;              /* 0x08 */
    struct flddef *substruct;/* 0x0C */
};

struct dfablk {
    long posblk[32];         /* 0x00 */
    char *filnam;            /* 0x80 */
    unsigned short reclen;   /* 0x84 */
    char *key;               /* 0x88 */
    char *data;              /* 0x8C */
    short lastkn;            /* 0x90 */
    unsigned short keylns[24];
    struct flddef *flddefList[24];
    unsigned short unpackKeySiz[24];
};

typedef struct dfablk DFAFILE;

struct saunam {
    char sysid[SIDSIZ];      /* 0x00 */
    char appid[AIDSIZ];      /* 0x05 */
    char usrid[UIDSIZ];      /* 0x0E */
    char flags;              /* 0x2C */
    char suffix[SFXSIZ];     /* 0x2D */
};

struct agent {
    char appid[AIDSIZ];                                        /* 0x00 */
    void (*read)(int direction, struct saunam *dpknam);        /* 0x0C */
    void (*write)(struct saunam *dpknam, unsigned short length, void *value); /* 0x10 */
    void (*xferdone)(void);                                    /* 0x14 */
    void (*abort)(void);                                       /* 0x18 */
};

/* Imported [DATA] variables */
#ifdef WGSERVER_NO_DLLIMPORT
#define WGSERVER_DATA extern
#else
#define WGSERVER_DATA extern __declspec(dllimport)
#endif

WGSERVER_DATA int clingo;
WGSERVER_DATA struct lingo **languages;
WGSERVER_DATA char *prfbuf;
WGSERVER_DATA struct usracc *usaptr;
WGSERVER_DATA struct uidxrf uidxrf;
WGSERVER_DATA DFAFILE *accbb;
WGSERVER_DATA int nterms;
WGSERVER_DATA int usrnum;
WGSERVER_DATA struct user *usrptr;
WGSERVER_DATA char input[];
WGSERVER_DATA char *margv[];
WGSERVER_DATA int margc;
WGSERVER_DATA int numcat;
WGSERVER_DATA void (*hdlrst)(void);
WGSERVER_DATA char *vdaptr;
WGSERVER_DATA char *vdatmp;
WGSERVER_DATA char *syskey;
WGSERVER_DATA int maxcat;
WGSERVER_DATA char *rsptmp;

/* Imported functions (all via thunks) */
void clrprf(void);
char *gmdnam(const char *mdfnam);
int profan(const char *stg);
int uhskey(const char *uid, const char *key);
int haskey(const char *lock);
void hook_createacct(void (*rou)(struct usracc *));
void hook_announce(void (*annorou)(void));
int register_textvar(const char *name, char *(*varrou)(void));
int register_module(struct module *mod);
void dclvda(int size);
void condex(void);
GBOOL uidxst(const char *uid);
void clrxrf(void);
int hdluid(char *stg);
void rstrin(void);
void chkdft(unsigned char dft);
unsigned char getdft(void);
char *getMsgBlk(int msgnum);
void addannom(char *message, char *appid, char *cmdstg);
void addanno(char *message);
void bgncnc(void);
int endcnc(void);
unsigned char cncchr(void);
char *cncall(void);
char morcnc(void);
GBOOL sameas(const char *stg1, const char *stg2);
void register_agent(struct agent *agdptr);
void rsp2read(struct saunam *name, unsigned short length, void *value, struct flddef *fda);
void rsp2write(GBOOL ok, unsigned short length, void *data, struct flddef *fda);
void prfmsg(int msgnum, ...);
void rejectreq(void);
void r2wprf(GBOOL ok);
GBOOL isuidc(int c);
void *alczer(unsigned int nbytes);
void dfaClose(struct dfablk *dfap);
void dfaDelete(void);
void dfaInsert(void *recptr);
void dfaUpdate(void *recptr);
GBOOL dfaAcqLock(void *recptr, const void *key, short keynum, unsigned short obtopt, unsigned short loktyp);
void dfaGetLock(void *recptr, const void *key, short keynum, unsigned short getopt, unsigned short loktyp);
void outprf(int unum);
char *strrpl(char *str, int oldc, int newc);
char *stpans(char *str);
char *stlcpy(char *dst, const char *src, unsigned int num);
char *stzcpy(char *dst, const char *src, unsigned int num);
GBOOL stdchk(const char *key);
GBOOL samend(const char *longs, const char *ends);
GBOOL dfaQuery(const void *key, short keynum, unsigned short qryopt);
void dfaRstBlk(void);
void dfaSetBlk(struct dfablk *bbptr);
void dfaMode(int mode);
DFAFILE *dfaOpen(const char *filnam, unsigned short maxlen, const char *owner);
int tokopt(int msgnum, ...);
char *stgopt(int msgnum);
GBOOL ynopt(int msgnum);
void rstmbk(void);
void setmbk(HMCVFILE mb);
void clsmsg(HMCVFILE mbptr);
HMCVFILE opnmsg(const char *mcvfil);
void shocst(const char *brief, const char *detail, ...);
void dfsthn(void);

#ifdef __cplusplus
}
#endif

#endif /* WGSERVER_H */
