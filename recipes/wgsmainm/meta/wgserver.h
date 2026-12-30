/*
 * wgserver.h -- WGSERVER.EXE ordinal imports used by WGSMAINM.DLL.
 *
 * All imported functions appear in WGSMAINM.DLL's THUNKS table, so they are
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

struct usainfo {
    unsigned char pad00[0xDC];
    short flags;             /* 0xDC */
};

struct saunam {
    char sysid[5];           /* 0x00 */
    char appid[9];           /* 0x05 */
    char usrid[30];          /* 0x0E */
    char flags;              /* 0x2C */
    char suffix[40];         /* 0x2D */
};

struct gdpbb {
    unsigned char pad00[0x8C];
    char *rsp;               /* 0x8C */
};

struct pageinfo {
    unsigned char pad00[0x10];
    int count;               /* 0x10 */
    char items[1][94];       /* 0x14 (0x5E bytes per item) */
};

struct recent_rec {
    unsigned short t1;       /* 0x00 */
    unsigned short t2;       /* 0x02 */
    char name[30];           /* 0x04 */
};

struct fndfile_blk {
    unsigned char pad00[4];
    long size;               /* 0x04 */
    unsigned char pad08[268];
};

struct sysv {
    unsigned char pad00[0x2C];
    char annstg[1];          /* 0x2C */
};

struct fda_item {
    short type;
    short flags;
    int size;
    int offset;
    void *ptr;
};

struct agent_info {
    char name[12];
    void (*req_fn)(int, const char *);
    void (*fin_fn)(void *, unsigned short, char *);
    void (*abort_fn)(void);
    void (*fin2_fn)(void);
};

/*--- WGSERVER.EXE [DATA] imports ----------------------------------------*/

extern __declspec(dllimport) struct gdpbb *gdpbb;
extern __declspec(dllimport) char msysid[];
extern __declspec(dllimport) char *supappid;
extern __declspec(dllimport) int mrqsiz;
extern __declspec(dllimport) char *mrqptr;
extern __declspec(dllimport) char *rsptmp;
extern __declspec(dllimport) struct fda_item dpkwvFDA[];
extern __declspec(dllimport) struct sysv sv;
extern __declspec(dllimport) char *glbkeyi;
extern __declspec(dllimport) int tfstate;
extern __declspec(dllimport) char *tfspst;
extern __declspec(dllimport) char *othuap;
extern __declspec(dllimport) int (*cspagerou)(const char *uid, const char *msg);
extern __declspec(dllimport) int othusn;
extern __declspec(dllimport) struct user *othusp;
extern __declspec(dllimport) void *annomem;
extern __declspec(dllimport) void *annohdl;
extern __declspec(dllimport) void *mnubb;
extern __declspec(dllimport) void *menupg;
extern __declspec(dllimport) struct pageinfo *pageptr;
extern __declspec(dllimport) char *glbkey;
extern __declspec(dllimport) struct recent_rec *recents;
extern __declspec(dllimport) int nreccl;
extern __declspec(dllimport) void (*tlcInvisRou)(int unum);
extern __declspec(dllimport) char *vdatmp;
extern __declspec(dllimport) int vdasiz;
extern __declspec(dllimport) int *channel;
extern __declspec(dllimport) struct user *usrptr;
extern __declspec(dllimport) int usrnum;
extern __declspec(dllimport) int nterms;
extern __declspec(dllimport) int defpgint;
extern __declspec(dllimport) short (*allowPageRou)(struct usainfo *uap, void *data);
extern __declspec(dllimport) short (*ignorePageRou)(struct usainfo *uap, void *data);
extern __declspec(dllimport) void (*setPageIntRou)(struct usainfo *uap, int val);
extern __declspec(dllimport) void (*spagesetUid)(struct usainfo *uap, short a, short b);
extern __declspec(dllimport) int (*gpirouUid)(struct usainfo *uap);
extern __declspec(dllimport) int (*pagesetUid)(struct usainfo *uap);
extern __declspec(dllimport) int (*pagerouUid)(struct usainfo *uap, const char *uid, const char *msg);
extern __declspec(dllimport) struct usainfo *usaptr;
extern __declspec(dllimport) char *prfbuf;
extern __declspec(dllimport) struct fda_item rtextFDA[];
extern __declspec(dllimport) struct fda_item charsFDA[];

