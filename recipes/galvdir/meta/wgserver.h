/*
 * wgserver.h -- WGSERVER.EXE imports and shared structures for GALVDIR.DLL
 *
 * All WGSERVER.EXE functions used by GALVDIR are called through linker
 * jmp [IAT] thunks and must be declared WITHOUT __declspec(dllimport).
 * All imported DATA globals must use extern __declspec(dllimport).
 */
#ifndef WGSERVER_H
#define WGSERVER_H

#ifdef __cplusplus
extern "C" {
#endif

#define UIDSIZ      30
#define KEYSIZ      16
#define MTXSIZ      400
#define GCSTRPTH    261
#define GCMAXPTH    261

#define FA_DIREC    0x10

#define GCPART_PATH 0
#define GCPART_FNAM 1
#define GCPART_FILE 2
#define GCPART_EXTN 3
#define GCPART_DRVS 4

#define SEGMAX      24

struct ffblk {
    long           ff_reserved;
    long           ff_fsize;
    unsigned long  ff_attrib;
    unsigned short ff_ftime;
    unsigned short ff_fdate;
    char           ff_name[260];
};

typedef struct dfablk {
    long           posblk[32];
    char          *filnam;
    unsigned short reclen;
    char          *key;
    char          *data;
    short          lastkn;
    unsigned short keylns[SEGMAX];
    void          *flddefList[SEGMAX];
    unsigned short unpackKeySiz[SEGMAX];
} DFAFILE;

struct usracc {
    char           userid[UIDSIZ];
    char           psword[10];
    char           usrnam[30];
    char           usrad1[30];
    char           usrad2[30];
    char           usrad3[30];
    char           usrad4[30];
    char           usrpho[16];
    char           systyp;
    char           usrprf;
    char           ansifl;
    char           scnwid;
    char           scnbrk;
    char           scnfse;
    char           age;
    char           sex;
    unsigned short credat;
    unsigned short usedat;
    short          csicnt;
    short          flags;
    short          access[7];
    long           emllim;
    char           prmcls[KEYSIZ];
    char           curcls[KEYSIZ];
    long           timtdy;
    unsigned short daystt;
    unsigned short fgvdys;
    long           creds;
    long           totcreds;
    long           totpaid;
    char           birthd[9];
};

struct sysvbl {
    char           key[4];
    char           dspopt[6];
    long           calls[8];
    char           lonmsg[MTXSIZ];
    long           dwnlds;
    long           uplds;
    long           msgtot;
    unsigned short emlopn;
    unsigned short sigopn;
    short          hisign;
    char           monmal;
    char           savmin;
};

/* Data imports */
#ifdef __BUILDWGSERVER
#define WGSDATA extern
#else
#define WGSDATA extern __declspec(dllimport)
#endif
WGSDATA long numfils;
WGSDATA long numbytp;
WGSDATA struct usracc *usaptr;
WGSDATA struct sysvbl sv;

/* Function imports (thunked) */
void           dfaInsertV(void *recptr, unsigned short length);
void           dfaUpdateV(void *recptr, unsigned short length);
short          dfaAcqLock(void *recptr, const void *key, short keynum,
                          unsigned short obtopt, unsigned short loktyp);
void           dfaDelete(void);
void           dfaSetBlk(struct dfablk *bbptr);
#define dfaAcqEQ(r, k, n) dfaAcqLock((r), (k), (n), 5, 0)

unsigned short now(void);
unsigned short today(void);
short          fndfile(struct ffblk *fb, const char *fname, int attr);
short          fnd1st(struct ffblk *fbptr, const char *filspc, int attr);
short          fndnxt(struct ffblk *fbptr);
void           cntdir(const char *path);
long           clfit(long size, unsigned short clsiz);

char          *l2as(long longin);
char          *stlcpy(char *dst, const char *src, unsigned int num);
char          *stlcat(char *dst, const char *src, unsigned int num);
int            haskey(const char *lock);
char          *fileparts(short filpart, const char *fullname,
                         char *dstbuf, short dstsiz);
long           hdedcrd(struct usracc *uptr, long amt, short real, short asmuch);
int            tstcrd(long amt);
int            crdusr(char *keyuid, const char *tckstg, short real, short affall);
short          sameas(const char *stg1, const char *stg2);
short          sameto(const char *shorts, const char *longs);
short          samend(const char *longs, const char *ends);
char          *spr(const char *ctlstg, ...);
char          *stzcpy(char *dst, const char *src, unsigned int num);
char          *stzcat(char *dst, const char *src, unsigned int num);

#ifdef __cplusplus
}
#endif

#endif /* WGSERVER_H */
