/*
 * wgserver.h -- WGSERVER.EXE ordinal imports used by GALIRC.DLL.
 *
 * All imported functions appear in GALIRC.DLL's THUNKS table, so they are
 * declared WITHOUT __declspec(dllimport).  All [DATA] imports use
 * extern __declspec(dllimport).
 */
#ifndef WGSERVER_H
#define WGSERVER_H

#ifdef __cplusplus
extern "C" {
#endif

#ifndef MNMSIZ
#define MNMSIZ 25
#endif

#ifndef INPSIZ
#define INPSIZ 256
#endif

#ifndef UIDSIZ
#define UIDSIZ 30
#endif

#ifndef SIDSIZ
#define SIDSIZ 5
#endif

#ifndef AIDSIZ
#define AIDSIZ 9
#endif

#ifndef SFXSIZ
#define SFXSIZ 40
#endif

#ifndef STGLEN
#define STGLEN ((unsigned short)0xFFFF)
#endif

#define NOGLOB 0x00002000L
#define ISGCSU 0x00800000L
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
    int lofstt;              /* 0x20 */
    int usetmr;              /* 0x24 */
    int minut4;              /* 0x28 */
    int countr;              /* 0x2C */
    int pfnacc;              /* 0x30 */
    int nazapc;              /* 0x34 */
};

struct usracc {
    char userid[UIDSIZ];     /* 0x00 */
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

struct saunam {              /* 0x55 bytes */
    char sysid[SIDSIZ];      /* 0x00 */
    char appid[AIDSIZ];      /* 0x05 */
    char usrid[UIDSIZ];      /* 0x0E */
    char flags;              /* 0x2C */
    char suffix[SFXSIZ];     /* 0x2D */
};

struct agent {               /* 0x1C bytes */
    char appid[AIDSIZ];      /* 0x00 */
    void (*read)(int direction, struct saunam *dpknam);                /* 0x0C */
    void (*write)(struct saunam *dpknam, unsigned short len, void *val); /* 0x10 */
    void (*xferdone)(void);  /* 0x14 */
    void (*abort)(void);     /* 0x18 */
};

struct dfablk;

#ifndef WGSERVER_INTERNAL
#define WGS_DATA extern __declspec(dllimport)
#else
#define WGS_DATA extern __declspec(dllexport)
#endif

/*--- WGSERVER.EXE [DATA] imports ----------------------------------------*/

WGS_DATA int nterms;
WGS_DATA int outbsz;
WGS_DATA char *prfbuf;
WGS_DATA char *rsptmp;
WGS_DATA char msysid[];
WGS_DATA struct saunam *namtmp;
WGS_DATA struct dfablk *genbb;
WGS_DATA char *vdatmp;
WGS_DATA int vdasiz;
WGS_DATA int status;
WGS_DATA int margc;
WGS_DATA char *margv[];
WGS_DATA char input[];
WGS_DATA struct user *usrptr;
WGS_DATA int usrnum;
WGS_DATA struct usracc *usaptr;

/*--- WGSERVER.EXE thunked function imports ------------------------------*/

void *opnmsg(const char *mcvfil);
void clsmsg(void *mbptr);
void setmbk(void *mb);
void rstmbk(void);
int numopt(int msgnum, int floor, int ceiling);
char *stgopt(int msgnum);

void dfaSetBlk(struct dfablk *bbptr);
void dfaRstBlk(void);
short dfaAcqLock(void *recptr, const void *key, short keynum,
                 unsigned short obtopt, unsigned short loktyp);
void dfaUpdateV(void *recptr, unsigned short length);
void dfaInsertV(void *recptr, unsigned short length);

#define dfaAcqEQ(r, k, n) dfaAcqLock((r), (k), (n), 5, 0)

char *firstwd(char *string);
char *nextwd(void);
char *alcdup(const char *stg);
void *alcmem(unsigned int size);
void *alcblok(unsigned short qty, unsigned short size);
void *ptrblok(void *bigptr, unsigned short idx);
void *alczer(unsigned int nbytes);
void catastro(const char *string, ...);
short sameas(const char *stg1, const char *stg2);
short sameto(const char *shorts, const char *longs);
short samend(const char *longs, const char *ends);
char *spr(const char *ctlstg, ...);
char *stzcpy(char *dst, const char *src, unsigned int num);
char *stzcat(char *dst, const char *src, unsigned int num);
char *stlcpy(char *dst, const char *src, unsigned int num);
char *skpwht(const char *cp);
char *skpwrd(char *cp);
short depad(char *string);
char *unpad(char *cp);
char *stpans(char *str);
char *strstp(char *str, char ch);
int memstp(char *block, int nbytes, char byt);
void outprf(int unum);
void prf(const char *fmt, ...);
void prfmsg(int msgnum, ...);
void clrprf(void);
char *rawmsg(int msgnum);
char *gmdnam(const char *mdfnam);
int haskey(const char *key);
int dedcrd(long amt, short asmuch);
int tstcrd(long amt);
void globalcmd(int (*rouptr)(void));
int register_module(struct module *mod);
void parsin(void);
void rstrin(void);
void rstrxf(void);
void dfsthn(void);
char *getMsgBlk(int msgnum);
int globalgo(void);
void shocst(const char *brief, const char *detail, ...);

char *itemidx(const char *ctlstg, int index);
int itemcnt(const char *ctlstg);
void hook_disconnect(void (*dscrou)(void));
short samepatu(char *sau1, char *sau2, short exact);
void register_agent(struct agent *agdptr);
short qroom(int chan, int priority);
void cycleme(void (*cycaddr)(void));
void rsp2read(struct saunam *name, unsigned short length, void *value, void *fda);
void rsp2write(short ok, unsigned short length, void *data, void *fda);
void senddpk(int chan, char *dstapp, int priority, struct saunam *dpknam,
             unsigned short length, void *value, void *fda);
short stdchk(char *key);
void rejectreq(void);
char *cnvs2d(struct saunam *saunam);
char *stp4cs(char *buf);
void r2wprf(short ok);

#ifdef __cplusplus
}
#endif

#endif /* WGSERVER_H */
