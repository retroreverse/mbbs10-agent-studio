/* galreg.h - MajorBBS v10 Registry/Questionnaire module (GALREG.DLL) imported API declarations. */
#define _CRT_SECURE_NO_WARNINGS
#include <stdlib.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include "wgserver.h"
#include "galgsbl.h"
#include "galregis.h"
#ifndef min
#endif
struct reginf {
  int offset;
  int length;
};
struct regrec {
  char userid[UIDSIZ];
  char summary[40];
  char answers[900];
};
struct regusr {
  int fldidx;
  int flags;
  long fpos;
  struct regrec regblk;
};
void regread(int direction, struct saunam*dpknam);
void regwrite(struct saunam*dpknam, unsigned short length, void*value);
void __stdcall regxdone(void);
void __stdcall regabort(void);
__declspec(noinline)void inicsregis(void);
void makrinf(void);
void regannou(void);
short regnot(void);
short regrou(void);
void reglst(void);
void delreg(char*userid);
void clsreg(void);
DFAFILE* *getregbb(void);
int gloreg(void);
void go2mai(void);
void init__galreg(void);
void regmnu(void);
__declspec(noinline)void regrou1(void);
void regrou10(void);
__declspec(noinline)void shwpro(int msg1, int msg2);
void shwprop(int msg1, int msg2, struct regrec*rec);
extern HMCVFILE regmb;
extern DFAFILE*regbb;
extern struct reginf reginf[30];
extern int numfds;
extern char*regakey;
extern char*regkey;
extern char*viewkey;
extern char*delkey;
extern short regnag;
