/* uinpriv.h - Module header declarations for GALUIE (uinpriv.h). */
#pragma once
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "galuie.h"
#include "wgserver.h"
#include "galgsbl.h"
struct xfinfovb {
  char userid[UIDSIZ];
  long amount;
};
void uinread(int direction, struct saunam*dpknam);
void uinwrite(struct saunam*dpknam, unsigned short length, void*value);
void uinxdone(void);
void uinabort(void);
__declspec(noinline)void inicsuin(void);
short xfrcrd(struct xfinfovb*req);
int uinlon(void);
short uinfed(void);
void uinsts(void);
int checkx(void);
void squeryn(void);
void uaiprp(int tmpmsg, int amode);
void uindun(short save);
void uinmnu(void);
void uinptc(void);
char*uinrft(void);
int uinvfy(int fldno, char*answer);

extern short uincfg[9];
extern char*aderkey;
extern char*adewkey;
extern int uinstt;
extern long mincxf;
extern int chgbdy;
extern int sndrst;
extern struct xfinfovb*xfidat;
