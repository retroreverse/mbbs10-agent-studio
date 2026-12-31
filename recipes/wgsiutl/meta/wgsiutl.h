/* wgsiutl.h - Public exported API and structure declarations for WGSIUTL. */
#ifndef WGSIUTL_H
#define WGSIUTL_H

#include <windows.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Exported functions */
void WINAPI CloseMsg(void);
short WINAPI OpenMsg(const char *path, const char *optname, char *val, int *type, char *desc, char *lang);
void WINAPI SetMsg(const char *newval);
void WINAPI MsgGetText(char *buf, int lang_idx);
int WINAPI caninstall(void);
char * WINAPI uniqfnam(char *path);
int WINAPI mergemsg(const char *f1, const char *f2, const char *f3);
int WINAPI updatemdf(const char *f1, const char *f2, const char *f3);
const char * WINAPI upderrtxt(void);
short WINAPI CompareFiles(const char *f1, const char *f2);
int WINAPI vldactcod(const char *code);
int WINAPI patchGSBL(const char *path);
void WINAPI freeupdmem(void);
int WINAPI WgCopyFile(const char *src, const char *dst);
void WINAPI addHelp(const char *iniPath, const char *helpDir);

/* Exported data */
extern int nlingo;
extern int deldirerr;
extern int ztzone;
extern int numfils;
extern int numbyts;
extern int numbytp;
extern int numdirs;
extern char *curfn;
extern void *rdfp;
extern void *cmtptr;
extern int cmtlen;
extern char *msgnam;
extern char *txtbuf;
extern char *hlpbuf;
extern char *altlnm;
extern int bufsize;
extern int salingo;
extern char sachar;
extern int valsiz;
extern int sincebl;
extern int gvbust;
extern int tdremv;
extern char *lobuf;
extern void *cvttmp;
extern int cvtbufsiz;
extern char charFDA[];
extern char charsFDA[];
extern char shortFDA[];
extern char shortsFDA[];
extern char longFDA[];
extern char longsFDA[];
extern char floatFDA[];
extern char floatsFDA[];
extern char doubleFDA[];
extern char doublesFDA[];
extern char rtextFDA[];
extern char zvbstgFDA[];
extern char rzvbstgFDA[];
extern int cvtType;
extern int cvtFlags;
extern int cvtChan;
extern char moname[][4];
extern char strMonths[][10];
extern char strDays[][10];
extern int edtvalc;
extern int explodem;
extern void *nmfree;
extern void *nmalloc;
extern const void*pinstd;
extern int clingo;
extern void *languages;
extern void *curmbk;
extern int mxmssz;
extern int badlang;
extern int starit;
extern char *msgbuf;
extern void *beg_phase;
extern void *end_phase;
extern int prtPhase;
extern int tfstate;
extern char tfsbuf[];
extern char *tfspst;
extern char tfsfb[];
extern void *tfsfp;
extern int disaster;
extern void *catrpt;
extern void *catact;
extern int curatr;
extern short color;

#ifdef __cplusplus
}
#endif

#endif /* WGSIUTL_H */
