/*
 * galgsbl.h -- Public API, constants, data exports, and recovered structs
 *              for GALGSBL.DLL (adjusted for GALTCPIP.DLL's THUNKS table).
 */
#ifndef GALGSBL_H
#define GALGSBL_H

#ifdef __cplusplus
extern "C" {
#endif

struct datstm;

/*--- "virtual adapter" interface shared with WGSERVER -------------------*/

struct viad {                                        /* 0x18 bytes */
    unsigned short (*outspace)(struct viad *v);      /* 00         */
    void (*inchar)(struct viad *v, char c);          /* 04         */
    unsigned short (*inblk)(struct viad *v, char *buf, /* 08       */
                            unsigned short n);
    void (*outdone)(struct viad *v, unsigned short n); /* 0C       */
    char *outptr;                                    /* 10         */
    unsigned short outsiz;                           /* 14         */
    unsigned short rsv16;                            /* 16         */
};

/*--- error returns ------------------------------------------------------*/

#define BTUNOLIN -1
#define BTUSHORT -2
#define BTUBDRAT -3
#define BTUBDSIZ -5
#define BTURTIHZ -6
#define BTUUNDEF -10
#define BTURANGE -11
#define BTUSEQER -12
#define BTUNOMEM -15
#define BTUBDCOM -17

/*--- btusts() status codes ----------------------------------------------*/

#define STSCRSTG 3
#define STSTRIGD 4
#define STSOEMPT 5
#define STSABORT 6
#define STSCMDOK 12
#define STSBDCMD 13
#define STSINOVF 0xFB
#define STSECOVF 0xFC
#define STSOTOVF 0xFD
#define STSSTOVF 0xFE
#define STSCMOVF 0xFF
#define STSUNDEF 0xF6

/*--- btusdf() chtype values ---------------------------------------------*/

#define SDFANY  0
#define SDFX25  4
#define SDFIPXD 5
#define SDFIPXV 6
#define SDFSPX  7
#define SDFVIAD 8

#define GSBLMODEM (SDFVIAD + SDFVIAD)

/*--- exported data ------------------------------------------------------*/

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

/*--- exported API (thunked in GALTCPIP.DLL) -----------------------------*/

GALGSBL_API int btuoba(int chn);
GALGSBL_API unsigned long hrtval(void);
GALGSBL_API int btuinj(int chn, unsigned char status);
GALGSBL_API struct datstm *btucdi(int chn, struct datstm *outsnk);

#ifdef __cplusplus
}
#endif

#endif /* GALGSBL_H */
