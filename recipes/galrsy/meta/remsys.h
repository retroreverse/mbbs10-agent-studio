/*
 * remsys.h -- Internal declarations shared between remsys.c and remsys2.c
 */
#ifndef REMSYS_H
#define REMSYS_H

#define _CRT_SECURE_NO_WARNINGS
#define _CRT_NONSTDC_NO_DEPRECATE

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/stat.h>
#include <direct.h>
#include <io.h>

#include "wgserver.h"
#include "galgsbl.h"
#include "galrsy.h"

#define NOINL __declspec(noinline)

/* Globals defined in remsys.c */
extern int rsykil;
extern int modno;
extern HMCVFILE rsymb;
extern struct acclass *acptr;

/* Defined in csrsy.c */
void inicsrsy(void);

/* Exported functions defined in remsys.c / remsys2.c */
void init__galrsy(void);
void initwc__galrsy(void);
int  rsyevt(void);

/* Functions defined in remsys.c */
int   account(void);
void  acsthn(void);
int   ask4uid(int mode);
int   axs4op(struct usracc *uap, int keynum);
void  bgnads(void);
void  bgnmon(int msgnum, unsigned long flag);
void  chkcrd(long val);
void  chkdat(int val);
void  chkkey(int rem);
int   chksfil(int open_read);
void  chkstg(const char *s);
void  clremu(int unum);
void  clsfils(void);
int   dnlmnu(int lock);
void  dspcll(void);
void  dspcus(void);
void  dspdir(void);
void  dspkys(const char *name, int is_ring);
void  dspmdu(void);
void  dsponl(void);
void  dspsaa(void);
void  dspsts(void);
void  emuinp(int keyflag);
int   fnamchk(const char *fname);
int   fuprem(int tshcod);
int   fuprnw(int fupcod);
void  nxtaud(void);
void  hdlbit(int bit);
void  impkey(int rem);
int   isvalop(const char *cmd);
void  prfaxlin(struct usracc *uap, int msgnum, int k1, int k2, int k3, int k4);
void  prfaxs(struct usracc *uap);
void  prfjdje(void);
void  rblwof(int msgnum);
void  rcpydat(void);
void  rsop71je(void);
void  scnacc(void);
char *setdft(char ch);
void  shwdft(void);
int   tshrem(int tshcod);
void  updaxs(void);
void  xltescp(void);
int   hdlexit(void);
void  hdlempty(void);
int   ckfnams(const char *s1, const char *s2);
void  clsrsy(void);

/* Functions defined in remsys2.c */
int   dwedt11(int edtcde);
int   dwedt12(int edtcde);
int   dwedt13(int edtcde);
int   dwedtj5(int edtcde);
int   dwedtjj(int edtcde);
int   emuinu(void);
void  ntfysop(char *audrec);
void  rsop62(void);
void  rsop62a(void);
void  rsop71(void);
void  rsprom(int newstate);
void  rstmsg(int idx);
void  zaprsy(void);

static __forceinline void setmil(void)
{
    int len;

    switch (usrptr->substt) {
    case 0x23:
    case 0x27:
        goto set_dft;
    case 0x69:
        len = 8;
        break;
    case 0x52:
    case 0x54:
    case 0x55:
    case 0x57:
    case 0x5E:
    case 0x61:
        len = 260;
        break;
    case 0x5B:
        len = 255;
        break;
    case 0x6D:
    case 0x72:
    case 0x9E:
        len = 29;
        break;
    case 0x6C:
    case 0x6E:
    case 0x73:
        len = 15;
        break;
    case 0x75:
    case 0x79:
    case 0x82:
    case 0x85:
        len = 2;
        break;
    case 0x74:
    case 0x76:
    case 0x7C:
    case 0x7F:
    case 0x80:
    case 0x8B:
    case 0x8D:
    case 0x9A:
    case 0x9C:
        len = 4;
        break;
    case 0x83:
    case 0x88:
    case 0x89:
        len = 6;
        break;
    case 0x91:
        len = 8;
        break;
    case 0x77:
    case 0x78:
    case 0x81:
        len = 10;
        break;
    case 0x7A:
    case 0x8A:
    case 0x90:
    case 0x95:
    case 0x97:
    case 0x98:
        len = 16;
        break;
    case 0xA3:
        len = 5;
        break;
    default:
        len = 127;
        break;
    }
    btumil(usrnum, len);
set_dft:
    rsyptr->dftinp = (char)getdft();
}

#endif /* REMSYS_H */
