/* tlcpriv.h - Module header declarations for GALTLC (tlcpriv.h). */
#pragma once
#define _CRT_SECURE_NO_WARNINGS
#include <stdlib.h>
#include <string.h>
#include "wgserver.h"
#include "galgsbl.h"
#include "galme.h"
struct tlcusr {
  unsigned long flags;
  unsigned long ignbits[8];
  int swchcnt;
  int chan;
  int modchan;
  char topic[44];
  int npaycnt;
  int chattmr;
  int chatwith;
  int oldstate;
  int oldsubstt;
  int oldcrdrat;
  int xfrstate;
  long xfrrem;
  int xfroth;
  int rcvfrom;
  int qpending;
};
struct tlccfg {
  short flags;
  short maxln;
  long maxch;
  short swtfor;
};
struct curcinf {
  long chan;
  char moduid[29];
  char topic[41];
};
#pragma pack(push, 1)
struct bgnxfr {
  char fname[41];
  char pad29[7];
  double rsv30;
  long size;
  long rsv3c;
};
#pragma pack(pop)
void tlcread(int direction, struct saunam*dpknam);
void tlcwrite(struct saunam*dpknam, unsigned short length, void*value);
void tlcxdone(void);
void tlcabort(void);
void aboarcvs(void);
void aborcv(int chn);
void abosnd(void);
struct curcinf*curcinf(void);
void inicstlc(void);
void cstlcfin(void);
void wt4rcvr(void);
short tlcinp(void);
void tlcfin(void);
void init__galtlc(void);
void joint(unsigned short forum);
__declspec(noinline)char*prspow(char*uid, int argi, int mode, int*match_status);
void tlcctx(void);
char tlchat(int chn, int c);
void tlctck(void);
void whisper(char*uid, int mode);
int chkchn(long chan);
int chkcht(char*cmd);
int chncnt(void);
int ck4mod(int skip_usr);
int ck4pfn(void);
void enttcht(void);
char*flgbyt(int chn);
void fmtdpk(int msg, char*sfx, char*val, char*p1, char*p2, char*p3);
__declspec(noinline)int howmny(char*uid, int mode, GBOOL exact);
void initls(void);
GBOOL inscan(int chn, struct tlcusr*tu);
void ntfyres(int new_chan);
__declspec(noinline)void outtlc(int msg, int mode, int skip1, int skip2, char*p1, char*p2, char*p3);
void reqcht(void);
void rmvcht(int new_chatwith);
__declspec(noinline)char*scnchn(int chn, struct tlcusr*tu);
char*scntpc(struct tlcusr*tu);
void sndwsp(char*msg);
GBOOL squsqu(char*uid, GBOOL squelch);
void supcht(int chn, int peer_chn);
void swtchn(int new_chan);
void tlchup(void);
char*tlsrui(int mode);
int urinv(void);
GBOOL xfrmod(int unm);
void xitcht(GBOOL flg);
void xitutl(int chn, GBOOL clear_req, GBOOL notify_all);

extern int swtfor;
extern struct tlcusr*tlcusers;
extern struct tlcusr*curuser;
extern struct tlcusr*othuser;
extern HMCVFILE tlcmbk;
extern int modno;
extern int nswchx;
extern int telcov;
extern int telccr;
extern int chattmo;
extern int npaymx;
extern int tinpsz;
extern int forswch;
extern char*modkey;
extern char*unlkey;
extern long maxchan;
extern void*pgcmdbuf;
