/* wgserver.h - MajorBBS v10 core host (WGSERVER.EXE) imported API declarations. */
#ifndef WGSERVER_H
#define WGSERVER_H

#ifdef __cplusplus
extern "C" {
#endif

/*--- Exported data from WGSERVER.EXE ------------------------------------*/

extern __declspec(dllimport) char *prfbuf;
extern __declspec(dllimport) int pfnlvl;
extern __declspec(dllimport) int pfceil;
extern __declspec(dllimport) void (*setpfn)(const char *);
extern __declspec(dllimport) int minuid;
extern __declspec(dllimport) int minpwd;
extern __declspec(dllimport) int namdft;
extern __declspec(dllimport) int safpsw;
extern __declspec(dllimport) short (*alwsup)(void);
extern __declspec(dllimport) int othusn;
extern __declspec(dllimport) int usrnum;
extern __declspec(dllimport) int shwcrd;
extern __declspec(dllimport) int langchg;
extern __declspec(dllimport) int nlingo;
extern __declspec(dllimport) void *supmb;
extern __declspec(dllimport) void *clingo;
extern __declspec(dllimport) void *accbb;
extern __declspec(dllimport) void *clsbb;
extern __declspec(dllimport) void *usaptr;
extern __declspec(dllimport) char *sysstg[];
extern __declspec(dllimport) char **languages;

/*--- Exported functions from WGSERVER.EXE -------------------------------*/

short sameas(const char *s1, const char *s2);
short sameto(const char *prefix, const char *s);
void setmbk(void *mbk);
void rstmbk(void);
void *opnmsg(const char *filename);
void clsmsg(void *mbk);
char *rawmsg(int msgno);
void prfmsg(int msgno, ...);
void clrprf(void);
int onsysn(const char *uid, ...);
int numopt(int msgno, int lo, int hi);
long lngopt(int msgno, long lo, long hi);
short ynopt(int msgno);
char *stgopt(int msgno);
int now(void);
int today(void);
char *nctime(int t);
char *ncdatel(short d);
void sDateDecode(const char *bday, int *m, int *d, int *y);
void prnDate(int m, int d, int y, char *buf, int bufsiz, int fmt, char sep);
int morsup(int stage);
void endsup(void);
void abosup(int code);
char *l2as(long val);
char *itemidxd(const char *list, int idx, const char *delim);
int itemcntd(const char *list, const char *delim);
void galfree(void *p);
void dfaSetBlk(void *blk);
short dfaAcqLock(void *blk, const char *key, int idx, int mode, int wait);
void dfaRstBlk(void);
void dfaUpdate(void *blk);
char *stlcpy(char *dst, const char *src, int maxsiz);
char *stlcat(char *dst, const char *src, int maxsiz);
char *stzcpy(char *dst, const char *src, int maxsiz);
char *strmove(char *dst, const char *src);
char *stripb(char *s);
char *unpad(char *s);
char *skpwht(const char *s);
char *stpans(char *s);
char *spr(const char *fmt, ...);
int curusr(int usn);
int uacoff(int usn);
char hexdig(int val);
int calcage(const char *bday);
int valuid(const char *uid);
short validig(int c);
short alldgs(const char *s);
int okbday(const char *bday);
void shocst(const char *brief, const char *detail, ...);
char *strBirthdate(void);
int profan(const char *s);
int uhskey(const char *uid, const char *key);
char *uidCaps(char *uid);
long crdusr(const char *uid, const char *creditsStr, int flg1, int flg2);
int gdedcrd(const char *uid, long amt, int flg1, int flg2);
int getgen(void *gen, const char *uid);
void setgen(void *gen);
void hook_finalshutdown(void (*fn)(void));

#ifdef __cplusplus
}
#endif

#endif /* WGSERVER_H */
