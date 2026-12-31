/* wgserver.h - MajorBBS v10 core host (WGSERVER.EXE) imported API declarations. */
#ifndef WGSERVER_H
#define WGSERVER_H

#ifdef __cplusplus
extern "C" {
#endif

#define UIDSIZ 30
#define PSWSIZ 10

typedef short GBOOL;
typedef void *HMCVFILE;

struct usracc {
    char userid[UIDSIZ];     /* 0x00 */
    char psword[PSWSIZ];     /* 0x1E */
    char rest[0x130 - 0x28]; /* 0x28..0x12F */
};

struct xrfrec {
    char key[16];            /* 0x00..0x0F */
    char userid[UIDSIZ];     /* 0x10..0x2D */
};

struct bblk {
    char pad[0x8C];          /* 0x00..0x8B */
    void *recptr;            /* 0x8C */
};

typedef struct bblk DFAFILE;

extern __declspec(dllimport) int usrnum;
extern __declspec(dllimport) int othusn;
extern struct usracc * __import usaptr;
extern struct usracc * __import othuap;
extern DFAFILE * __import accbb;
extern DFAFILE * __import xrfbb;

void dfaSetBlk(void *bbptr);
void dfaRstBlk(void);
short dfaAcqLock(void *recptr, const void *key, short keynum,
                 unsigned short obtopt, unsigned short loktyp);
short dfaAcqAbsLock(void *recptr, long abspos, short keynum, unsigned short loktyp);
short dfaGetAbsLock(void *recptr, long abspos, short keynum, unsigned short loktyp);
short dfaQuery(const void *key, short keynum, unsigned short op);
short dfaQueryNP(unsigned short op);
long dfaAbs(void);
void dfaUpdate(void *recptr);
void dfaInsert(void *recptr);
void dfaDelete(void);

char hexdig(int val);
short validig(int c);
short sameas(const char *s1, const char *s2);
short sameto(const char *prefix, const char *s);
char *stlcpy(char *dst, const char *src, int maxsiz);
char *stlcat(char *dst, const char *src, int maxsiz);
char *stzcpy(char *dst, const char *src, int maxsiz);
char *stpans(char *str);
void fileparts(int flags, const char *path, char *dst, int maxsiz);
short isvalfn(const char *fn);
short isfile(const char *fn);

HMCVFILE opnmsg(const char *fname);
void clsmsg(HMCVFILE mbptr);
void setmbk(HMCVFILE mb);
void rstmbk(void);
char *stgopt(int msgnum);
char *rawmsg(int msgnum);
char *getMsgBlk(int msgnum);
long numopt(int msgnum, long minval, long maxval);
short ynopt(int msgnum);
int tokopt(int msgnum, ...);

int onsysn(const char *uid, int flag);
short uidxst(const char *uid);
struct usracc *uacoff(int usr);
void curusr(int usr);
void galfree(void *p);

#define dfaQueryEQ(k, n)     dfaQuery((k), (n), 55)
#define dfaQueryNX()         dfaQueryNP(56)
#define dfaQueryGE(k, n)     dfaQuery((k), (n), 59)
#define dfaGetAbs(r, p, k)   dfaGetAbsLock((r), (p), (k), 0)
#define dfaAcqEQ(r, k, n)    dfaAcqLock((r), (k), (n), 5, 0)
#define dfaAcqGE(r, k, n)    dfaAcqLock((r), (k), (n), 9, 0)
#define dfaAcqGT(r, k, n)    dfaAcqLock((r), (k), (n), 8, 0)
#define dfaAcqLT(r, k, n)    dfaAcqLock((r), (k), (n), 10, 0)

#ifdef __cplusplus
}
#endif

#endif /* WGSERVER_H */
