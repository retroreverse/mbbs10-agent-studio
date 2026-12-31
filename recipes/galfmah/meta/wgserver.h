/* wgserver.h - MajorBBS v10 core host (WGSERVER.EXE) imported API declarations. */
#ifndef WGSERVER_H
#define WGSERVER_H

#ifdef __cplusplus
extern "C" {
#endif

/*--- Common MajorBBS / Worldgroup constants -----------------------------*/
typedef short GBOOL;
#define fldoff(s, f) ((int)&(((s *)0)->f))
#define UIDSIZ     30
#define KEYSIZ     16
#define GCMAXFNM   13
#define GCSTRPTH   261

/*--- Exported data from WGSERVER.EXE ------------------------------------*/
extern __declspec(dllimport) int usrnum;
extern char * __import prfbuf;
extern __declspec(dllimport) int nterms;

/*--- Exported functions from WGSERVER.EXE -------------------------------*/
int keynam(const char *key);
void rstmbk(void);
void shocst(const char *brief, const char *detail, ...);
char *unpad(char *s);
short uidxst(const char *uid);
char *strrpl(char *s, int oldc, int newc);
char *stpans(char *s);
char *stlcpy(char *dst, const char *src, int maxsiz);
char *stgopt(int msgno);
char *spr(const char *fmt, ...);
char *skptwht(const char *s);
void setmbk(void *mbk);
short samend(const char *s, const char *suffix);
short sameas(const char *s1, const char *s2);
char *rawmsg(int msgno);
void prfmsg(int msgno, ...);
void *opnmsg(const char *filename);
int numopt(int msgno, int lo, int hi);
unsigned short now(void);
int itemcntd(const char *list, const char *delim);
short isvalds(char c);
void galfree(void *p);
void clrprf(void);
short alldgs(const char *s);
short isfile(const char *path);
unsigned short today(void);
char *stlcat(char *dst, const char *src, int maxsiz);

#ifdef __cplusplus
}
#endif

#endif /* WGSERVER_H */
