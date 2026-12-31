/* wgserver.h - MajorBBS v10 core host (WGSERVER.EXE) imported API declarations. */
#ifndef WGSERVER_H
#define WGSERVER_H

#ifdef __cplusplus
extern "C" {
#endif

void *dfaOpen(const char *filnam, int recsiz, int flags);
void dfaClose(void *bb);
void dfaSetBlk(void *bb);
void dfaRstBlk(void);
long dfaCountRec(void);
short dfaAcqLock(void *rec, const void *key, int keynum, int op, int wait);
short dfaGetLock(void *rec, const void *key, int keynum, int op, int wait);
short dfaGetAbsLock(void *rec, long pos, int keynum, int wait);
long dfaAbs(void);
short dfaQuery(void *rec, int keynum, int op);
short dfaQueryNP(int op);
void dfaDelete(void);
void dfaUpdate(void *rec);
void dfaInsert(void *rec);

void *opnmsg(const char *filnam);
void setmbk(void *mbk);
void rstmbk(void);
void clsmsg(void *mbk);
char *getMsgBlk(int msgno);
char *stpans(char *s);
char *stgopt(int msgno);
short ynopt(int msgno);
void galfree(void *p);
void hook_shutdown(void (*fn)(void));

short sameas(const char *s1, const char *s2);
short alldgs(const char *s);
char *strrpl(char *s, int oldc, int newc);
char *stlcpy(char *dst, const char *src, int maxsiz);
char *stlcat(char *dst, const char *src, int maxsiz);
char *stzcpy(char *dst, const char *src, int maxsiz);

#ifdef __cplusplus
}
#endif

#endif /* WGSERVER_H */
