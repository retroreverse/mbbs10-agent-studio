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
GALGSBL_API int btuinj(int chn, unsigned char status);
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
GALGSBL_API int btuxnf(int chn, char xon, int xoff);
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
