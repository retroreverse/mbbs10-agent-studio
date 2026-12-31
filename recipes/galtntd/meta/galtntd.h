/* galtntd.h - Public exported API and structure declarations for GALTNTD. */
//  Message-number definitions derived from "galtntd.msg"
#ifndef GALTNTD_H
#define GALTNTD_H

#define TNTKEY      1
#define TNTCHG      2
#define TNTKCHG     3
#define TNTONL      5
#define TNTREJ      6
#define TNTPORT1    7
#define TNTPORT2    8
#define MAXTNTD     9
#define TNTDBT     10
#define NOSGA      12
#define AYTREPL    13
#define OPOVFL     14
#define SVRFULL    15
#define SVRDENY    16
#define SVRSHUT    17
#define TNTNOTON   18
#define TNTDMANY   19
#define TNTCANT    20

/* Telnet protocol commands (RFC 854 / RFC 885) */
#define TNT_EOR    239
#define TNT_SE     240
#define TNT_NOP    241
#define TNT_DMARK  242
#define TNT_BRK    243
#define TNT_IP     244
#define TNT_AO     245
#define TNT_AYT    246
#define TNT_EC     247
#define TNT_EL     248
#define TNT_GA     249
#define TNT_SB     250
#define TNT_WILL   251
#define TNT_WONT   252
#define TNT_DO     253
#define TNT_DONT   254
#define TNT_IAC    255

/* Telnet option numbers */
#define TO_BINARY  0
#define TO_ECHO    1
#define TO_SGA     3
#define TNT_MAXOPT 25

/* tnoini/opthdl event codes */
#define TNO_SB     2
#define TNO_CMD    3
#define TNO_SND    4
#define TNO_WONT   252
#define TNO_DONT   254

/* tnoscb.flags option bits */
#define TNO_LOC_ECHO 0x01
#define TNO_LOC_BIN  0x02
#define TNO_REM_BIN  0x04
#define TNO_REM_SGA  0x08
#define TNO_LOC_SGA  0x10

/* tntinf.flags bits */
#define TNTCHN     0x01

#define SBBUFSIZ   10

struct tnoscb {
    unsigned char state;               /* 0x00 */
    unsigned char opt;                 /* 0x01 */
    int (*opthdl)(int type, int val);  /* 0x04 */
    unsigned char sbsiz;               /* 0x08 */
    unsigned char sbcnt;               /* 0x09 */
    unsigned long flags;               /* 0x0C */
    unsigned char sbbuf[SBBUFSIZ];     /* 0x10 */
};

struct tntinf {
    struct tnoscb tnoscb;              /* 0x00 */
    char rsv1c;                        /* 0x1C */
    unsigned char flags;               /* 0x1D */
    long bytlon;                       /* 0x20 */
    unsigned short crflag;             /* 0x24 */
};

#ifdef GALTNTD_INTERNAL
#define GALTNTD_DATA extern
#else
#define GALTNTD_DATA extern __declspec(dllimport)
#endif

GALTNTD_DATA struct tnoscb *tnoscb;
GALTNTD_DATA struct tntinf *tntinf;
GALTNTD_DATA int tntunm;
GALTNTD_DATA char *tntcmdlist[];
GALTNTD_DATA char *tntoptlist[];
GALTNTD_DATA struct tcpipinf *tiptr;
GALTNTD_DATA int rdtact;
GALTNTD_DATA char tntonl;
GALTNTD_DATA char tntrej;

void init__galtntd(void);
void initwc__galtntd(void);
int tnohose(char c);
void tnoini(unsigned char sbsiz, int (*opthdl)(int type, int val));
void tnono(unsigned long mask);
int tnoyes(unsigned long mask);
int ftsops(int type, int arg);
int iacdec(char *buf, int len);
int iacenc(char *buf, int len, int maxsiz);
void tnordt(struct tcpipinf *tip);
int tntdcnt(void);
void tntdmv(struct datstm *dsp, unsigned short nactual);
void tntincall(int gotchn);
unsigned short tntmit(struct datstm *dsp, char *srcloc, unsigned short nwant);
unsigned short tntskw(struct datstm *dsp);
int decanp(char *str, unsigned char *addr, unsigned char *port);
char *encanp(unsigned long addr, unsigned short port);

#endif