/*--- WGSERVER.EXE thunked function imports ------------------------------*/

void fileparts(int part, const char *path, char *out, int maxlen);
short fnd1st(struct fndblk *fb, const char *pattern, int attr);
short fndnxt(struct fndblk *fb);
short isfile(const char *path);
short fndfile(struct fndfile_blk *fb, const char *path, int attr);
char *fnmcse(const char *path);
short shtval(const void *p);
char *ncdate(unsigned short d);
char *nctime(unsigned short t);
void *opnmsg(const char *mcvfil);
void setmbk(void *mb);
void rstmbk(void);
int numopt(int msgnum, int floor, int ceiling);
short ynopt(int msgnum);
char *stgopt(int msgnum);
char *pthopt(int msgnum);
int tokopt(int msgnum, ...);
void dfaSetBlk(void *blk);
void dfaRstBlk(void);
short dfaQuery(int a, int b, int op);
short dfaQueryNP(int op);
short dfaAcqLock(void *dst, const char *key, int a, int b, int c);
unsigned long dfaAbs(void);
void dfaGetAbsLock(void *dst, unsigned long abspos, int a, int b);
void dfaDelete(void);
int tfsopn(const char *fname);
int tfsrdl(void);
short tfspfx(const char *pfx);
void rtkick(int ticks, void (*fn)(void));
char *firstwd(const char *s);
char *nextwd(void);
char *lastwd(const char *s);
char *alcdup(const char *s);
void *alcmem(unsigned int size);
void *alczer(unsigned int nbytes);
void catastro(const char *fmt, ...);
char *l2as(long val);
short sameas(const char *s1, const char *s2);
short sameto(const char *s1, const char *s2);
char *spr(const char *fmt, ...);
char *stzcpy(char *dst, const char *src, int maxlen);
char *stzcat(char *dst, const char *src, int maxlen);
char *stlcpy(char *dst, const char *src, int maxlen);
char *stlcat(char *dst, const char *src, int maxlen);
void c2bcpy(void *dst, const char *src, int maxlen);
char *skpwht(const char *s);
char *skpwrd(const char *s);
void sortstgs(char **arr, int n);
void *galmalloc(unsigned int size);
void galfree(void *block);
void prf(const char *fmt, ...);
void clrprf(void);
void clrmlt(void);
void prfmlt(int msgnum, ...);
int ninarr(void *arr);
void *arrelem(void *arr, int idx);
char *itemidxd(const char *s, int idx, const char *delim);
char *itemidx(const char *s, int idx);
int itemcnt(const char *s);
int haskey(const char *key);
struct user *uacoff(int unum);
struct fndblk {
    unsigned char rsv[16];   /* 0x00 */
    char name[260];          /* 0x10 */
};

struct pageinfo *pageGetInfoNum(int unum);
void hook_connect(void (*fn)(void));
void injoth(void);
char *getMsgBlk(int msgnum);
void addanno(const char *s);
struct user *usroff(int unum);
void pageLogon(void);
void shocst(const char *brief, const char *detail, ...);
short samepatu(const char *pat, const char *s, int a);
short readgdpEQ(void *req, int size, void *dst, void *fda);
void register_dpkfda(const char *agent, const char *cmd, void *fda);
void register_agent(struct agent_info *info);
void dclmrq(int n);
void cycleme(int a);
void rsp2read(void *req, unsigned short status, const char *path, void *fda);
void rsp2write(int a, int b, int c, int d);
void senddpk(int unum, const char *agent, int cmd, void *req, int status, const char *data, void *fda);
short stdchk(const char *s);
void rejectreq(void);
void r2rgdp(int dir, void *req);
void r2wprf(int ok);
char *cnvs2d(void *p);
short cnvd2s(const char *s, void *p);
void stp4cs(char *s);

#ifdef __cplusplus
}
#endif

#endif /* WGSERVER_H */
