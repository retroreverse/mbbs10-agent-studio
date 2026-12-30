/*
 * galgsbl.h -- Public API, constants, data exports, and recovered structs
 *              for GALGSBL.DLL (Galacticomm Software Breakthrough Library).
 */
#ifndef GALGSBL_H
#define GALGSBL_H

#ifdef __cplusplus
extern "C" {
#endif

/*--- "virtual adapter" interface shared with WGSERVER -------------------*/

struct viad {                                        /* 0x18 bytes */
  unsigned short (*outspace)(struct viad *v);        /* 00         */
  void (*inchar)(struct viad *v, char c);            /* 04         */
  unsigned short (*inblk)(struct viad *v, char *buf, /* 08         */
                          unsigned short n);
  void (*outdone)(struct viad *v, unsigned short n); /* 0C         */
  char *outptr;                                      /* 10         */
  unsigned short outsiz;                             /* 14         */
  unsigned short rsv16;                              /* 16         */
};

/*--- error returns (GSBL-49 et al.) -------------------------------------*/

#define BTUNOLIN -1  /* btuinp(): no complete line yet       */
#define BTUSHORT -2  /* btuict(): fewer than nbyt available  */
#define BTUBDRAT -3  /* bad baud rate (btumxs)               */
#define BTUBDSIZ -5  /* bad buffer sizes (btubsz)            */
#define BTURTIHZ -6  /* too many rti's per second (bturti)   */
#define BTUUNDEF -10 /* channel not defined                  */
#define BTURANGE -11 /* channel number out of range          */
#define BTUSEQER -12 /* overlapping channel groups (btusdf)  */
#define BTUNOMEM -15 /* out of memory                        */
#define BTUBDCOM -17 /* btuirp(): bad COM port number        */

/*--- btusts() status codes (GSBL-153..166) ------------------------------*/

#define STSCRSTG 3    /* CR-terminated input string available */
#define STSTRIGD 4    /* byte-count-triggered input available */
#define STSOEMPT 5    /* output buffer empty (btuoes)         */
#define STSABORT 6    /* output aborted by user (btutrs)      */
#define STSCMDOK 12   /* command execution completed OK       */
#define STSBDCMD 13   /* invalid command byte                 */
#define STSINOVF 0xFB /* 251 data input buffer overflow       */
#define STSECOVF 0xFC /* 252 echo output buffer overflow      */
#define STSOTOVF 0xFD /* 253 data output buffer overflow      */
#define STSSTOVF 0xFE /* 254 status input buffer overflow     */
#define STSCMOVF 0xFF /* 255 command output buffer overflow   */
#define STSUNDEF 0xF6 /* -10 (as a byte): channel not defined */

/*--- btusdf() chtype values (GSBL-144) ----------------------------------*/

#define SDFANY 0  /* wildcard (same as btudef())          */
#define SDFX25 4  /* X.25 packet switching network        */
#define SDFIPXD 5 /* Novell IPX Direct circuit            */
#define SDFIPXV 6 /* Novell IPX Virtual circuit           */
#define SDFSPX 7  /* Novell SPX                           */
#define SDFVIAD 8 /* (not in manual) virtual adapter chan */

/* chan.type holds chtype doubled */
#define GSBLMODEM (SDFVIAD + SDFVIAD) /* channel type: virtual modem/viad */

/*--- btuxmt() block terminators (GSBL-187, GSBL-191) --------------------*/

#define XMTEND '\0' /* end of btuxmt() block                */
#define XMNEND '\1' /* end of btuxmn() block (btuclo-proof) */

/*--- per-channel control block (0x534 bytes) ----------------------------*/

#define INMSK 0x1FF  /* echo & status ring buffer masks      */
#define CMDMSK 0x3F  /* modem command ring buffer mask       */
#define MONMSK 0x3FF /* monitor ring buffer mask             */

/* chan.flags bits */
#define F_BINOUT 0x00000001 /*   binary output (btuxct) in progress */
#define F_OUTEMP 0x00000002 /*   report status 5 (btuoes)           */
#define F_DISABL 0x00000004 /*   channel beyond license, disabled   */
#define F_DEFINE 0x00000008 /*   channel is defined                 */
#define F_ACTIVE 0x00000010 /*   channel is active                  */
#define F_ATSENT 0x00000020 /*   "AT" prefix already sent           */
#define F_WRAP 0x00000080   /*   input word wrap (btumil maxinl<0)  */
#define F_LOCKED 0x00000100 /*   input lockout (btulok)             */
#define F_CHIROU 0x00000200 /*   input interceptor (btuchi) set     */
#define F_CHE 0x00000400    /*   call btuchi() on echo empty        */
#define F_ECHOOK 0x00000800 /*   echo / output-complete flag        */
#define F_NOANSI 0x00001000 /*   ANSI graphics off (btucmd "]")     */
#define F_ECHO 0x00002000   /*   echo input (btuech)                */
#define F_XMTING 0x00008000 /*   transmitter busy                   */

/* chan.flags2 bits */
#define F2_NONSTP 0x00000004 /*   hpkrou returned 2: go nonstop      */
#define F2_XOFF 0x00000008   /*   output stopped by XOFF             */
#define F2_OLK 0x00000010    /*   output paused (btuolk)             */
#define F2_TRS 0x00000020    /*   report status 6 (btutrs)           */

struct chan {                      /* one per channel, alczer()ed by btuitz() */
  struct viad v;                   /* 000 this channel's own adapter       */
  struct viad *vp;                 /* 018 adapter actually used for I/O    */
  int pcc;                         /* 01C btupcc() setting                 */
  int delaying;                    /* 020 modem command delay in progress  */
  char *optr;                      /* 024 current output pointer           */
  int ocnt;                        /* 028 room left at optr                */
  unsigned long until;             /* 02C end of modem command delay       */
  void (*state)(int chn);          /* 030 output state routine             */
  void (*savstate)(int chn);       /* 034 saved state routine              */
  int inhead, intail;              /* 038 input ring buffer                */
  int echhead, echtail;            /* 040 echo ring buffer                 */
  int outhead, outtail;            /* 048 output ring buffer               */
  int cmdhead, cmdtail;            /* 050 modem command ring buffer        */
  int stshead, ststail;            /* 058 status ring buffer               */
  int rsv060[5];                   /* 060                                  */
  int inmask;                      /* 074 input buffer size - 1            */
  int outmask;                     /* 078 output buffer size - 1           */
  int outoff;                      /* 07C offset of output buffer in buf   */
  int pglen;                       /* 080 btuxnf() cnt: lines per page     */
  int crpos;                       /* 084 deferred-CR position or -1       */
  int trigger;                     /* 088 btutrg() nbyt                    */
  int incnt;                       /* 08C bytes in current input line      */
  int width;                       /* 090 btutsw() width                   */
  int maxinl;                      /* 094 btumil() maxinl                  */
  unsigned flags;                  /* 098 F_xxx                            */
  unsigned flags2;                 /* 09C F2_xxx                           */
  int type;                        /* 0A0 btusdf() chtype*2                */
  int defid;                       /* 0A4 btusdf() definition serial       */
  int chn;                         /* 0A8 channel number                   */
  int rsv0ac;                      /* 0AC                                  */
  char (*chirou)(int chn, int c);  /* 0B0 btuchi() rouadr                  */
  char *pausstg;                   /* 0B4 btuxnf() stg: page pause prompt  */
  char (*hpkrou)(int chn, char c); /* 0B8 btuhpk() hpkrou                  */
  int baud;                        /* 0BC                                  */
  int parity;                      /* 0C0                                  */
  int datab;                       /* 0C4                                  */
  int stopb;                       /* 0C8                                  */
  int bytcnt;                      /* 0CC bytes transferred                */
  void (*cfgfn)(int chn);          /* 0D0 config-change callback           */
  char pmchar;                     /* 0D4 btupmt() prompt character        */
  char bschar;                     /* 0D5 btubse() backspace echo          */
  char crchar;                     /* 0D6 btutrm() input line terminator   */
  char lfchar;                     /* 0D7 btulfd() linefeed character      */
  char softcr;                     /* 0D8 btuscr() soft CR                 */
  char hardcr;                     /* 0D9 btuhcr() hard CR                 */
  char xon;                        /* 0DA btuxnf() xon                     */
  char xoff;                       /* 0DB btuxnf() xoff                    */
  int pgcnt;                       /* 0DC lines output on this page        */
  int lincnt;                      /* 0E0 lines pending in output buffer   */
  char cpchar;                     /* 0E4 btucpc() clear pause-counter chr */
  char pausch;                     /* 0E5 btupbc() screen-pause character  */
  char trunch;                     /* 0E6 btutru() output-abort character  */
  char rsv0e7;                     /* 0E7                                  */
  char rsv0e8;                     /* 0E8                                  */
  char echbuf[INMSK + 1];          /* 0E9 echo ring buffer                 */
  char cmdbuf[CMDMSK + 1];         /* 2E9 btucmd() command ring buffer     */
  unsigned char stsbuf[INMSK + 1]; /* 329 btusts() status ring buffer      */
  char *buf;                       /* 52C input + output ring buffers      */
  char lastc;                      /* 530 last input character             */
};

/*--- registration / monitor block (0x444 bytes, copied out by btugri) ---*/

#pragma pack(push, 1)      /* byte-packed: layout is exported via btugri() */
struct gsblinf {           /* 0x444-byte registration/monitor block */
  long f000;               /* 000                                  */
  short f004;              /* 004                                  */
  short curchn;            /* 006 btuscn() round-robin channel     */
  short f008;              /* 008                                  */
  short key1;              /* 00A license count, obfuscated        */
  short key2;              /* 00C license count, obfuscated        */
  short insiz;             /* 00E btulsz()/btusiz() input size     */
  short outsiz;            /* 010 btulsz()/btusiz() output size    */
  char key[16];            /* 012 backdoor key (stored - 0x1A)     */
  short f022;              /* 022                                  */
  short f024;              /* 024                                  */
  short monhead;           /* 026 btumon() ring buffer             */
  short montail;           /* 028                                  */
  char f02a[16];           /* 02A                                  */
  char msg[9];             /* 03A registration # XOR key           */
  char monbuf[MONMSK + 1]; /* 043 btumon() ring buffer             */
  char f443;               /* 443                                  */
};
#pragma pack(pop) /* restore default packing */

/*--- exported data ------------------------------------------------------*/

#ifndef GALGSBL_INTERNAL
#ifndef GALGSBL_API
#define GALGSBL_API
#endif
#ifndef GALGSBL_DATA
#define GALGSBL_DATA extern __declspec(dllimport)
#endif

GALGSBL_DATA char btuver[8];
GALGSBL_DATA int lanecb;
GALGSBL_DATA char bturno[20];
GALGSBL_DATA short ictact;
GALGSBL_DATA int btusrs;
GALGSBL_DATA int btux25;
GALGSBL_DATA int btulan;
GALGSBL_DATA int btuicx;
#else
#define GALGSBL_API
#endif

/*--- exported API -------------------------------------------------------*/

GALGSBL_API short btuTicker(void);
GALGSBL_API int btubbr(int chn, int bdrate);
GALGSBL_API int btubrt(int chn, int bdrate);
GALGSBL_API int btubse(int chn, char bschar);
GALGSBL_API int btubsz(int chn, int isiz, int osiz);
GALGSBL_API int btucdi(int chn, struct viad *v);
GALGSBL_API int btuche(int chn, int onoff);
GALGSBL_API int btuchi(int chn, char (*rouadr)(int chn, int c));
GALGSBL_API int btuclc(int chn);
GALGSBL_API int btucli(int chn);
GALGSBL_API int btuclo(int chn);
GALGSBL_API int btucls(int chn);
GALGSBL_API int btucmd(int chn, char *cmdstg);
GALGSBL_API int btucpc(int chn, char cpchar);
GALGSBL_API int btudef(int schan, int sport, int n);
GALGSBL_API int btueba(int chn);
GALGSBL_API int btuech(int chn, int mode);
GALGSBL_API void btuend(void);
GALGSBL_API int btuerp(int chn, int onoff);
GALGSBL_API int btuffo(int chn, int onoff);
GALGSBL_API void btugri(void *dst, int what);
GALGSBL_API int btuhcr(int chn, char hardcr);
GALGSBL_API int btuhdr(int chn, int nbytes, char *buffer);
GALGSBL_API int btuhit(int irqno);
GALGSBL_API int btuhpk(int chn, char (*hpkrou)(int chn, char c));
GALGSBL_API int btuhwh(int chn, char inpcut);
GALGSBL_API int btuibw(int chn);
GALGSBL_API int btuica(int chn, char *inbuff, int siz);
GALGSBL_API int btuict(int chn, char *inbuff);
GALGSBL_API int btuinj(int chn, unsigned short status);
GALGSBL_API int btuinp(int chn, char *inbuff);
GALGSBL_API int btuirp(unsigned comno);
GALGSBL_API int btuitm(char *region);
GALGSBL_API int btuitz(char *region);
GALGSBL_API int btulfd(int chn, char lfchar);
GALGSBL_API int btulok(int chn, int onoff);
GALGSBL_API int btulsz(int nchan, int isiz, int osiz);
GALGSBL_API int btumds(void);
GALGSBL_API int btumds2(void);
GALGSBL_API int btumil(int chn, int maxinl);
GALGSBL_API void btumks(char kyschr);
GALGSBL_API void btumks2(char kyschr);
GALGSBL_API int btumon(int chn);
GALGSBL_API int btumon2(int chn);
GALGSBL_API int btumxs(unsigned bdrate);
GALGSBL_API int btuoba(int chn);
GALGSBL_API int btuoes(int chn, int onoff);
GALGSBL_API int btuolk(int chn, int onoff);
GALGSBL_API int btuopl(int chn);
GALGSBL_API int btupbc(int chn, char pausch);
GALGSBL_API int btupcc(int chn, int pcc);
GALGSBL_API int btupmt(int chn, char pmchar);
GALGSBL_API int bturep(int chn, int statid);
GALGSBL_API int bturst(int chn);
GALGSBL_API int bturti(int hertz, void (*rtiadr)(void));
GALGSBL_API int btuscn(void);
GALGSBL_API int btuscr(int chn, char softcr);
GALGSBL_API int btusdf(int schan, int n, int chtype);
GALGSBL_API int btuset(int chn, int statid, int newval);
GALGSBL_API int btusiz(int nchan, int isiz, int osiz);
GALGSBL_API int btusts(int chn);
GALGSBL_API int btutrg(int chn, int nbyt);
GALGSBL_API int btutrm(int chn, char crchar);
GALGSBL_API int btutrs(int chn, int onoff);
GALGSBL_API int btutru(int chn, char trunch);
GALGSBL_API int btutsw(int chn, int width);
GALGSBL_API int btuudf(int schan, int n);
GALGSBL_API int btuusp(int chn, int onoff);
GALGSBL_API int btux29(int chn, int nbyt, char *datstg);
GALGSBL_API int btuxct(int chn, int nbyt, char *datstg);
GALGSBL_API void btuxlt(unsigned char oldchr, unsigned char newchr);
GALGSBL_API int btuxmn(int chn, char *outstg);
GALGSBL_API int btuxmt(int chn, char *outstg);
GALGSBL_API int btuxnf(int chn, char xon, int xoff, int cnt, char *stg);
GALGSBL_API void chiinj(int chn, unsigned char s);
GALGSBL_API void chiinp(int chn, char c);
GALGSBL_API void chious(int chn, char *str);
GALGSBL_API void chiout(int chn, char c);
GALGSBL_API unsigned long hrtval(void);
GALGSBL_API void locchn(int chn);

#ifdef __cplusplus
}
#endif

#endif /* GALGSBL_H */
