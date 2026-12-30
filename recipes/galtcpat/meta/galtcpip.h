/*
 * galtcpip.h -- Public API, constants, data exports, and recovered structs
 *               for GALTCPIP.DLL (adjusted for GALTCPAT.DLL's THUNKS table).
 */
#ifndef GALTCPIP_H
#define GALTCPIP_H

#if !defined(_WINSOCKAPI_) && !defined(_WINSOCK2API_)
#ifdef FD_SETSIZE
#undef FD_SETSIZE
#endif
#define FD_SETSIZE 512
#ifndef WINSOCK_API_LINKAGE
#define WINSOCK_API_LINKAGE
#endif
#include <winsock2.h>
#endif

#ifdef __cplusplus
extern "C" {
#endif

#ifndef __DATSTM_DEFINED
#define __DATSTM_DEFINED
struct datstm {                                                       /* 0x18 bytes */
    unsigned short (*snkwin)(struct datstm *dsp);                     /* 00 */
    void (*hrsone)(struct datstm *dsp, char byte);                    /* 04 */
    unsigned short (*moveit)(struct datstm *dsp, char *srcloc,        /* 08 */
                             unsigned short nwant);
    void (*didmov)(struct datstm *dsp, unsigned short nactual);       /* 0C */
    char *snkloc;                                                     /* 10 */
    unsigned short snkmax;                                            /* 14 */
    unsigned short flags;                                             /* 16 */
};

struct bufstm {                                                       /* 0x24 bytes */
    struct datstm datstm;                                             /* 00 */
    char *buffer;                                                     /* 18 */
    unsigned int bufsiz;                                              /* 1C */
    unsigned int bufcnt;                                              /* 20 */
};
#endif /* __DATSTM_DEFINED */

#define TCPOSZ      128             /* size of TCP/IP output staging buffer */
#define TCPDSC      0x01            /* disconnect in progress               */

/*--- Socket event notification constants --------------------------------*/

#define TNFRECV     0               /* notify of recv() opportunity         */
#define TNFSEND     1               /* notify of send() opportunity         */
#define TNFACCP     2               /* notify of accept() opportunity       */
#define TNFCONN     3               /* notify of connect() completion       */
#define TNFQUAN     4               /* number of tnftype values             */

/*--- GCDI interrupt macros ----------------------------------------------*/

#define dealwith_cdi_interrupts   int savifl
#define allow_cdi_interrupts      (savifl = __allow_cdi_interrupts())
#define prevent_cdi_interrupts    (savifl = __prevent_cdi_interrupts())
#define restore_cdi_interrupts    (__restore_cdi_interrupts(savifl))

/*--- Public structures --------------------------------------------------*/

struct svrinf;

struct tcpipinf {                   /* per-channel TCP/IP info (0xD8 bytes) */
    struct bufstm outsnk;           /* 00: output sink (MUST BE FIRST)      */
    char outstg[TCPOSZ];            /* 24: output staging buffer            */
    struct datstm *cdidst;          /* A4: GSBL input sink from btucdi()    */
    struct svrinf *server;          /* A8: handling server (NULL if none)   */
    struct in_addr inaddr;          /* AC: client IPv4 address              */
    int port;                       /* B0: client port (network byte order) */
    int socket;                     /* B4: client socket handle             */
    int unum;                       /* B8: user/channel number              */
    char flags;                     /* BC: TCPDSC                           */
    long bytcnt;                    /* C0: extra bytes transferred          */
    unsigned long tckcon;           /* C4: lngtck when connection accepted  */
    char spare[200 - 187];          /* C8: padding/reserved (total 0xD8)    */
};

/*--- Exported data ------------------------------------------------------*/

#ifndef GALTCPIP_API
#define GALTCPIP_API
#endif
#ifndef GALTCPIP_DATA
#define GALTCPIP_DATA extern __declspec(dllimport)
#endif

GALTCPIP_DATA char *ipaddr;
GALTCPIP_DATA struct tcpipinf *tcpipinf;
GALTCPIP_DATA int sndact;

/*--- Exported API (thunked in GALTCPAT.DLL) -----------------------------*/

GALTCPIP_API void init__tcpip(void);
GALTCPIP_API int sndmgr(char *buffer, unsigned int *bufcnt, int socket);
GALTCPIP_API int tcpdial(struct in_addr inaddr, unsigned int port,
                         unsigned int fromport, int *psocket);
GALTCPIP_API void oobinline(int skt);
GALTCPIP_API void rwnmgr(int socket, int nroom, int *curwin);
GALTCPIP_API int rwnadj(int socket, int bufsiz, int bufavl, int hyster,
                        int *curwin);
GALTCPIP_API int setrcvwin(int socket, int rwin);
GALTCPIP_API int sndop(struct tcpipinf *tip, char *bytes, int nbytes);
GALTCPIP_API void sktnfy(int tnftype, int skt, void (*evthdl)(), void *ptr,
                         int unum);
GALTCPIP_API void sktcnc(int tnftype, int skt);
GALTCPIP_API int clsskt(int skt);
GALTCPIP_API int iskopen(void);
GALTCPIP_API void iskclose(int oldicx);
GALTCPIP_API int __allow_cdi_interrupts(void);
GALTCPIP_API void __restore_cdi_interrupts(int savifl);
GALTCPIP_API char *tcpErrStg(int tcperrno);

#ifdef __cplusplus
}
#endif

#endif /* GALTCPIP_H */
