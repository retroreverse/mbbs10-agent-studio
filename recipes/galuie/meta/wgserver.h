/* wgserver.h - MajorBBS v10 core host (WGSERVER.EXE) imported API declarations. */
#ifndef WGSERVER_H
#define WGSERVER_H

#include <stddef.h>

#define UIDSIZ   30
#define PSWSIZ   10
#define NADSIZ   30
#define PHOSIZ   16
#define KEYSIZ   16
#define MNMSIZ   25
#define XRFSIZ   15
#define AXSSIZ   7
#define DATSIZ   9
#define AIDSIZ   9
#define SIDSIZ   5
#define SFXSIZ   40
#define LNGSIZ   16
#define LNGDSC   51
#define LNGEDT   41
#define LNGEXT   5
#define LNGYN    13
#define NUMGRPS  16  /* sysvb3 uses 15 groups so crdghr is at +0x5A4 */
#define CTNUOS   2

/* user runtime flags */
#define INJOIP   0x00000002L
#define X2MAIN   0x00000400L
#define INVISB   0x00004000L
#define ABOIP    0x00008000L
#define WSGCSU   0x01000000L

/* usracc flags/bits */
#define ANSON    1
#define ANSMAN   2
#define PRFLIN   1

/* acclass/clstab flags */
#define CRDXMT   4096

/* hdluid return values */
#define UIDFND   0
#define UIDPMT   -1
#define UIDCAL   -2

/* GSBL status codes */
#define STSOEMPT 5

/* prnDate format */
#define PRND_MDYY 16

/* asktbl indices */
#define TBLNAM   3
#define TBLAD1   4
#define TBLAD2   5
#define TBLAD3   6
#define TBLAD4   7
#define TBLPHO   8
#define TBLSYS   9
#define TBLBDY   10
#define TBLSEX   11

/* uiekytbl indices */
#define UIEKYNAM 0
#define UIEKYCOM 1
#define UIEKYADR 2
#define UIEKYPHO 3
#define UIEKYSYS 4
#define UIEKYANS 5
#define UIEKYSCW 6
#define UIEKYSCL 7
#define UIEKYEDT 8
#define UIEKYPAU 9
#define UIEKYSEX 10
#define UIEKYPSW 11

#define HASUIEKEY(i) (uiekytbl[i] != NULL && haskey(uiekytbl[i]))

/* FSD constants */
#define ANSLEN   80
#define EXTHED   20
#define GTOLEN   8
#define FFFCHG   0x10
#define FFFAVD   0x80
#define VFYREJ   -3

/* CVTAPI field types */
#define CVTFLD_END    0x0
#define CVTFLD_SHORT  0x2
#define CVTFLD_LONG   0x3
#define CVTSUBFLD_RTEXT 0x00010000L
#define CVTFLD_CHAR   0x1
#define CVTFLD_RTEXT  (CVTFLD_CHAR | CVTSUBFLD_RTEXT)

typedef short GBOOL;
typedef void *HMCVFILE;

struct flddef {
    unsigned long type;
    int nelem;
    int offset;
    struct flddef *substruct;
};

struct saunam {
    char sysid[SIDSIZ];
    char appid[AIDSIZ];
    char usrid[UIDSIZ];
    char flags;
    char suffix[SFXSIZ];
};

struct agent {
    char appid[AIDSIZ];
    void (*read)(int direction, struct saunam *dpknam);
    void (*write)(struct saunam *dpknam, unsigned short length, void *value);
    void (*xferdone)(void);
    void (*abort)(void);
};

