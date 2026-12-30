/*
 * wgserver.h -- WGSERVER.EXE ordinal imports used by GALTNT.DLL.
 *
 * All imported functions appear in GALTNT.DLL's THUNKS table, so they are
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

#define INJOIP 0x00000002L
#define MASTER 0x00000040L
#define ABOIP  0x00008000L

#ifndef __DATSTM_DEFINED
#define __DATSTM_DEFINED
struct datstm {                                                       /* 0x18 bytes */
    unsigned short (*snkwin)(struct datstm *dsp);                     /* 00 */
    void (*hrsone)(struct datstm *dsp, char byte);                    /* 04 */
    unsigned short (*moveit)(struct datstm *dsp, char *srcloc,        /* 08 */
                             unsigned short nwant);
    void (*didmov)(struct datstm *dsp, unsigned short nactual);       /* 0C */
    char *snkloc;                                                     /* 10 */
    unsigned short snkmax;                                            /* 14 */
    unsigned short flags;                                             /* 16 */
};

struct bufstm {                                                       /* 0x24 bytes */
    struct datstm datstm;                                             /* 00 */
    char *buffer;                                                     /* 18 */
    unsigned int bufsiz;                                              /* 1C */
    unsigned int bufcnt;                                              /* 20 */
};
#endif /* __DATSTM_DEFINED */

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

struct tncinf;
#ifndef VDA_PTR_TYPE
#define VDA_PTR_TYPE struct tncinf *
#endif

#ifndef WGSERVER_INTERNAL
#define WGS_DATA extern __declspec(dllimport)
#else
#define WGS_DATA extern __declspec(dllexport)
#endif

/*--- WGSERVER.EXE [DATA] imports ----------------------------------------*/

WGS_DATA char *vdatmp;
WGS_DATA char *prfbuf;
WGS_DATA int vdasiz;
WGS_DATA struct usracc *usaptr;
WGS_DATA int usrnum;
WGS_DATA struct user *usrptr;
WGS_DATA unsigned long lngtck;
WGS_DATA char input[];
WGS_DATA char *margv[];
WGS_DATA int nterms;
WGS_DATA void (*decusr)(void);
WGS_DATA long deccst;
WGS_DATA struct user *decusp;
WGS_DATA int margc;
WGS_DATA int status;
WGS_DATA VDA_PTR_TYPE vdaptr;
WGS_DATA int outbsz;
WGS_DATA int actdet;
WGS_DATA int whomon;
WGS_DATA void (*ftscope)(int type, ...);
WGS_DATA unsigned int mxmssz;

/*--- WGSERVER.EXE thunked function imports ------------------------------*/

void *opnmsg(const char *mcvfil);
void setmbk(void *mb);
void rstmbk(void);
long lngopt(int msgnum, long floor, long ceiling);
int numopt(int msgnum, int floor, int ceiling);
short ynopt(int msgnum);
char *stgopt(int msgnum);
char *alcdup(const char *stg);
void *alczer(unsigned int nbytes);
char *ul2as(unsigned long val);
short sameas(const char *stg1, const char *stg2);
short sameto(const char *stg1, const char *stg2);
char *spr(const char *ctlstg, ...);
char *stzcpy(char *dst, const char *src, unsigned int num);
char *stlcpy(char *dst, const char *src, unsigned int num);
short alldgs(const char *string);
int scanch(const char *buf, unsigned char ch, int nbytes);
char *getasc(int msgnum);
void prfasc(int msgnum, ...);
char *stpans(char *str);
void galfree(void *block);
void outprf(int unum);
void prf(const char *ctlstg, ...);
void prfmsg(int msgnum, ...);
void clrprf(void);
char *gmdnam(const char *mdfnam);
int haskey(const char *key);
long tfcchg(long nbytes, long credpk);
void globalcmd(int (*rouptr)(void));
int register_module(struct module *mod);
void dclvda(int size);
void powprf(void);
void condex(void);
void parsin(void);
void rstrin(void);
int numonl(int modno);
void echon(void);
void dfsthn(void);
char *getMsgBlk(int msgnum);
int globalgo(void);
void bgncnc(void);
int endcnc(void);
char cncchr(void);
char *cncall(void);
void shocst(const char *brief, const char *detail, ...);

#ifdef __cplusplus
}
#endif

#endif /* WGSERVER_H */
