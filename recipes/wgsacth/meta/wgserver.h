/* wgserver.h - MajorBBS v10 core host (WGSERVER.EXE) imported API declarations. */
#ifndef WGSERVER_H
#define WGSERVER_H

#ifdef __cplusplus
extern "C" {
#endif

struct useracc {
    char userid[30];        /* 0x00 */
    char passwd[0xBA];      /* 0x1E */
    short lastdate;         /* 0xD8 */
    short padDA;            /* 0xDA */
    unsigned char flags;    /* 0xDC */
    char padDD[0x130 - 0xDD];
};

struct txtvar {
    char name[16];          /* 0x00 */
    const char *(*fn)(void);/* 0x10 */
};

extern int _import accbb;
extern char * _import usaptr;
extern struct txtvar * _import txtvars;
extern void (* _import setpfn)(const char *uid);

void dfaSetBlk(int blk);
void dfaRstBlk(void);
short dfaAcqLock(char *buf, const char *key, int knum, int mode, int wait);
short dfaAcqAbsLock(char *buf, long absrec, int knum, int wait);
long dfaAbs(void);
void dfaUpdate(char *buf);
short sameas(const char *s1, const char *s2);
int onbbs(const char *uid, int flag);
short today(void);
char *stzcat(char *dst, const char *src, int maxsiz);
int valuid(const char *uid);
int uhskey(const char *uid, const char *key);
int gtstcrd(const char *uid, long amt, int flag);
int gdedcrd(const char *uid, long amt, int flag, short type);
void shochl(const char *s, int ch, int attr);
int findtvar(const char *name);

#ifdef __cplusplus
}
#endif

#endif
