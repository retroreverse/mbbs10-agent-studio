/* wgserver.h - MajorBBS v10 core host (WGSERVER.EXE) imported API declarations. */
#ifndef WGSERVER_H
#define WGSERVER_H

#ifdef __cplusplus
extern "C" {
#endif

#define UIDSIZ 30
#define PSWSIZ 10

struct usracc {
    char userid[UIDSIZ];    /* 0x00 */
    char psword[PSWSIZ];    /* 0x1E */
    char rest[0x130 - 0x28]; /* 0x28..0x12F */
};

extern __declspec(dllimport) int usrnum;
extern __declspec(dllimport) void *accbb;

int hexval(char c);
char hexdig(int val);
char *strrpl(char *s, char oldc, char newc);
void dfaRstBlk(void);
void dfaSetBlk(void *bbptr);
short dfaAcqLock(void *recptr, const void *key, short keynum,
                 unsigned short obtopt, unsigned short loktyp);
#define dfaAcqEQ(r, k, n) dfaAcqLock((r), (k), (n), 5, 0)
char *stlcpy(char *dst, const char *src, int maxsiz);
void setmbk(void *mb);
void rstmbk(void);
char *getasc(int msgnum);
char *firstwd(char *s);
char *nextwd(void);
short sameas(const char *s1, const char *s2);
char *stpans(char *s);
char *skpwht(const char *s);
char *unpad(char *s);
char *makePath(char *dst, const char *dir, const char *file, int maxsiz);

#ifdef __cplusplus
}
#endif

#endif /* WGSERVER_H */
