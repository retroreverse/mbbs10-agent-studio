/*
 * galtcpat.h -- Public API, constants, data exports, and recovered structs
 *               for GALTCPAT.DLL (TCP/IP Outdialing / Hayes AT emulator).
 */
#ifndef GALTCPAT_H
#define GALTCPAT_H

#include "galdns.h"
#include "galtntd.h"

#ifdef __cplusplus
extern "C" {
#endif

/* tatusr.flags option bits (set via ATDT/ATDP switches) */
#define TAT_ASCII   0x01           /* -a  : ASCII / no telnet negotiation  */
#define TAT_BSDEL   0x04           /* -bs : translate BS (0x08) -> DEL     */
#define TAT_RAWKBD  0x08           /* -rk : translate CR (0x0D) -> LF      */
#define TAT_RAWSCR  0x10           /* -rs : expand LF -> CR+LF, half win   */
#define TAT_NOBIN   0x40           /* -nb : do not negotiate BINARY option */

/* tatusr.hupflg bits */
#define TAT_HUPPND  0x01           /* disconnect/hangup timer active       */

struct tatusr {                    /* per-channel AT outdial block (0x3C)  */
    int port;                      /* 00: target TCP port (default 23)     */
    unsigned int flags;            /* 04: TAT_xxx option flags             */
    unsigned int hupflg;           /* 08: TAT_HUPPND                       */
    int unum;                      /* 0C: channel/user index               */
    int rcvwin;                    /* 10: current receive window           */
    int maxwin;                    /* 14: max receive window               */
    int hyster;                    /* 18: window update hysteresis         */
    unsigned short huptck;         /* 1C: hrtval() >> 12 at hangup         */
    struct tnoscb tnoscb;          /* 20: telnet option state control blk  */
};

#ifndef GALTCPAT_INTERNAL
#define GALTCPAT_DATA extern __declspec(dllimport)
#else
#define GALTCPAT_DATA extern
#endif

GALTCPAT_DATA char *tatpfx1;
GALTCPAT_DATA char *tatpfx2;
GALTCPAT_DATA int tatdnu;
GALTCPAT_DATA struct dns *tatdns;
GALTCPAT_DATA struct tatusr **tatusr;
GALTCPAT_DATA int tatrng;

void init__galtcpat(void);
void initwc__galtcpat(void);

#ifdef __cplusplus
}
#endif

#endif /* GALTCPAT_H */