struct module {
    char descrp[MNMSIZ];
    int (*lonrou)(void);
    short (*sttrou)(void);
    void (*stsrou)(void);
    int (*injrou)(void);
    short (*lofrou)(void);
    void (*huprou)(void);
    void (*mcurou)(void);
    void (*dlarou)(char *uid);
    void (*finrou)(void);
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
    void *cltptr;
    void (*polrou)(void);
    short crdrat;
    unsigned short tspxt;
    char col;
    char wid;
    char ech;
    char byecnt;
    char lcstat;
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
    char systyp;
    char usrprf;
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

struct lingo {
    char name[LNGSIZ];
    char desc[LNGDSC];
    char extans[LNGEXT];
    char extasc[LNGEXT];
    char extibm[LNGEXT];
    char editor[LNGEDT];
    char yes[LNGYN];
    char no[LNGYN];
};

struct uidxrf {
    char xrfstg[XRFSIZ + 1];
    char userid[UIDSIZ];
};

struct bbsgen {
    char userid[UIDSIZ];
    char modnam[MNMSIZ];
    char lngnam[LNGSIZ];
};

struct mdstats {
    char mdname[MNMSIZ];
    unsigned long seconds;
    unsigned long creds;
};

struct sysvb3 {
    char ky3[4];
    long secghr[NUMGRPS - 1][24];
    long crdghr[NUMGRPS - 1][24];
};

struct fsdfld {
    char ansgto[GTOLEN + 1];
    char width;
    char xwidth;
    char attr;
    char flags;
    char fldtyp;
    int fspoff;
    int tmpoff;
    int mbpoff;
    int ansoff;
    char anslen;
};

struct fsdscb {
    char *fldspc;
    struct fsdfld *flddat;
    char *mbpunc;
    char *newans;
    int (*fldvfy)(int fldno, char *answer);
    char crsatr;
    int numfld;
    int numtpl;
    int mbleng;
    int maxans;
    char hlplen;
    char hlpgto[GTOLEN + 1];
    char hlpatr;
    int hlpoff;
    int allans;
    char state;
    char ansbuf[ANSLEN + 1];
    char anslen;
    char ansptr;
    char typahd[EXTHED];
    char ahdptr;
    char hdlahd;
    char entfld;
    char crsfld;
    char shffld;
    char *ftmptr;
    char flags;
    char *altptr;
    int xitkey;
    char chgcnt;
    char maxy;
};

struct ainscb {
    char state;
};

struct fsdbbs {
    struct fsdscb fsdscb;
    struct ainscb ainscb;
    HMCVFILE curmbk;
    int tmpmsg;
    int amode;
    char flags;
    void (*whndun)(short save);
};

#define DLLIMP extern __declspec(dllimport)

DLLIMP int shwcrd;
DLLIMP int nlingo;
DLLIMP int clingo;
DLLIMP struct lingo **languages;
DLLIMP struct uidxrf uidxrf;
DLLIMP int nterms;
DLLIMP char *margv[];
DLLIMP char *nxtcmd;
DLLIMP int margc;
DLLIMP int status;
DLLIMP int vdasiz;
DLLIMP char *vdaptr;
DLLIMP char *vdatmp;
DLLIMP char *sysstg[];
DLLIMP struct bbsgen genbuf;
DLLIMP int safpsw;
DLLIMP int minpwd;
DLLIMP struct fsdscb *fsdscb;
DLLIMP char fsdemg[];
DLLIMP struct fsdbbs *fsdusr;
DLLIMP char *langchg;
DLLIMP char *uiekytbl[];
DLLIMP int asktbl[][3];
DLLIMP char *syskey;
DLLIMP int *grpnum;
DLLIMP HMCVFILE supmb;
DLLIMP struct user *usrptr;
DLLIMP int usrnum;
DLLIMP struct sysvb3 sv3;
DLLIMP struct mdstats *mdstats;
DLLIMP struct usracc *usaptr;
DLLIMP struct flddef shortFDA[];

/* Functions in THUNKS -- declared without __declspec(dllimport) */
void shocst(const char *brief, const char *detail, ...);
void register_dpkfda(char *appid, char *key, struct flddef *fda);
void register_agent(struct agent *agdptr);
void rsp2read(struct saunam *name, unsigned short length, void *value, struct flddef *fda);
GBOOL stdchk(char *key);
void rejectreq(void);
void r2wprf(GBOOL ok);
char *cnvs2d(struct saunam *saunam);
const char *ncdatel(unsigned short date);
char *prnDate(int year, int month, int day, char *buf, size_t bufSiz, int mode, char sep);
GBOOL validDate(int year, int month, int day);
void sDateDecode(const char *src, int *pYear, int *pMonth, int *pDay);
char *rawmsg(int msgnum);
void rstmbk(void);
long lngopt(int msgnum, long floor, long ceiling);
GBOOL ynopt(int msgnum);
void *alczer(unsigned int nbytes);
GBOOL samend(const char *longs, const char *ends);
char *spr(const char *ctlstg, ...);
char *stzcpy(char *dst, const char *src, unsigned int num);
char *stlcpy(char *dst, const char *src, unsigned int num);
char *getasc(int msgnum);
void outprf(int unum);
void prf(const char *fmt, ...);
void clrprf(void);
char *gmdnam(const char *mdfnam);
struct clstab *fndcls(const char *clsname);
int register_module(struct module *mod);
void dclvda(int size);
void condex(void);
void clrxrf(void);
int hdluid(char *stg);
int getgen(struct bbsgen *genbuf, char *userid);
void setgen(struct bbsgen *genbuf);
void rstrxf(void);
void stansi(void);
void dfsthn(void);
int okbday(char *stg);
GBOOL fixBirthdate(char *strDate);
void prfmsg(int msgnum, ...);
void lngfoot(int all);
int injoth(void);
void bgncnc(void);
int endcnc(void);
unsigned char cncchr(void);
long cnclon(void);
unsigned char cncyesno(void);
char *cncall(void);
unsigned char morcnc(void);
int cnclng(void);
void fsddsp(char *templt);
int vfyadn(int fldno, char *answer);
char *fsdfxt(int fldi, char *buffer, int length);
char *fsdnan(int fldi);
int fsdord(int fldi);
void tpwipe(char *templt, int fldi, int preitems, int postitems);
int fsdroom(int tmpmsg, char *fldspc, int amode);
void fsdapr(char *sesbuf, int sbleng, char *answers);
void fsdbkg(char *templt);
void fsdego(int (*fldvfy)(int fldno, char *answer), void (*whndun)(short save));
void fsdrhd(char *titl);
void b2ccpy(char *dest, const char *src, unsigned int length);
GBOOL sameas(const char *stg1, const char *stg2);
char *l2as(long longin);
char *stgopt(int msgnum);
void setmbk(HMCVFILE mb);
void howbuy(void);
int crdusr(char *keyuid, const char *tckstg, GBOOL real, GBOOL affall);
int rdedcrd(long amt, GBOOL asmuch);
int haskey(char *key);
GBOOL valpsw(char *psw);
void prfmlt(int msgnum, ...);
unsigned short now(void);
void lnglist(int all);

#endif /* WGSERVER_H */
