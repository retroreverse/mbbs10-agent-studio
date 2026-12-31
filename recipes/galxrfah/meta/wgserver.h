/* wgserver.h - MajorBBS v10 core host (WGSERVER.EXE) imported API declarations. */
#ifndef WGSERVER_H
#define WGSERVER_H

#ifdef __cplusplus
extern "C" {
#endif

#define UIDSIZ 30
#define PSWSIZ 10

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

extern __declspec(dllimport) int usrnum;
extern __declspec(dllimport) int othusn;
extern __declspec(dllimport) void *mjrmb;
extern __declspec(dllimport) void *accbb;
extern __declspec(dllimport) struct bblk *xrfbb;

void dfaSetBlk(void *bbptr);
void dfaRstBlk(void);
short dfaAcqLock(void *recptr, const void *key, short keynum,
                 unsigned short obtopt, unsigned short loktyp);
short dfaAcqAbsLock(void *recptr, long abspos, short keynum, unsigned short loktyp);
int dfaQuery(const void *key, short keynum, unsigned short op);
short dfaQueryNP(unsigned short op);
long dfaAbs(void);

char hexdig(int val);
short validig(int c);
short alldgs(const char *s);
short sameas(const char *s1, const char *s2);
short sameto(const char *prefix, const char *s);
char *stlcpy(char *dst, const char *src, int maxsiz);
char *stlcat(char *dst, const char *src, int maxsiz);
char *stzcpy(char *dst, const char *src, int maxsiz);

void *opnmsg(const char *fname);
void setmbk(void *mb);
void rstmbk(void);
char *getMsgBlk(int msgnum);
long numopt(int msgnum, long minval, long maxval);

int onsysn(const char *uid, int flag);
struct usracc *uacoff(int usr);
void curusr(int usr);
void galfree(void *p);

#ifdef __cplusplus
}
#endif

#endif /* WGSERVER_H */
